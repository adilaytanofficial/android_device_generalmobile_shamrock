// AIDL vibrator HAL (android.hardware.vibrator V2) for General Mobile GM 5 Plus (shamrock).
//
// The PMI8994 haptics block is driven by the mainline qcom_spmi_haptics driver, which registers a
// force-feedback input device ("spmi_haptics", FF_RUMBLE/FF_PERIODIC/FF_GAIN). Vibrations are
// FF_RUMBLE effects; amplitude maps to the rumble magnitude.

#include <aidl/android/hardware/vibrator/BnVibrator.h>
#include <android/binder_manager.h>
#include <android/binder_process.h>
#include <android/log.h>

#include <dirent.h>
#include <fcntl.h>
#include <linux/input.h>
#include <sys/ioctl.h>
#include <unistd.h>

#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstring>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#define LOG_TAG "vibrator.shamrock"
#define ALOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define ALOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

using aidl::android::hardware::vibrator::BnVibrator;
using aidl::android::hardware::vibrator::Braking;
using aidl::android::hardware::vibrator::CompositeEffect;
using aidl::android::hardware::vibrator::CompositePrimitive;
using aidl::android::hardware::vibrator::Effect;
using aidl::android::hardware::vibrator::EffectStrength;
using aidl::android::hardware::vibrator::IVibrator;
using aidl::android::hardware::vibrator::IVibratorCallback;
using aidl::android::hardware::vibrator::PrimitivePwle;

namespace {

ndk::ScopedAStatus unsupported() {
    return ndk::ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
}

// Finds the force-feedback device (prefers "spmi_haptics", else any device with FF_RUMBLE).
std::string findFfDevice() {
    std::string any;
    DIR* d = opendir("/dev/input");
    if (!d) return "";
    while (dirent* e = readdir(d)) {
        if (strncmp(e->d_name, "event", 5) != 0) continue;
        std::string path = std::string("/dev/input/") + e->d_name;
        int fd = open(path.c_str(), O_RDONLY | O_CLOEXEC);
        if (fd < 0) continue;
        char name[64] = {};
        unsigned long ff[(FF_MAX + 1 + 8 * sizeof(long) - 1) / (8 * sizeof(long))] = {};
        ioctl(fd, EVIOCGNAME(sizeof(name) - 1), name);
        ioctl(fd, EVIOCGBIT(EV_FF, sizeof(ff)), ff);
        close(fd);
        bool rumble = ff[FF_RUMBLE / (8 * sizeof(long))] & (1UL << (FF_RUMBLE % (8 * sizeof(long))));
        if (!rumble) continue;
        if (strcmp(name, "spmi_haptics") == 0) { closedir(d); return path; }
        if (any.empty()) any = path;
    }
    closedir(d);
    return any;
}

class Vibrator : public BnVibrator {
  public:
    Vibrator() {
        path_ = findFfDevice();
        if (!path_.empty()) fd_ = open(path_.c_str(), O_RDWR | O_CLOEXEC);
        if (fd_ < 0) ALOGE("no force-feedback device (%s): %s", path_.c_str(), strerror(errno));
        else ALOGI("using %s", path_.c_str());
        worker_ = std::thread(&Vibrator::loop, this);
    }

