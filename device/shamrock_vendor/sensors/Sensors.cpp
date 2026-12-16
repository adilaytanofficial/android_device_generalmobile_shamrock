// AIDL sensors HAL (android.hardware.sensors V2) for General Mobile GM 5 Plus (shamrock).
//
// All sensors live on the ADSP (Qualcomm SMGR). The mainline qcom_smgr kernel driver exposes
// them as IIO devices (qcom-smgr-accel/gyro/mag/prox) with buffered s32 Q16 samples.
// This HAL reads those buffers and writes Android events into the framework's FMQ.
//
// Units: values are 1/65536 of m/s^2 (accel), rad/s (gyro), gauss (mag; Android wants uT).
// Axes: SMGR reports north-east-down; Android = (y, x, -z) (= -(IIO mount matrix * v)).
// Measured on 7bedada lying flat face up: raw z = -9.68 m/s^2 -> Android z = +9.68.
// Timestamps: IIO carries ADSP 32 kHz ticks, so events are stamped with CLOCK_BOOTTIME on read.
//
// The FMQ (libfmq SynchronizedReadWrite) is implemented directly, libfmq is not in the NDK:
// grantor 0 = read counter, 1 = write counter (uint64 bytes), 2 = ring buffer, 3 = event flag word.

#include <aidl/android/hardware/sensors/BnSensors.h>
#include <android/binder_manager.h>
#include <android/binder_process.h>
#include <android/log.h>

#include <dirent.h>
#include <fcntl.h>
#include <linux/futex.h>
#include <poll.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <unistd.h>

#include <algorithm>
#include <atomic>
#include <climits>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#define LOG_TAG "sensors.shamrock"
#define ALOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define ALOGW(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG, __VA_ARGS__)
#define ALOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

using aidl::android::hardware::common::fmq::MQDescriptor;
using aidl::android::hardware::common::fmq::SynchronizedReadWrite;
using aidl::android::hardware::sensors::BnSensors;
using aidl::android::hardware::sensors::Event;
using aidl::android::hardware::sensors::ISensors;
using aidl::android::hardware::sensors::ISensorsCallback;
using aidl::android::hardware::sensors::SensorInfo;
using aidl::android::hardware::sensors::SensorStatus;
using aidl::android::hardware::sensors::SensorType;

namespace {

constexpr float kQ16 = 1.0f / 65536.0f;
constexpr float kProxFarCm = 5.0f;

int64_t nowBoottimeNs() {
    timespec ts;
    clock_gettime(CLOCK_BOOTTIME, &ts);
    return int64_t(ts.tv_sec) * 1000000000LL + ts.tv_nsec;
}

std::string readStr(const std::string& path) {
    int fd = open(path.c_str(), O_RDONLY | O_CLOEXEC);
    if (fd < 0) return "";
    char buf[128] = {};
    ssize_t n = read(fd, buf, sizeof(buf) - 1);
    close(fd);
    if (n <= 0) return "";
    while (n > 0 && (buf[n - 1] == '\n' || buf[n - 1] == ' ')) buf[--n] = 0;
    return buf;
}

bool writeStr(const std::string& path, const std::string& v) {
    int fd = open(path.c_str(), O_WRONLY | O_CLOEXEC);
    if (fd < 0) return false;
    bool ok = write(fd, v.c_str(), v.size()) == (ssize_t)v.size();
    close(fd);
    return ok;
}

// ---- minimal FMQ (SynchronizedReadWrite) ----
class Fmq {
  public:
    template <typename T>
    bool init(const MQDescriptor<T, SynchronizedReadWrite>& d, size_t quantum) {
        if (d.grantors.size() < 3 || d.quantum != (int32_t)quantum) {
            ALOGE("fmq: %zu grantors, quantum %d (expected %zu)", d.grantors.size(), d.quantum,
                  quantum);
            return false;
        }
        quantum_ = quantum;
        read_ = (std::atomic<uint64_t>*)map(d, 0);
        write_ = (std::atomic<uint64_t>*)map(d, 1);
        ring_ = (uint8_t*)map(d, 2);
        size_ = d.grantors[2].extent;
        if (d.grantors.size() > 3) evFlag_ = (std::atomic<uint32_t>*)map(d, 3);
        return read_ && write_ && ring_ && size_ > 0;
    }

