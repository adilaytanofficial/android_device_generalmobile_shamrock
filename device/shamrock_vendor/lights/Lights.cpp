// AIDL lights HAL for General Mobile GM 5 Plus (shamrock), mainline 7.1 kernel.
// Panel backlight: Android's brightness (ARGB color from LightsService) is mapped
// to /sys/class/backlight/<dsi>/brightness (0..max_brightness).
// RGB status LED (is31fl319x): /sys/class/leds/{red,green,blue}:status, shared by
// the ATTENTION > NOTIFICATIONS > BATTERY lights (first non-black one wins).
// The kernel has no "timer" LED trigger, so FlashMode::TIMED blinks from a thread.
// Android 17 ignores vendor RROs that target system packages (lineageos.platform),
// so config_deviceLightCapabilities stays at the GSI default (8) and framework
// never sends BATTERY light updates.  Fall back to reading the charger state
// directly from qcom-battery when no framework light is active.
// The DSI node is the one that changes the panel current (measured 2026-12-16:
// 225 -> 40 cut battery drain by ~320 mA); /sys/class/backlight/backlight is not used.

#include <aidl/android/hardware/light/BnLights.h>
#include <android/binder_manager.h>
#include <android/binder_process.h>
#include <android/log.h>

#include <dirent.h>
#include <fcntl.h>
#include <unistd.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <chrono>
#include <condition_variable>
#include <mutex>
#include <string>
#include <thread>

#define LOG_TAG "lights.shamrock"
#define ALOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define ALOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

using aidl::android::hardware::light::BnLights;
using aidl::android::hardware::light::FlashMode;
using aidl::android::hardware::light::HwLight;
using aidl::android::hardware::light::HwLightState;
using aidl::android::hardware::light::LightType;

namespace {

constexpr int kBacklightId = 0;
// LED lights in priority order (highest first).
constexpr int kAttentionId = 1;
constexpr int kNotificationsId = 2;
constexpr int kBatteryId = 3;
const char* const kLedColors[3] = {"red", "green", "blue"};

bool writeInt(const std::string& path, int value) {
    int fd = open(path.c_str(), O_WRONLY | O_CLOEXEC);
    if (fd < 0) return false;
    char buf[16];
    int len = snprintf(buf, sizeof(buf), "%d\n", value);
    bool ok = write(fd, buf, len) == len;
    close(fd);
    return ok;
}

bool readInt(const std::string& path, int* out) {
    int fd = open(path.c_str(), O_RDONLY | O_CLOEXEC);
    if (fd < 0) return false;
    char buf[32] = {};
    ssize_t n = read(fd, buf, sizeof(buf) - 1);
    close(fd);
    if (n <= 0) return false;
    *out = atoi(buf);
    return true;
}

bool readString(const std::string& path, std::string* out) {
    int fd = open(path.c_str(), O_RDONLY | O_CLOEXEC);
    if (fd < 0) return false;
    char buf[64] = {};
    ssize_t n = read(fd, buf, sizeof(buf) - 1);
    close(fd);
    if (n <= 0) return false;
    while (n > 0 && (buf[n - 1] == '\n' || buf[n - 1] == '\r')) buf[--n] = 0;
    *out = buf;
    return true;
}

// Android's stock BatteryService charging colors (also used by GM 5 Plus):
// low battery red, charging medium yellow (0xFFFFFF00), full green.  Blue is
// not part of the charging indication; it remains available for notifications.
uint32_t batteryLightColor() {
    std::string status;
    int capacity = 0;
    if (!readString("/sys/class/power_supply/qcom-battery/status", &status))
        return 0;
    readInt("/sys/class/power_supply/qcom-battery/capacity", &capacity);
    if (status == "Full" || (status == "Charging" && capacity >= 90))
        return 0xff00ff00;
    if (status == "Charging") {
        if (capacity <= 15)
            return 0xffff0000;
        return 0xffffff00;
    }
    return 0;
}

// Prefer the DSI panel backlight; fall back to any other backlight device.
std::string findBacklight() {
    std::string fallback;
    DIR* d = opendir("/sys/class/backlight");
    if (!d) return "";
    while (dirent* e = readdir(d)) {
        if (e->d_name[0] == '.') continue;
        std::string dir = std::string("/sys/class/backlight/") + e->d_name;
        if (strstr(e->d_name, "dsi")) { closedir(d); return dir; }
        if (fallback.empty()) fallback = dir;
    }
    closedir(d);
    return fallback;
}

class Lights : public BnLights {
  public:
    Lights() {
        dir_ = findBacklight();
        if (dir_.empty() || !readInt(dir_ + "/max_brightness", &max_) || max_ <= 0) {
            ALOGE("no usable backlight under /sys/class/backlight");
            max_ = 0;
        } else {
            ALOGI("backlight %s, max %d", dir_.c_str(), max_);
        }
        hasLed_ = true;
        for (int i = 0; i < 3; i++) {
            ledPath_[i] = std::string("/sys/class/leds/") + kLedColors[i] + ":status/brightness";
            if (access(ledPath_[i].c_str(), W_OK) != 0) hasLed_ = false;
        }
        ALOGI("status LED %s", hasLed_ ? "present" : "missing/not writable");
        if (hasLed_) ledThread_ = std::thread(&Lights::ledLoop, this);
    }

