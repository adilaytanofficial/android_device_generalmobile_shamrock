// AIDL lights HAL for General Mobile GM 5 Plus (shamrock), mainline 7.1 kernel.
// Only the panel backlight: Android's brightness (ARGB color from LightsService)
// is mapped to /sys/class/backlight/<dsi>/brightness (0..max_brightness).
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
#include <mutex>
#include <string>

#define LOG_TAG "lights.shamrock"
#define ALOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define ALOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

using aidl::android::hardware::light::BnLights;
using aidl::android::hardware::light::HwLight;
using aidl::android::hardware::light::HwLightState;
using aidl::android::hardware::light::LightType;

namespace {

constexpr int kBacklightId = 0;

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
    }

    ndk::ScopedAStatus setLightState(int32_t id, const HwLightState& state) override {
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
        return ndk::ScopedAStatus::ok();
    }

  private:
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