    // Writes count items; returns false (nothing written) if they do not fit.
    bool write(const void* data, size_t count) {
        size_t bytes = count * quantum_;
        uint64_t w = write_->load(std::memory_order_relaxed);
        uint64_t r = read_->load(std::memory_order_acquire);
        if (size_ - (w - r) < bytes) return false;
        size_t off = w % size_;
        size_t first = std::min(bytes, size_ - off);
        memcpy(ring_ + off, data, first);
        if (bytes > first) memcpy(ring_, (const uint8_t*)data + first, bytes - first);
        write_->store(w + bytes, std::memory_order_release);
        return true;
    }

    // Reads up to max items; returns number read.
    size_t read(void* data, size_t max) {
        uint64_t w = write_->load(std::memory_order_acquire);
        uint64_t r = read_->load(std::memory_order_relaxed);
        size_t avail = (w - r) / quantum_;
        size_t count = std::min(avail, max), bytes = count * quantum_;
        if (!count) return 0;
        size_t off = r % size_;
        size_t first = std::min(bytes, size_ - off);
        memcpy(data, ring_ + off, first);
        if (bytes > first) memcpy((uint8_t*)data + first, ring_, bytes - first);
        read_->store(r + bytes, std::memory_order_release);
        return count;
    }

    void wake(uint32_t bits) {
        if (!evFlag_) return;
        evFlag_->fetch_or(bits);
        syscall(__NR_futex, evFlag_, FUTEX_WAKE_BITSET, INT_MAX, nullptr, nullptr, bits);
    }

    // Waits until any of bits is set (clears them). Returns false on timeout.
    bool wait(uint32_t bits, int64_t timeoutNs) {
        if (!evFlag_) { usleep(timeoutNs / 1000); return false; }
        uint32_t cur = evFlag_->fetch_and(~bits);
        if (cur & bits) return true;
        timespec ts;
        clock_gettime(CLOCK_MONOTONIC, &ts);
        ts.tv_sec += timeoutNs / 1000000000LL;
        ts.tv_nsec += timeoutNs % 1000000000LL;
        if (ts.tv_nsec >= 1000000000L) { ts.tv_sec++; ts.tv_nsec -= 1000000000L; }
        syscall(__NR_futex, evFlag_, FUTEX_WAIT_BITSET, cur & ~bits, &ts, nullptr, bits);
        cur = evFlag_->fetch_and(~bits);
        return cur & bits;
    }

  private:
    template <typename T>
    void* map(const MQDescriptor<T, SynchronizedReadWrite>& d, size_t i) {
        const auto& g = d.grantors[i];
        if (g.fdIndex < 0 || (size_t)g.fdIndex >= d.handle.fds.size()) return nullptr;
        long page = sysconf(_SC_PAGESIZE);
        off_t base = (g.offset / page) * page;
        size_t len = g.offset - base + g.extent;
        void* p = mmap(nullptr, len, PROT_READ | PROT_WRITE, MAP_SHARED,
                       d.handle.fds[g.fdIndex].get(), base);
        if (p == MAP_FAILED) {
            ALOGE("fmq: mmap grantor %zu: %s", i, strerror(errno));
            return nullptr;
        }
        return (uint8_t*)p + (g.offset - base);
    }

    std::atomic<uint64_t>* read_ = nullptr;
    std::atomic<uint64_t>* write_ = nullptr;
    std::atomic<uint32_t>* evFlag_ = nullptr;
    uint8_t* ring_ = nullptr;
    size_t size_ = 0, quantum_ = 0;
};

// ---- IIO sensors ----
struct IioSensor {
    int handle;
    const char* iioName;
    const char* chanPrefix;  // sysfs channel prefix, e.g. "in_accel"
    SensorType type;
    const char* name;
    float maxRange, resolution, power;
    bool wakeUp, onChange;

    std::string dir, dev;  // /sys/bus/iio/devices/iio:deviceN, /dev/iio:deviceN
    int maxRateHz = 0;
    int recordSize = 0, tsOffset = -1;
    std::vector<int> chanOffsets;  // byte offsets of data channels in scan order
    float proxOffsetM = 0;