    ndk::ScopedAStatus getCapabilities(int32_t* caps) override {
        *caps = IVibrator::CAP_ON_CALLBACK | IVibrator::CAP_PERFORM_CALLBACK |
                IVibrator::CAP_AMPLITUDE_CONTROL;
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus off() override {
        std::lock_guard<std::mutex> l(lock_);
        stopLocked();
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus on(int32_t ms, const std::shared_ptr<IVibratorCallback>& cb) override {
        if (ms <= 0) return off();
        std::lock_guard<std::mutex> l(lock_);
        std::vector<int> pattern = {ms};
        auto st = startLocked(pattern, amplitude_, cb);
        fromOn_ = true;
        return st;
    }

    ndk::ScopedAStatus perform(Effect effect, EffectStrength strength,
                               const std::shared_ptr<IVibratorCallback>& cb, int32_t* ms) override {
        // on/off durations in ms. The motor needs ~15 ms to be felt at all.
        std::vector<int> pattern;
        switch (effect) {
            case Effect::TICK: pattern = {15}; break;
            case Effect::CLICK: pattern = {25}; break;
            case Effect::HEAVY_CLICK: pattern = {40}; break;
            case Effect::DOUBLE_CLICK: pattern = {25, 90, 25}; break;
            default: return unsupported();
        }
        float amp;
        switch (strength) {
            case EffectStrength::LIGHT: amp = 0.5f; break;
            case EffectStrength::MEDIUM: amp = 0.75f; break;
            case EffectStrength::STRONG: amp = 1.0f; break;
            default: return unsupported();
        }
        std::lock_guard<std::mutex> l(lock_);
        auto st = startLocked(pattern, amp, cb);
        if (!st.isOk()) return st;
        *ms = 0;
        for (int v : pattern) *ms += v;
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus getSupportedEffects(std::vector<Effect>* out) override {
        *out = {Effect::TICK, Effect::CLICK, Effect::HEAVY_CLICK, Effect::DOUBLE_CLICK};
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus setAmplitude(float amplitude) override {
        if (!(amplitude > 0.0f && amplitude <= 1.0f))
            return ndk::ScopedAStatus::fromExceptionCode(EX_ILLEGAL_ARGUMENT);
        std::lock_guard<std::mutex> l(lock_);
        amplitude_ = amplitude;
        if (playing_ && fromOn_) {  // on() follows the amplitude live; effects keep their strength
            patternAmp_ = amplitude_;
            if (onSegment_) upload(currentMs_, patternAmp_, false);
        }
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus setExternalControl(bool) override { return unsupported(); }
    ndk::ScopedAStatus getCompositionDelayMax(int32_t*) override { return unsupported(); }
    ndk::ScopedAStatus getCompositionSizeMax(int32_t*) override { return unsupported(); }
    ndk::ScopedAStatus getSupportedPrimitives(std::vector<CompositePrimitive>* out) override {
        out->clear();
        return ndk::ScopedAStatus::ok();
    }
    ndk::ScopedAStatus getPrimitiveDuration(CompositePrimitive, int32_t*) override {
        return unsupported();
    }
    ndk::ScopedAStatus compose(const std::vector<CompositeEffect>&,
                               const std::shared_ptr<IVibratorCallback>&) override {
        return unsupported();
    }
    ndk::ScopedAStatus getSupportedAlwaysOnEffects(std::vector<Effect>* out) override {
        out->clear();
        return ndk::ScopedAStatus::ok();
    }
    ndk::ScopedAStatus alwaysOnEnable(int32_t, Effect, EffectStrength) override { return unsupported(); }
    ndk::ScopedAStatus alwaysOnDisable(int32_t) override { return unsupported(); }
    ndk::ScopedAStatus getResonantFrequency(float*) override { return unsupported(); }
    ndk::ScopedAStatus getQFactor(float*) override { return unsupported(); }
    ndk::ScopedAStatus getFrequencyResolution(float*) override { return unsupported(); }
    ndk::ScopedAStatus getFrequencyMinimum(float*) override { return unsupported(); }
    ndk::ScopedAStatus getBandwidthAmplitudeMap(std::vector<float>*) override { return unsupported(); }
    ndk::ScopedAStatus getPwlePrimitiveDurationMax(int32_t*) override { return unsupported(); }
    ndk::ScopedAStatus getPwleCompositionSizeMax(int32_t*) override { return unsupported(); }
    ndk::ScopedAStatus getSupportedBraking(std::vector<Braking>* out) override {
        out->clear();
        return ndk::ScopedAStatus::ok();
    }
    ndk::ScopedAStatus composePwle(const std::vector<PrimitivePwle>&,
                                   const std::shared_ptr<IVibratorCallback>&) override {
        return unsupported();
    }

  private:
    // Uploads (or updates) the rumble effect and optionally starts it.
    bool upload(int ms, float amp, bool play) {
        if (fd_ < 0) return false;
        ff_effect e = {};
        e.type = FF_RUMBLE;
        e.id = effectId_;
        uint16_t mag = (uint16_t)std::lround(std::min(1.0f, std::max(0.0f, amp)) * 0xffff);
        e.u.rumble.strong_magnitude = mag;
        e.u.rumble.weak_magnitude = mag;
        e.replay.length = (uint16_t)std::min(ms, 0xffff);
        if (ioctl(fd_, EVIOCSFF, &e) < 0) {
            ALOGE("EVIOCSFF: %s", strerror(errno));
            return false;
        }
        effectId_ = e.id;
        if (play) return writeEv(1);
        return true;
    }

    bool writeEv(int value) {
        if (fd_ < 0 || effectId_ < 0) return false;
        input_event ev = {};
        ev.type = EV_FF;
        ev.code = effectId_;
        ev.value = value;
        return write(fd_, &ev, sizeof(ev)) == sizeof(ev);
    }

    ndk::ScopedAStatus startLocked(const std::vector<int>& pattern, float amp,
                                   const std::shared_ptr<IVibratorCallback>& cb) {
        if (fd_ < 0) return ndk::ScopedAStatus::fromExceptionCode(EX_SERVICE_SPECIFIC);
        stopLocked();
        pattern_ = pattern;
        patternAmp_ = amp;
        fromOn_ = false;
        segment_ = 0;
        callback_ = cb;
        playing_ = true;
        gen_++;
        startSegmentLocked();
        cv_.notify_all();
        return ndk::ScopedAStatus::ok();
    }

    // Even segments vibrate, odd ones are pauses.
    void startSegmentLocked() {
        currentMs_ = pattern_[segment_];
        onSegment_ = (segment_ % 2) == 0;
        if (onSegment_) upload(currentMs_, patternAmp_, true);
        else writeEv(0);
        deadline_ = std::chrono::steady_clock::now() + std::chrono::milliseconds(currentMs_);
    }

    void stopLocked() {
        if (playing_) writeEv(0);
        playing_ = false;
        callback_.reset();
        gen_++;
        cv_.notify_all();
    }

    // Advances patterns and fires completion callbacks.
    void loop() {
        std::unique_lock<std::mutex> l(lock_);
        for (;;) {
            cv_.wait(l, [&] { return playing_; });
            uint64_t gen = gen_;
            if (cv_.wait_until(l, deadline_, [&] { return gen_ != gen; })) continue;  // replaced/stopped
            if (++segment_ < pattern_.size()) {
                startSegmentLocked();
                continue;
            }
            writeEv(0);
            playing_ = false;
            auto cb = callback_;
            callback_.reset();
            if (cb) {
                l.unlock();
                cb->onComplete();
                l.lock();
            }
        }
    }

    std::string path_;
    int fd_ = -1;
    int16_t effectId_ = -1;
    float amplitude_ = 1.0f, patternAmp_ = 1.0f;
    std::vector<int> pattern_;
    size_t segment_ = 0;
    int currentMs_ = 0;
    bool onSegment_ = false, playing_ = false, fromOn_ = false;
    std::chrono::steady_clock::time_point deadline_;
    uint64_t gen_ = 0;
    std::shared_ptr<IVibratorCallback> callback_;
    std::mutex lock_;
    std::condition_variable cv_;
    std::thread worker_;
};

}  // namespace

int main() {
    ABinderProcess_setThreadPoolMaxThreadCount(2);
    ABinderProcess_startThreadPool();
    auto vib = ndk::SharedRefBase::make<Vibrator>();
    const std::string instance = std::string(Vibrator::descriptor) + "/default";
    if (AServiceManager_addService(vib->asBinder().get(), instance.c_str()) != STATUS_OK) {
        ALOGE("addService %s failed", instance.c_str());
        return EXIT_FAILURE;
    }
    ABinderProcess_joinThreadPool();
    return EXIT_FAILURE;
}