    ndk::ScopedAStatus setLightState(int32_t id, const HwLightState& state) override {
        if (hasLed_ && id >= kAttentionId && id <= kBatteryId) {
            std::lock_guard<std::mutex> lock(ledLock_);
            ledState_[id - kAttentionId] = state;
            ledGen_++;
            ledCv_.notify_all();
            return ndk::ScopedAStatus::ok();
        }
        if (id != kBacklightId || max_ <= 0)
            return ndk::ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
        uint32_t c = static_cast<uint32_t>(state.color);
        int r = (c >> 16) & 0xff, g = (c >> 8) & 0xff, b = c & 0xff;
        int level = (77 * r + 150 * g + 29 * b) >> 8;  // 0..255, ITU-R BT.601 luma
        int value = (level * max_ + 127) / 255;
        if (level > 0 && value == 0) value = 1;  // never turn off for a non-zero request
        std::lock_guard<std::mutex> lock(lock_);
        if (value == last_) return ndk::ScopedAStatus::ok();
        int fd = open((dir_ + "/brightness").c_str(), O_WRONLY | O_CLOEXEC);
        if (fd < 0) {
            ALOGE("open brightness: %s", strerror(errno));
            return ndk::ScopedAStatus::fromServiceSpecificError(errno);
        }
        char buf[16];
        int len = snprintf(buf, sizeof(buf), "%d\n", value);
        ssize_t w = write(fd, buf, len);
        int err = errno;
        close(fd);
        if (w != len) {
            ALOGE("write brightness %d: %s", value, strerror(err));
            return ndk::ScopedAStatus::fromServiceSpecificError(err);
        }
        last_ = value;
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus getLights(std::vector<HwLight>* lights) override {
        if (max_ > 0) {
            HwLight l;
            l.id = kBacklightId;
            l.ordinal = 0;
            l.type = LightType::BACKLIGHT;
            lights->push_back(l);
        }
        if (hasLed_) {
            const LightType types[3] = {LightType::ATTENTION, LightType::NOTIFICATIONS,
                                        LightType::BATTERY};
            for (int i = 0; i < 3; i++) {
                HwLight l;
                l.id = kAttentionId + i;
                l.ordinal = 0;
                l.type = types[i];
                lights->push_back(l);
            }
        }
        return ndk::ScopedAStatus::ok();
    }

  private:
    void setLed(uint32_t rgb) {
        if (rgb == ledShown_) return;
        for (int i = 0; i < 3; i++) writeInt(ledPath_[i], (rgb >> (16 - 8 * i)) & 0xff);
        ledShown_ = rgb;
    }

    // Applies the highest-priority active LED state; blinks TIMED states.
    void ledLoop() {
        std::unique_lock<std::mutex> lock(ledLock_);
        setLed(0);
        for (;;) {
            HwLightState st{};
            bool active = false;
            bool frameworkActive = false;
            for (auto& s : ledState_) {
                if (static_cast<uint32_t>(s.color) & 0xffffff) {
                    st = s;
                    active = true;
                    frameworkActive = true;
                    break;
                }
            }
            uint32_t rgb = 0;
            if (frameworkActive) {
                uint32_t c = static_cast<uint32_t>(st.color);
                uint32_t alpha = (c >> 24) & 0xff;
                if (alpha == 0) alpha = 0xff;  // callers commonly pass 0x00RRGGBB
                for (int sh = 0; sh <= 16; sh += 8)
                    rgb |= ((((c >> sh) & 0xff) * alpha / 255) & 0xff) << sh;
            } else {
                rgb = batteryLightColor();
                active = rgb != 0;
            }
            uint64_t gen = ledGen_;
            if (active && frameworkActive && st.flashMode != FlashMode::NONE &&
                st.flashOnMs > 0 && st.flashOffMs > 0) {
                // Blink until the state changes.
                for (bool on = true; ledGen_ == gen; on = !on) {
                    setLed(on ? rgb : 0);
                    ledCv_.wait_for(lock, std::chrono::milliseconds(on ? st.flashOnMs : st.flashOffMs),
                                    [&] { return ledGen_ != gen; });
                }
            } else {
                setLed(rgb);
                if (frameworkActive)
                    ledCv_.wait(lock, [&] { return ledGen_ != gen; });
                else
                    ledCv_.wait_for(lock, std::chrono::milliseconds(1000),
                                    [&] { return ledGen_ != gen; });
            }
        }
    }

    bool hasLed_ = false;
    std::string ledPath_[3];
    HwLightState ledState_[3];  // attention, notifications, battery
    uint64_t ledGen_ = 0;
    uint32_t ledShown_ = 0xffffffff;
    std::mutex ledLock_;
    std::condition_variable ledCv_;
    std::thread ledThread_;

    std::string dir_;
    int max_ = 0;
    int last_ = -1;
    std::mutex lock_;
};

}  // namespace

int main() {
    ABinderProcess_setThreadPoolMaxThreadCount(0);
    auto lights = ndk::SharedRefBase::make<Lights>();
    const std::string instance = std::string(Lights::descriptor) + "/default";
    binder_status_t status = AServiceManager_addService(lights->asBinder().get(), instance.c_str());
    if (status != STATUS_OK) {
        ALOGE("addService %s failed: %d", instance.c_str(), status);
        return EXIT_FAILURE;
    }
    ABinderProcess_joinThreadPool();
    return EXIT_FAILURE;  // joinThreadPool should never return
}