    std::mutex lock;
    bool enabled = false;
    int64_t periodNs = 200000000;
    std::atomic<bool> stop{false};
    std::thread thread;
    float lastProx = -1;  // last on-change value (prox cm / light lux)
};

int storageBytes(const std::string& type) {  // "le:s32/32>>0" -> 4
    size_t slash = type.find('/');
    return slash == std::string::npos ? 0 : atoi(type.c_str() + slash + 1) / 8;
}

bool probeIio(IioSensor& s) {
    DIR* d = opendir("/sys/bus/iio/devices");
    if (!d) return false;
    while (dirent* e = readdir(d)) {
        std::string dir = std::string("/sys/bus/iio/devices/") + e->d_name;
        if (strncmp(e->d_name, "iio:device", 10) == 0 && readStr(dir + "/name") == s.iioName) {
            s.dir = dir;
            s.dev = std::string("/dev/") + e->d_name;
        }
    }
    closedir(d);
    if (s.dir.empty()) return false;

    // Enable every scan element and compute the record layout (IIO aligns each to its size).
    struct Ch { int index, bytes; bool ts; };
    std::vector<Ch> chans;
    DIR* se = opendir((s.dir + "/scan_elements").c_str());
    if (!se) return false;
    while (dirent* e = readdir(se)) {
        std::string n = e->d_name;
        if (n.size() < 4 || n.compare(n.size() - 3, 3, "_en") != 0) continue;
        std::string base = s.dir + "/scan_elements/" + n.substr(0, n.size() - 3);
        writeStr(s.dir + "/scan_elements/" + n, "1");
        chans.push_back({atoi(readStr(base + "_index").c_str()), storageBytes(readStr(base + "_type")),
                         n.find("timestamp") != std::string::npos});
    }
    closedir(se);
    std::sort(chans.begin(), chans.end(), [](const Ch& a, const Ch& b) { return a.index < b.index; });
    int off = 0, maxAlign = 1;
    for (auto& c : chans) {
        if (c.bytes <= 0) return false;
        off = (off + c.bytes - 1) / c.bytes * c.bytes;
        if (c.ts) s.tsOffset = off; else s.chanOffsets.push_back(off);
        off += c.bytes;
        maxAlign = std::max(maxAlign, c.bytes);
    }
    s.recordSize = (off + maxAlign - 1) / maxAlign * maxAlign;

    // After the first buffer enable the driver reports the maximum rate here.
    s.maxRateHz = atoi(readStr(s.dir + "/" + s.chanPrefix + "_sampling_frequency").c_str());
    if (s.maxRateHz <= 0) s.maxRateHz = 50;
    if (s.type == SensorType::PROXIMITY) {
        // in_proximity_offset = range in meters (driver: offset = range / 65536).
        s.proxOffsetM = atof(readStr(s.dir + "/in_proximity_offset").c_str());
    }
    ALOGI("%s: %s, record %d bytes, %zu channels, max %d Hz", s.name, s.dir.c_str(), s.recordSize,
          s.chanOffsets.size(), s.maxRateHz);
    return true;
}

class Sensors : public BnSensors {
  public:
    Sensors() {
        // handle, iio name, sysfs prefix, type, name, maxRange, resolution, power(mA), wake, onChange
        add(1, "qcom-smgr-accel", "in_accel", SensorType::ACCELEROMETER, "Accelerometer",
            39.2266f, 0.0012f, 0.2f, false, false);
        add(2, "qcom-smgr-gyro", "in_anglvel", SensorType::GYROSCOPE, "Gyroscope", 34.9066f,
            0.0011f, 6.1f, false, false);
        add(3, "qcom-smgr-mag", "in_magn", SensorType::MAGNETIC_FIELD, "Magnetometer", 4912.0f,
            0.15f, 0.5f, false, false);
        add(4, "qcom-smgr-prox", "in_proximity", SensorType::PROXIMITY, "Proximity", kProxFarCm,
            kProxFarCm, 0.1f, true, true);
        // Secondary data type of the SMGR prox/light sensor (kernel: qcom-smgr-light), lux.
        add(5, "qcom-smgr-light", "in_illuminance", SensorType::LIGHT, "Ambient Light", 10000.0f,
            1.0f, 0.1f, false, true);
    }

    ndk::ScopedAStatus getSensorsList(std::vector<SensorInfo>* out) override {
        for (auto& s : sensors_) {
            SensorInfo i;
            i.sensorHandle = s->handle;
            i.name = s->name;
            i.vendor = "Qualcomm SMGR (shamrock)";
            i.version = 1;
            i.type = s->type;
            i.maxRange = s->maxRange;
            i.resolution = s->resolution;
            i.power = s->power;
            i.minDelayUs = s->onChange ? 0 : 1000000 / s->maxRateHz;
            i.maxDelayUs = s->onChange ? 0 : 1000000;
            i.flags = (s->wakeUp ? SensorInfo::SENSOR_FLAG_BITS_WAKE_UP : 0) |
                      (s->onChange ? SensorInfo::SENSOR_FLAG_BITS_ON_CHANGE_MODE : 0);
            out->push_back(i);
        }
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus setOperationMode(ISensors::OperationMode mode) override {
        return mode == ISensors::OperationMode::NORMAL
                       ? ndk::ScopedAStatus::ok()
                       : ndk::ScopedAStatus::fromServiceSpecificError(ISensors::ERROR_BAD_VALUE);
    }

    ndk::ScopedAStatus activate(int32_t handle, bool enabled) override {
        IioSensor* s = find(handle);
        if (!s) return ndk::ScopedAStatus::fromServiceSpecificError(ISensors::ERROR_BAD_VALUE);
        std::lock_guard<std::mutex> l(s->lock);
        if (enabled == s->enabled) return ndk::ScopedAStatus::ok();
        if (enabled) {
            start(*s);
        } else {
            stopSensor(*s);
        }
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus batch(int32_t handle, int64_t periodNs, int64_t) override {
        IioSensor* s = find(handle);
        if (!s) return ndk::ScopedAStatus::fromServiceSpecificError(ISensors::ERROR_BAD_VALUE);
        std::lock_guard<std::mutex> l(s->lock);
        s->periodNs = periodNs;
        if (s->enabled && !s->onChange) {  // apply the new rate
            stopSensor(*s);
            start(*s);
        }
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus flush(int32_t handle) override {
        IioSensor* s = find(handle);
        if (!s) return ndk::ScopedAStatus::fromServiceSpecificError(ISensors::ERROR_BAD_VALUE);
        Event ev;
        ev.timestamp = 0;
        ev.sensorHandle = handle;
        ev.sensorType = SensorType::META_DATA;
        Event::EventPayload::MetaData meta;
        meta.what = Event::EventPayload::MetaData::MetaDataEventType::META_DATA_FLUSH_COMPLETE;
        ev.payload.set<Event::EventPayload::meta>(meta);
        post(ev, false);
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus initialize(
            const MQDescriptor<Event, SynchronizedReadWrite>& eventQ,
            const MQDescriptor<int32_t, SynchronizedReadWrite>& wakeQ,
            const std::shared_ptr<ISensorsCallback>& cb) override {
        for (auto& s : sensors_) {
            std::lock_guard<std::mutex> l(s->lock);
            if (s->enabled) stopSensor(*s);
        }
        std::lock_guard<std::mutex> l(qLock_);
        events_ = std::make_unique<Fmq>();
        wakeLocks_ = std::make_unique<Fmq>();
        if (!events_->init(eventQ, sizeof(Event)) || !wakeLocks_->init(wakeQ, sizeof(int32_t))) {
            events_.reset();
            wakeLocks_.reset();
            return ndk::ScopedAStatus::fromServiceSpecificError(ISensors::ERROR_BAD_VALUE);
        }
        callback_ = cb;
        if (!wakeThread_.joinable()) wakeThread_ = std::thread(&Sensors::wakeLockLoop, this);
        ALOGI("initialized, event size %zu", sizeof(Event));
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus injectSensorData(const Event&) override {
        return ndk::ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
    }
    ndk::ScopedAStatus registerDirectChannel(const ISensors::SharedMemInfo&, int32_t*) override {
        return ndk::ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
    }
    ndk::ScopedAStatus unregisterDirectChannel(int32_t) override {
        return ndk::ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
    }
    ndk::ScopedAStatus configDirectReport(int32_t, int32_t, ISensors::RateLevel, int32_t*) override {
        return ndk::ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
    }

  private:
    void add(int handle, const char* iio, const char* prefix, SensorType type, const char* name,
             float range, float res, float power, bool wake, bool onChange) {
        auto s = std::make_unique<IioSensor>();
        s->handle = handle;
        s->iioName = iio;
        s->chanPrefix = prefix;
        s->type = type;
        s->name = name;
        s->maxRange = range;
        s->resolution = res;
        s->power = power;
        s->wakeUp = wake;
        s->onChange = onChange;
        if (probeIio(*s)) sensors_.push_back(std::move(s));
        else ALOGW("%s (%s) not found", name, iio);
    }

    IioSensor* find(int handle) {
        for (auto& s : sensors_)
            if (s->handle == handle) return s.get();
        return nullptr;
    }

    void start(IioSensor& s) {
        int hz = s.maxRateHz;
        if (!s.onChange && s.periodNs > 0) {
            hz = (int)std::ceil(1e9 / (double)s.periodNs);
            hz = std::max(1, std::min(hz, s.maxRateHz));
        }
        writeStr(s.dir + "/" + s.chanPrefix + "_sampling_frequency", std::to_string(hz));
        writeStr(s.dir + "/buffer/length", "64");
        s.lastProx = -1;
        s.stop = false;
        if (!writeStr(s.dir + "/buffer/enable", "1")) ALOGE("%s: buffer enable failed", s.name);
        s.thread = std::thread(&Sensors::readLoop, this, &s);
        s.enabled = true;
        ALOGI("%s on, %d Hz", s.name, hz);
    }

    void stopSensor(IioSensor& s) {
        s.stop = true;
        if (s.thread.joinable()) s.thread.join();
        writeStr(s.dir + "/buffer/enable", "0");
        s.enabled = false;
        ALOGI("%s off", s.name);
    }

    void readLoop(IioSensor* s) {
        int fd = open(s->dev.c_str(), O_RDONLY | O_CLOEXEC | O_NONBLOCK);
        if (fd < 0) {
            ALOGE("%s: open %s: %s", s->name, s->dev.c_str(), strerror(errno));
            return;
        }
        std::vector<uint8_t> buf(s->recordSize * 16);
        while (!s->stop) {
            pollfd p = {fd, POLLIN, 0};
            if (poll(&p, 1, 200) <= 0) continue;
            ssize_t n = read(fd, buf.data(), buf.size());
            if (n <= 0) continue;
            int64_t now = nowBoottimeNs();
            for (ssize_t o = 0; o + s->recordSize <= n; o += s->recordSize)
                handleRecord(*s, buf.data() + o, now);
        }
        close(fd);
    }

    void handleRecord(IioSensor& s, const uint8_t* rec, int64_t ts) {
        int32_t v[3] = {};
        for (size_t i = 0; i < s.chanOffsets.size() && i < 3; i++)
            memcpy(&v[i], rec + s.chanOffsets[i], 4);
        Event ev;
        ev.timestamp = ts;
        ev.sensorHandle = s.handle;
        ev.sensorType = s.type;
        if (s.type == SensorType::LIGHT) {
            float lux = std::max(0.0f, v[0] * kQ16);
            if (lux == s.lastProx) return;  // on-change
            s.lastProx = lux;
            ev.payload.set<Event::EventPayload::scalar>(lux);
            post(ev, false);
            return;
        }
        if (s.type == SensorType::PROXIMITY) {
            // Driver: distance = range * (1 - raw/65536). Report near (0) / far (maxRange).
            float distM = s.proxOffsetM * (1.0f - v[0] * kQ16);
            float cm = distM * 100.0f < kProxFarCm * 0.5f ? 0.0f : kProxFarCm;
            if (cm == s.lastProx) return;
            s.lastProx = cm;
            ev.payload.set<Event::EventPayload::scalar>(cm);
            post(ev, s.wakeUp);
            return;
        }
        float k = kQ16 * (s.type == SensorType::MAGNETIC_FIELD ? 100.0f : 1.0f);  // gauss -> uT
        Event::EventPayload::Vec3 vec;
        vec.x = v[1] * k;   // NED -> Android
        vec.y = v[0] * k;
        vec.z = -v[2] * k;
        vec.status = SensorStatus::ACCURACY_HIGH;
        ev.payload.set<Event::EventPayload::vec3>(vec);
        post(ev, false);
    }

    void post(const Event& ev, bool wakeUp) {
        std::lock_guard<std::mutex> l(qLock_);
        if (!events_) return;
        if (wakeUp) {
            // Held until the framework acknowledges it through the wake lock queue (1 s cap).
            writeStr("/sys/power/wake_lock", "SensorsHAL_WAKEUP 1000000000");
            pendingWake_++;
        }
        if (!events_->write(&ev, 1)) {
            if (++dropped_ % 100 == 1) ALOGW("event queue full, dropped %d", dropped_);
            return;
        }
        events_->wake(ISensors::EVENT_QUEUE_FLAG_BITS_READ_AND_PROCESS);
    }

    void wakeLockLoop() {
        for (;;) {
            Fmq* q;
            {
                std::lock_guard<std::mutex> l(qLock_);
                q = wakeLocks_.get();
            }
            if (!q) { usleep(100000); continue; }
            q->wait(ISensors::WAKE_LOCK_QUEUE_FLAG_BITS_DATA_WRITTEN, 1000000000LL);
            int32_t counts[16];
            size_t n;
            std::lock_guard<std::mutex> l(qLock_);
            while ((n = wakeLocks_->read(counts, 16)) > 0)
                for (size_t i = 0; i < n; i++) pendingWake_ -= counts[i];
            if (pendingWake_ <= 0) {
                pendingWake_ = 0;
                writeStr("/sys/power/wake_unlock", "SensorsHAL_WAKEUP");
            }
        }
    }

    std::vector<std::unique_ptr<IioSensor>> sensors_;
    std::mutex qLock_;
    std::unique_ptr<Fmq> events_, wakeLocks_;
    std::shared_ptr<ISensorsCallback> callback_;
    std::thread wakeThread_;
    int pendingWake_ = 0, dropped_ = 0;
};

}  // namespace

// sensorservice reads the list once: wait (bounded) until the ADSP sensors have shown up.
void waitForIio() {
    // The light device is optional (only if SMGR reports a secondary data type): wait for all
    // five, but go on 3 s after the four main ones are there.
    const char* names[] = {"qcom-smgr-accel", "qcom-smgr-gyro", "qcom-smgr-mag", "qcom-smgr-prox",
                           "qcom-smgr-light"};
    int fourSince = -1;
    for (int t = 0; t < 300; t++) {
        int found = 0;
        if (DIR* d = opendir("/sys/bus/iio/devices")) {
            while (dirent* e = readdir(d)) {
                std::string n = readStr(std::string("/sys/bus/iio/devices/") + e->d_name + "/name");
                for (auto* want : names) found += (n == want);
            }
            closedir(d);
        }
        if (found == 5) { ALOGI("all IIO sensors present after %d ms", t * 100); return; }
        if (found == 4 && fourSince < 0) fourSince = t;
        if (fourSince >= 0 && t - fourSince >= 30) {
            ALOGW("no ambient light device, going on with %d sensors", found);
            return;
        }
        usleep(100000);
    }
    ALOGW("timed out waiting for IIO sensors");
}

int main() {
    waitForIio();
    ABinderProcess_setThreadPoolMaxThreadCount(4);
    ABinderProcess_startThreadPool();
    auto sensors = ndk::SharedRefBase::make<Sensors>();
    const std::string instance = std::string(Sensors::descriptor) + "/default";
    if (AServiceManager_addService(sensors->asBinder().get(), instance.c_str()) != STATUS_OK) {
        ALOGE("addService %s failed", instance.c_str());
        return EXIT_FAILURE;
    }
    ABinderProcess_joinThreadPool();
    return EXIT_FAILURE;
}
