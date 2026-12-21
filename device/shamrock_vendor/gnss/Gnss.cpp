// Minimal AIDL GNSS HAL (android.hardware.gnss.IGnss/default, V7) for
// General Mobile GM 5 Plus (shamrock), mainline 7.1 kernel.
//
// The Qualcomm MSM8952 modem exposes GNSS location through QMI LOC (service
// 0x10, version 2) over QRTR.  This HAL talks QMI LOC directly, asks the
// modem location engine for position / SV / NMEA indications and forwards them
// to the Android GNSS framework through IGnssCallback.  Standalone satellite
// fixes do not need a SIM or a data connection.
//
// QMI wire format used here (all little endian):
//   struct qmi_header { u8 type; u16 txn; u16 msg; u16 len; }  (7 bytes)
//   request  type=0, response type=2, indication type=4
//   TLVs: u8 id; u16 len; bytes...
// QMI LOC v02 message IDs and TLV numbering follow Qualcomm's
// location_service_v02.h.

#include <aidl/android/hardware/gnss/BnAGnss.h>
#include <aidl/android/hardware/gnss/BnAGnssRil.h>
#include <aidl/android/hardware/gnss/BnGnss.h>
#include <aidl/android/hardware/gnss/BnGnssAntennaInfo.h>
#include <aidl/android/hardware/gnss/BnGnssBatching.h>
#include <aidl/android/hardware/gnss/BnGnssConfiguration.h>
#include <aidl/android/hardware/gnss/BnGnssDebug.h>
#include <aidl/android/hardware/gnss/BnGnssMeasurementInterface.h>
#include <aidl/android/hardware/gnss/BnGnssGeofence.h>
#include <aidl/android/hardware/gnss/BnGnssNavigationMessageInterface.h>
#include <aidl/android/hardware/gnss/BnGnssPsds.h>
#include <aidl/android/hardware/gnss/BnGnssPowerIndication.h>
#include <aidl/android/hardware/gnss/gnss_assistance/BnGnssAssistanceInterface.h>
#include <aidl/android/hardware/gnss/visibility_control/BnGnssVisibilityControl.h>
#include <aidl/android/hardware/gnss/measurement_corrections/BnMeasurementCorrectionsInterface.h>
#include <android/binder_manager.h>
#include <android/binder_process.h>
#include <android/log.h>

#include <endian.h>
#include <errno.h>
#include <linux/qrtr.h>
#include <poll.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <cstring>
#include <mutex>
#include <shared_mutex>
#include <string>
#include <thread>
#include <unordered_set>
#include <vector>

#ifndef AF_QIPCRTR
#define AF_QIPCRTR 42
#endif

#define LOG_TAG "gnss.shamrock"
#define ALOGD(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, __VA_ARGS__)
#define ALOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define ALOGW(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG, __VA_ARGS__)
#define ALOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

using aidl::android::hardware::gnss::BlocklistedSource;
using aidl::android::hardware::gnss::ElapsedRealtime;
using aidl::android::hardware::gnss::GnssConstellationType;
using aidl::android::hardware::gnss::GnssData;
using aidl::android::hardware::gnss::GnssLocation;
using aidl::android::hardware::gnss::GnssPowerStats;
using aidl::android::hardware::gnss::GnssSignalType;
using aidl::android::hardware::gnss::IAGnss;
using aidl::android::hardware::gnss::IAGnssRil;
using aidl::android::hardware::gnss::IGnss;
using aidl::android::hardware::gnss::IGnssAntennaInfo;
using aidl::android::hardware::gnss::IGnssAntennaInfoCallback;
using aidl::android::hardware::gnss::IGnssBatching;
using aidl::android::hardware::gnss::IGnssCallback;
using aidl::android::hardware::gnss::IGnssBatching;
using aidl::android::hardware::gnss::IGnssConfiguration;
using aidl::android::hardware::gnss::IGnssGeofence;
using aidl::android::hardware::gnss::IGnssDebug;
using aidl::android::hardware::gnss::IGnssGeofence;
using aidl::android::hardware::gnss::IGnssMeasurementCallback;
using aidl::android::hardware::gnss::IGnssMeasurementInterface;
using aidl::android::hardware::gnss::IGnssNavigationMessageInterface;
using aidl::android::hardware::gnss::IGnssPsdsCallback;
using aidl::android::hardware::gnss::IGnssPowerIndication;
using aidl::android::hardware::gnss::IGnssPowerIndicationCallback;
using aidl::android::hardware::gnss::IGnssPsds;
using aidl::android::hardware::gnss::PsdsType;
using aidl::android::hardware::gnss::gnss_assistance::IGnssAssistanceInterface;
using aidl::android::hardware::gnss::measurement_corrections::IMeasurementCorrectionsInterface;
using aidl::android::hardware::gnss::visibility_control::IGnssVisibilityControl;

namespace aidl::android::hardware::gnss {
namespace {

constexpr uint32_t kQrtrLocService = 0x10;  // QMI_LOC
constexpr uint8_t kQmiLocSessionId = 1;

// QMI LOC v02 message IDs
constexpr uint16_t kQmiLocRegEventsReq = 0x21;
constexpr uint16_t kQmiLocInjectUtcTimeReq = 0x38;
constexpr uint16_t kQmiLocSetEngineLockReq = 0x3a;
constexpr uint16_t kQmiLocSetNmeaTypesReq = 0x3e;
constexpr uint16_t kQmiLocSetOperationModeReq = 0x4a;
constexpr uint16_t kQmiLocStartReq = 0x22;
constexpr uint16_t kQmiLocStopReq = 0x23;
constexpr uint16_t kQmiLocPositionReportInd = 0x24;
constexpr uint16_t kQmiLocGnssSvInfoInd = 0x25;
constexpr uint16_t kQmiLocNmeaInd = 0x26;
constexpr uint16_t kQmiLocEngineStateInd = 0x2b;
constexpr uint16_t kQmiLocFixSessionStateInd = 0x2c;

// QMI LOC event mask bits
constexpr uint64_t kQmiLocEventPositionReport = 1ull << 0;
constexpr uint64_t kQmiLocEventGnssSvInfo = 1ull << 1;
constexpr uint64_t kQmiLocEventNmea = 1ull << 2;
constexpr uint64_t kQmiLocEventEngineState = 1ull << 7;
constexpr uint64_t kQmiLocEventFixSessionState = 1ull << 8;

struct __attribute__((packed)) QmiHeader {
    uint8_t type;
    uint16_t txn;
    uint16_t msg;
    uint16_t len;
};

constexpr uint8_t kQmiRequest = 0;
constexpr uint8_t kQmiResponse = 2;
constexpr uint8_t kQmiIndication = 4;

uint16_t rd16(const uint8_t* p) {
    uint16_t v;
    std::memcpy(&v, p, sizeof(v));
    return le16toh(v);
}

uint32_t rd32(const uint8_t* p) {
    uint32_t v;
    std::memcpy(&v, p, sizeof(v));
    return le32toh(v);
}

uint64_t realtimeMs() {
    timespec ts{};
    clock_gettime(CLOCK_REALTIME, &ts);
    return static_cast<uint64_t>(ts.tv_sec) * 1000ull +
           static_cast<uint64_t>(ts.tv_nsec) / 1000000ull;
}

uint64_t elapsedRealtimeMs() {
#ifdef CLOCK_BOOTTIME
    timespec ts{};
    clock_gettime(CLOCK_BOOTTIME, &ts);
    return static_cast<uint64_t>(ts.tv_sec) * 1000ull +
           static_cast<uint64_t>(ts.tv_nsec) / 1000000ull;
#else
    return realtimeMs();
#endif
}

uint64_t rd64(const uint8_t* p) {
    uint64_t v;
    std::memcpy(&v, p, sizeof(v));
    return le64toh(v);
}

float rdf(const uint8_t* p) {
    float v;
    std::memcpy(&v, p, sizeof(v));
    return v;
}

double rdd(const uint8_t* p) {
    double v;
    std::memcpy(&v, p, sizeof(v));
    return v;
}

int64_t elapsedRealtimeNs() {
    struct timespec ts;
    clock_gettime(CLOCK_BOOTTIME, &ts);
    return static_cast<int64_t>(ts.tv_sec) * 1000000000LL + ts.tv_nsec;
}

int64_t utcMillis() {
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    return static_cast<int64_t>(ts.tv_sec) * 1000LL + ts.tv_nsec / 1000000LL;
}

void addTlv(std::vector<uint8_t>* buf, uint8_t id, const void* data, uint16_t len) {
    buf->push_back(id);
    uint16_t le = htole16(len);
    const uint8_t* l = reinterpret_cast<const uint8_t*>(&le);
    buf->insert(buf->end(), l, l + 2);
    const uint8_t* d = static_cast<const uint8_t*>(data);
    buf->insert(buf->end(), d, d + len);
}

template <typename T>
void addTlvLe(std::vector<uint8_t>* buf, uint8_t id, T value) {
    if constexpr (sizeof(T) == 1) {
        addTlv(buf, id, &value, 1);
    } else if constexpr (sizeof(T) == 2) {
        uint16_t le = htole16(value);
        addTlv(buf, id, &le, 2);
    } else if constexpr (sizeof(T) == 4) {
        uint32_t le = htole32(value);
        addTlv(buf, id, &le, 4);
    } else if constexpr (sizeof(T) == 8) {
        uint64_t le = htole64(value);
        addTlv(buf, id, &le, 8);
    }
}

struct TlvView {
    uint8_t id;
    uint16_t len;
    const uint8_t* data;
};

template <typename Fn>
void forEachTlv(const uint8_t* pkt, size_t pktLen, Fn fn) {
    if (pktLen < sizeof(QmiHeader)) return;
    size_t off = sizeof(QmiHeader);
    while (off + 3 <= pktLen) {
        TlvView t;
        t.id = pkt[off];
        t.len = static_cast<uint16_t>(pkt[off + 1] | (pkt[off + 2] << 8));
        off += 3;
        if (off + t.len > pktLen) return;
        t.data = pkt + off;
        fn(t);
        off += t.len;
    }
}

const char* signalCodeType() {
    return GnssSignalType::CODE_TYPE_C;
}

double carrierFrequencyFor(GnssConstellationType c) {
    switch (c) {
        case GnssConstellationType::GLONASS:
            return 1598062500.0;
        case GnssConstellationType::BEIDOU:
            return 1561098000.0;
        case GnssConstellationType::GPS:
        case GnssConstellationType::SBAS:
        case GnssConstellationType::QZSS:
        case GnssConstellationType::GALILEO:
        default:
            return 1575420000.0;
    }
}

GnssConstellationType qmiSystemToConstellation(uint32_t system) {
    // qmiLocSvSystemEnumT_v02 values
    switch (system) {
        case 1:  // GPS
            return GnssConstellationType::GPS;
        case 2:  // GALILEO
            return GnssConstellationType::GALILEO;
        case 3:  // SBAS
            return GnssConstellationType::SBAS;
        case 4:  // COMPASS (older name for BeiDou)
            return GnssConstellationType::BEIDOU;
        case 5:  // GLONASS
            return GnssConstellationType::GLONASS;
        case 6:  // BDS
            return GnssConstellationType::BEIDOU;
        case 7:  // QZSS
            return GnssConstellationType::QZSS;
        case 8:  // IRNSS / NavIC
            return GnssConstellationType::IRNSS;
        default:
            return GnssConstellationType::UNKNOWN;
    }
}

// ---------------------------------------------------------------------------
// Extension interfaces.  Only configuration blocklist, power stats and debug
// are implemented; the rest are harmless no-op stubs required by V7 AIDL.
// ---------------------------------------------------------------------------

class GnssConfigurationImpl : public BnGnssConfiguration {
  public:
    ndk::ScopedAStatus setSuplVersion(int32_t) override { return ndk::ScopedAStatus::ok(); }
    ndk::ScopedAStatus setSuplMode(int32_t) override { return ndk::ScopedAStatus::ok(); }
    ndk::ScopedAStatus setLppProfile(int32_t) override { return ndk::ScopedAStatus::ok(); }
    ndk::ScopedAStatus setGlonassPositioningProtocol(int32_t) override {
        return ndk::ScopedAStatus::ok();
    }
    ndk::ScopedAStatus setEmergencySuplPdn(bool) override { return ndk::ScopedAStatus::ok(); }
    ndk::ScopedAStatus setEsExtensionSec(int32_t) override { return ndk::ScopedAStatus::ok(); }

    ndk::ScopedAStatus setBlocklist(
            const std::vector<BlocklistedSource>& blocklist) override {
        std::lock_guard<std::mutex> lock(lock_);
        blocklist_.clear();
        for (const auto& b : blocklist) {
            blocklist_.insert(static_cast<int>(b.constellation) * 1000 + b.svid);
        }
        return ndk::ScopedAStatus::ok();
    }

    bool isBlocklisted(GnssConstellationType c, int32_t svid) {
        std::lock_guard<std::mutex> lock(lock_);
        return blocklist_.count(static_cast<int>(c) * 1000 + svid) != 0;
    }

  private:
    std::mutex lock_;
    std::unordered_set<int> blocklist_;
};

class GnssPsdsImpl : public BnGnssPsds {
  public:
    ndk::ScopedAStatus injectPsdsData(PsdsType, const std::vector<uint8_t>&) override {
        return ndk::ScopedAStatus::ok();
    }
    ndk::ScopedAStatus setCallback(const std::shared_ptr<IGnssPsdsCallback>&) override {
        return ndk::ScopedAStatus::ok();
    }
};

class GnssBatchingImpl : public BnGnssBatching {
  public:
    ndk::ScopedAStatus init(const std::shared_ptr<IGnssBatchingCallback>&) override {
        return ndk::ScopedAStatus::ok();
    }
    ndk::ScopedAStatus getBatchSize(int32_t* size) override {
        if (!size) return ndk::ScopedAStatus::fromExceptionCode(EX_ILLEGAL_ARGUMENT);
        *size = 0;
        return ndk::ScopedAStatus::ok();
    }
    ndk::ScopedAStatus start(const IGnssBatching::Options&) override {
        return ndk::ScopedAStatus::ok();
    }
    ndk::ScopedAStatus flush() override { return ndk::ScopedAStatus::ok(); }
    ndk::ScopedAStatus stop() override { return ndk::ScopedAStatus::ok(); }
    ndk::ScopedAStatus cleanup() override { return ndk::ScopedAStatus::ok(); }
};

class GnssGeofenceImpl : public BnGnssGeofence {
  public:
    ndk::ScopedAStatus setCallback(const std::shared_ptr<IGnssGeofenceCallback>&) override {
        return ndk::ScopedAStatus::ok();
    }
    ndk::ScopedAStatus addGeofence(int32_t, double, double, double, int32_t, int32_t,
                                   int32_t, int32_t) override {
        return ndk::ScopedAStatus::fromServiceSpecificError(IGnss::ERROR_GENERIC);
    }
    ndk::ScopedAStatus pauseGeofence(int32_t) override {
        return ndk::ScopedAStatus::fromServiceSpecificError(IGnss::ERROR_GENERIC);
    }
    ndk::ScopedAStatus resumeGeofence(int32_t, int32_t) override {
        return ndk::ScopedAStatus::fromServiceSpecificError(IGnss::ERROR_GENERIC);
    }
    ndk::ScopedAStatus removeGeofence(int32_t) override {
        return ndk::ScopedAStatus::fromServiceSpecificError(IGnss::ERROR_GENERIC);
    }
};

class GnssNavigationMessageImpl : public BnGnssNavigationMessageInterface {
  public:
    ndk::ScopedAStatus setCallback(
            const std::shared_ptr<IGnssNavigationMessageCallback>&) override {
        return ndk::ScopedAStatus::ok();
    }
    ndk::ScopedAStatus close() override { return ndk::ScopedAStatus::ok(); }
};

class MeasurementCorrectionsImpl
        : public aidl::android::hardware::gnss::measurement_corrections::
                  BnMeasurementCorrectionsInterface {
  public:
    ndk::ScopedAStatus setCorrections(
            const aidl::android::hardware::gnss::measurement_corrections::MeasurementCorrections&)
            override {
        return ndk::ScopedAStatus::ok();
    }
    ndk::ScopedAStatus setCallback(
            const std::shared_ptr<aidl::android::hardware::gnss::measurement_corrections::
                                          IMeasurementCorrectionsCallback>&) override {
        return ndk::ScopedAStatus::ok();
    }
};

class GnssMeasurementImpl : public BnGnssMeasurementInterface {
  public:
    ndk::ScopedAStatus setCallback(
            const std::shared_ptr<IGnssMeasurementCallback>&, bool, bool) override {
        return ndk::ScopedAStatus::ok();
    }
    ndk::ScopedAStatus close() override { return ndk::ScopedAStatus::ok(); }
    ndk::ScopedAStatus setCallbackWithOptions(
            const std::shared_ptr<IGnssMeasurementCallback>&,
            const IGnssMeasurementInterface::Options&) override {
        return ndk::ScopedAStatus::ok();
    }
};

class GnssPowerIndicationImpl : public BnGnssPowerIndication {
  public:
    ndk::ScopedAStatus setCallback(
            const std::shared_ptr<IGnssPowerIndicationCallback>& callback) override {
        std::lock_guard<std::mutex> lock(lock_);
        callback_ = callback;
        if (callback) {
            (void)callback->setCapabilitiesCb(IGnssPowerIndicationCallback::CAPABILITY_TOTAL);
        }
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus requestGnssPowerStats() override {
        std::shared_ptr<IGnssPowerIndicationCallback> callback;
        {
            std::lock_guard<std::mutex> lock(lock_);
            callback = callback_;
        }
        if (!callback) return ndk::ScopedAStatus::ok();
        GnssPowerStats stats{};
        stats.elapsedRealtime.flags =
                ElapsedRealtime::HAS_TIMESTAMP_NS | ElapsedRealtime::HAS_TIME_UNCERTAINTY_NS;
        stats.elapsedRealtime.timestampNs = elapsedRealtimeNs();
        stats.elapsedRealtime.timeUncertaintyNs = 1000000.0;
        stats.totalEnergyMilliJoule = 0.0;
        (void)callback->gnssPowerStatsCb(stats);
        return ndk::ScopedAStatus::ok();
    }

  private:
    std::mutex lock_;
    std::shared_ptr<IGnssPowerIndicationCallback> callback_;
};

class AGnssImpl : public BnAGnss {
  public:
    ndk::ScopedAStatus setCallback(const std::shared_ptr<IAGnssCallback>&) override {
        return ndk::ScopedAStatus::ok();
    }
    ndk::ScopedAStatus dataConnClosed() override { return ndk::ScopedAStatus::ok(); }
    ndk::ScopedAStatus dataConnFailed() override { return ndk::ScopedAStatus::ok(); }
    ndk::ScopedAStatus setServer(IAGnssCallback::AGnssType, const std::string&,
                                 int32_t) override {
        return ndk::ScopedAStatus::ok();
    }
    ndk::ScopedAStatus dataConnOpen(int64_t, const std::string&, ApnIpType) override {
        return ndk::ScopedAStatus::ok();
    }
};

class AGnssRilImpl : public BnAGnssRil {
  public:
    ndk::ScopedAStatus setCallback(const std::shared_ptr<IAGnssRilCallback>&) override {
        return ndk::ScopedAStatus::ok();
    }
    ndk::ScopedAStatus setRefLocation(const AGnssRefLocation&) override {
        return ndk::ScopedAStatus::ok();
    }
    ndk::ScopedAStatus setSetId(SetIdType, const std::string&) override {
        return ndk::ScopedAStatus::ok();
    }
    ndk::ScopedAStatus updateNetworkState(const NetworkAttributes&) override {
        return ndk::ScopedAStatus::ok();
    }
    ndk::ScopedAStatus injectNiSuplMessageData(const std::vector<uint8_t>&,
                                               int32_t) override {
        return ndk::ScopedAStatus::ok();
    }
};

class GnssDebugImpl : public BnGnssDebug {
  public:
    ndk::ScopedAStatus getDebugData(IGnssDebug::DebugData* data) override {
        if (!data) return ndk::ScopedAStatus::fromExceptionCode(EX_ILLEGAL_ARGUMENT);
        *data = IGnssDebug::DebugData{};
        return ndk::ScopedAStatus::ok();
    }
};

class GnssVisibilityControlImpl : public visibility_control::BnGnssVisibilityControl {
  public:
    ndk::ScopedAStatus enableNfwLocationAccess(const std::vector<std::string>&) override {
        return ndk::ScopedAStatus::ok();
    }
    ndk::ScopedAStatus setCallback(
            const std::shared_ptr<visibility_control::IGnssVisibilityControlCallback>&) override {
        return ndk::ScopedAStatus::ok();
    }
};

class GnssAntennaInfoImpl : public BnGnssAntennaInfo {
  public:
    ndk::ScopedAStatus setCallback(
            const std::shared_ptr<IGnssAntennaInfoCallback>&) override {
        return ndk::ScopedAStatus::ok();
    }
    ndk::ScopedAStatus close() override { return ndk::ScopedAStatus::ok(); }
};

class GnssAssistanceImpl : public gnss_assistance::BnGnssAssistanceInterface {
  public:
    ndk::ScopedAStatus injectGnssAssistance(
            const gnss_assistance::GnssAssistance&) override {
        return ndk::ScopedAStatus::ok();
    }
    ndk::ScopedAStatus setCallback(
            const std::shared_ptr<gnss_assistance::IGnssAssistanceCallback>&) override {
        return ndk::ScopedAStatus::ok();
    }
};

// ---------------------------------------------------------------------------
// Main GNSS HAL
// ---------------------------------------------------------------------------

class Gnss : public BnGnss {
  public:
    Gnss()
        : config_(ndk::SharedRefBase::make<GnssConfigurationImpl>()),
          measurement_(ndk::SharedRefBase::make<GnssMeasurementImpl>()),
          psds_(ndk::SharedRefBase::make<GnssPsdsImpl>()),
          batching_(ndk::SharedRefBase::make<GnssBatchingImpl>()),
          geofence_(ndk::SharedRefBase::make<GnssGeofenceImpl>()),
          navMessage_(ndk::SharedRefBase::make<GnssNavigationMessageImpl>()),
          corrections_(ndk::SharedRefBase::make<MeasurementCorrectionsImpl>()),
          power_(ndk::SharedRefBase::make<GnssPowerIndicationImpl>()),
          agnss_(ndk::SharedRefBase::make<AGnssImpl>()),
          agnssRil_(ndk::SharedRefBase::make<AGnssRilImpl>()),
          debug_(ndk::SharedRefBase::make<GnssDebugImpl>()),
          visibility_(ndk::SharedRefBase::make<GnssVisibilityControlImpl>()),
          antenna_(ndk::SharedRefBase::make<GnssAntennaInfoImpl>()),
          assistance_(ndk::SharedRefBase::make<GnssAssistanceImpl>()) {
        worker_ = std::thread([this] { workerLoop(); });
    }

    ~Gnss() override {
        running_.store(false);
        if (worker_.joinable()) worker_.join();
        closeQrtrLocked();
    }

    ndk::ScopedAStatus setCallback(
            const std::shared_ptr<IGnssCallback>& callback) override {
        if (!callback) {
            return ndk::ScopedAStatus::fromExceptionCode(EX_ILLEGAL_ARGUMENT);
        }
        {
            std::lock_guard<std::mutex> lock(lock_);
            callback_ = callback;
        }

        const int32_t capabilities =
                IGnssCallback::CAPABILITY_SCHEDULING |
                IGnssCallback::CAPABILITY_SATELLITE_BLOCKLIST;
        auto st = callback->gnssSetCapabilitiesCb(capabilities);
        if (!st.isOk()) ALOGW("gnssSetCapabilitiesCb failed");

        IGnssCallback::GnssSystemInfo info{};
        info.yearOfHw = 2015;
        info.name = "shamrock MSM8952 QMI LOC";
        st = callback->gnssSetSystemInfoCb(info);
        if (!st.isOk()) ALOGW("gnssSetSystemInfoCb failed");

        std::vector<GnssSignalType> signals;
        const GnssConstellationType consts[] = {
                GnssConstellationType::GPS,     GnssConstellationType::GLONASS,
                GnssConstellationType::BEIDOU,  GnssConstellationType::GALILEO,
                GnssConstellationType::SBAS,
        };
        for (auto c : consts) {
            GnssSignalType s{};
            s.constellation = c;
            s.carrierFrequencyHz = carrierFrequencyFor(c);
            s.codeType = signalCodeType();
            signals.push_back(s);
        }
        st = callback->gnssSetSignalTypeCapabilitiesCb(signals);
        if (!st.isOk()) ALOGW("gnssSetSignalTypeCapabilitiesCb failed");
        ALOGI("setCallback");
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus start() override {
        bool wasActive = active_.exchange(true);
        if (!wasActive) {
            restart_.store(true);
            ALOGI("start");
        }
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus stop() override {
        if (active_.exchange(false)) ALOGI("stop");
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus close() override {
        active_.store(false);
        {
            std::lock_guard<std::mutex> lock(lock_);
            callback_.reset();
        }
        ALOGI("close");
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus injectTime(int64_t timeMs, int64_t timeReferenceMs,
                                  int32_t uncertaintyMs) override {
        if (timeMs <= 0) return ndk::ScopedAStatus::ok();
        int64_t utc = timeMs;
        if (timeReferenceMs > 0) {
            int64_t elapsed = static_cast<int64_t>(elapsedRealtimeMs());
            if (elapsed > timeReferenceMs) utc += elapsed - timeReferenceMs;
        }
        if (utc < 1000000000000LL) return ndk::ScopedAStatus::ok();
        std::lock_guard<std::mutex> lock(lock_);
        pendingTimeInject_ = true;
        pendingTimeUtcMs_ = static_cast<uint64_t>(utc);
        pendingTimeUncMs_ = uncertaintyMs > 0 ? static_cast<uint32_t>(uncertaintyMs) : 1000u;
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus injectLocation(const GnssLocation&) override {
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus injectBestLocation(const GnssLocation&) override {
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus deleteAidingData(GnssAidingData) override {
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus setPositionMode(const PositionModeOptions& options) override {
        std::lock_guard<std::mutex> lock(lock_);
        int interval = options.minIntervalMs > 0 ? options.minIntervalMs : 1000;
        interval = std::max(100, std::min(interval, 60000));
        int recurrence = options.recurrence == GnssPositionRecurrence::RECURRENCE_SINGLE ? 2 : 1;
        if (interval != minIntervalMs_ || recurrence != recurrence_) {
            minIntervalMs_ = interval;
            recurrence_ = recurrence;
            restart_.store(true);
        }
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus getExtensionPsds(std::shared_ptr<IGnssPsds>* out) override {
        *out = psds_;
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus getExtensionGnssConfiguration(
            std::shared_ptr<IGnssConfiguration>* out) override {
        *out = config_;
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus getExtensionGnssMeasurement(
            std::shared_ptr<IGnssMeasurementInterface>* out) override {
        *out = measurement_;
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus getExtensionGnssPowerIndication(
            std::shared_ptr<IGnssPowerIndication>* out) override {
        *out = power_;
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus getExtensionGnssBatching(
            std::shared_ptr<IGnssBatching>* out) override {
        *out = batching_;
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus getExtensionGnssGeofence(
            std::shared_ptr<IGnssGeofence>* out) override {
        *out = geofence_;
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus getExtensionGnssNavigationMessage(
            std::shared_ptr<IGnssNavigationMessageInterface>* out) override {
        *out = navMessage_;
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus getExtensionAGnss(std::shared_ptr<IAGnss>* out) override {
        *out = agnss_;
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus getExtensionAGnssRil(std::shared_ptr<IAGnssRil>* out) override {
        *out = agnssRil_;
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus getExtensionGnssDebug(
            std::shared_ptr<IGnssDebug>* out) override {
        *out = debug_;
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus getExtensionGnssVisibilityControl(
            std::shared_ptr<IGnssVisibilityControl>* out) override {
        *out = visibility_;
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus getExtensionGnssAntennaInfo(
            std::shared_ptr<IGnssAntennaInfo>* out) override {
        *out = antenna_;
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus getExtensionMeasurementCorrections(
            std::shared_ptr<IMeasurementCorrectionsInterface>* out) override {
        *out = corrections_;
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus startSvStatus() override {
        svEnabled_.store(true);
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus stopSvStatus() override {
        svEnabled_.store(false);
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus startNmea() override {
        nmeaEnabled_.store(true);
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus stopNmea() override {
        nmeaEnabled_.store(false);
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus getExtensionGnssAssistanceInterface(
            std::shared_ptr<IGnssAssistanceInterface>* out) override {
        *out = assistance_;
        return ndk::ScopedAStatus::ok();
    }

  private:
    std::shared_ptr<IGnssCallback> callback() {
        std::lock_guard<std::mutex> lock(lock_);
        return callback_;
    }

    void reportStatus(IGnssCallback::GnssStatusValue status) {
        auto cb = callback();
        if (!cb) return;
        auto st = cb->gnssStatusCb(status);
        if (!st.isOk()) ALOGW("gnssStatusCb failed");
    }

    void reportLocation(const GnssLocation& loc) {
        auto cb = callback();
        if (!cb) return;
        auto st = cb->gnssLocationCb(loc);
        if (!st.isOk()) ALOGW("gnssLocationCb failed");
    }

    void reportSvStatus(const std::vector<IGnssCallback::GnssSvInfo>& list) {
        if (!svEnabled_.load()) return;
        auto cb = callback();
        if (!cb) return;
        auto st = cb->gnssSvStatusCb(list);
        if (!st.isOk()) ALOGW("gnssSvStatusCb failed");
    }

    void reportNmea(const uint8_t* data, size_t len) {
        if (!nmeaEnabled_.load()) return;
        auto cb = callback();
        if (!cb) return;
        while (len > 0 && data[len - 1] == '\0') len--;
        std::string nmea(reinterpret_cast<const char*>(data), len);
        if (nmea.empty()) return;
        auto st = cb->gnssNmeaCb(elapsedRealtimeNs(), nmea);
        if (!st.isOk()) ALOGW("gnssNmeaCb failed");
    }

    void closeQrtrLocked() {
        if (qrtrFd_ >= 0) {
            ::close(qrtrFd_);
            qrtrFd_ = -1;
        }
        locNode_ = 0;
        locPort_ = 0;
    }

    bool openQrtrLocked() {
        closeQrtrLocked();
        int fd = socket(AF_QIPCRTR, SOCK_DGRAM | SOCK_CLOEXEC, 0);
        if (fd < 0) {
            ALOGE("socket(AF_QIPCRTR) failed: %s", strerror(errno));
            return false;
        }
        qrtrFd_ = fd;
        return true;
    }

    bool sendLookupLocked() {
        qrtr_ctrl_pkt pkt{};
        pkt.cmd = htole32(QRTR_TYPE_NEW_LOOKUP);
        pkt.server.service = htole32(kQrtrLocService);
        pkt.server.instance = htole32(0);
        sockaddr_qrtr sq{};
        sq.sq_family = AF_QIPCRTR;
        sq.sq_node = 1;
        sq.sq_port = QRTR_PORT_CTRL;
        ssize_t rc = sendto(qrtrFd_, &pkt, sizeof(pkt), 0,
                            reinterpret_cast<sockaddr*>(&sq), sizeof(sq));
        if (rc < 0) {
            ALOGE("qrtr lookup send failed: %s", strerror(errno));
            return false;
        }
        return true;
    }

    // Find the modem's QMI LOC service (0x10) via a QRTR lookup.  Returns
    // true once locNode_/locPort_ are populated.
    bool findLocServiceLocked(int timeoutMs) {
        locNode_ = 0;
        locPort_ = 0;
        if (!sendLookupLocked()) return false;
        struct timespec start, now;
        clock_gettime(CLOCK_MONOTONIC, &start);
        while (locPort_ == 0) {
            clock_gettime(CLOCK_MONOTONIC, &now);
            int elapsed = (now.tv_sec - start.tv_sec) * 1000 +
                          (now.tv_nsec - start.tv_nsec) / 1000000;
            if (elapsed >= timeoutMs) break;
            pollfd pfd{qrtrFd_, POLLIN, 0};
            int pr = poll(&pfd, 1, 50);
            if (pr <= 0) continue;
            for (;;) {
                uint8_t buf[4096];
                sockaddr_qrtr sq{};
                socklen_t sl = sizeof(sq);
                ssize_t n = recvfrom(qrtrFd_, buf, sizeof(buf), MSG_DONTWAIT,
                                     reinterpret_cast<sockaddr*>(&sq), &sl);
                if (n < 0) break;
                if (sq.sq_port != QRTR_PORT_CTRL ||
                    static_cast<size_t>(n) < sizeof(qrtr_ctrl_pkt)) {
                    continue;
                }
                const qrtr_ctrl_pkt* ctrl =
                        reinterpret_cast<const qrtr_ctrl_pkt*>(buf);
                uint32_t cmd = le32toh(ctrl->cmd);
                if (cmd != QRTR_TYPE_NEW_SERVER) continue;
                uint32_t service = le32toh(ctrl->server.service);
                if (service == kQrtrLocService) {
                    locNode_ = le32toh(ctrl->server.node);
                    locPort_ = le32toh(ctrl->server.port);
                    ALOGI("QMI LOC service found node=%u port=%u", locNode_, locPort_);
                    break;
                }
            }
        }
        return locPort_ != 0;
    }

    bool sendQmiLocked(uint16_t msgId, const std::vector<uint8_t>& tlvs) {
        if (qrtrFd_ < 0 || locPort_ == 0) return false;
        std::vector<uint8_t> pkt(sizeof(QmiHeader) + tlvs.size());
        QmiHeader h{};
        h.type = kQmiRequest;
        h.txn = htole16(++txn_);
        h.msg = htole16(msgId);
        h.len = htole16(tlvs.size());
        std::memcpy(pkt.data(), &h, sizeof(h));
        if (!tlvs.empty()) std::memcpy(pkt.data() + sizeof(h), tlvs.data(), tlvs.size());
        sockaddr_qrtr sq{};
        sq.sq_family = AF_QIPCRTR;
        sq.sq_node = locNode_;
        sq.sq_port = locPort_;
        ssize_t rc = sendto(qrtrFd_, pkt.data(), pkt.size(), 0,
                            reinterpret_cast<sockaddr*>(&sq), sizeof(sq));
        if (rc < 0) {
            ALOGE("QMI send msg 0x%x failed: %s", msgId, strerror(errno));
            return false;
        }
        return true;
    }

    bool injectUtcTimeLocked(uint64_t utcMs, uint32_t uncertaintyMs) {
        std::vector<uint8_t> tlvs;
        addTlvLe(&tlvs, 0x01, static_cast<uint64_t>(utcMs));
        addTlvLe(&tlvs, 0x02, static_cast<uint32_t>(uncertaintyMs));
        if (!sendQmiLocked(kQmiLocInjectUtcTimeReq, tlvs)) return false;
        ALOGI("QMI LOC inject UTC time=%llu ms unc=%u ms",
              static_cast<unsigned long long>(utcMs), uncertaintyMs);
        return true;
    }

    bool setEngineLockNoneLocked() {
        std::vector<uint8_t> tlvs;
        // eQMI_LOC_LOCK_NONE_V02 == 1.  The modem boots with a test/MT lock,
        // which suppresses normal satellite tracking.
        addTlvLe(&tlvs, 0x01, uint32_t{1});
        if (!sendQmiLocked(kQmiLocSetEngineLockReq, tlvs)) return false;
        ALOGI("QMI LOC clear engine lock");
        return true;
    }

    bool setOperationModeLocked() {
        std::vector<uint8_t> tlvs;
        // eQMI_LOC_OPER_MODE_STANDALONE_V02 == 4
        addTlvLe(&tlvs, 0x01, uint32_t{4});
        if (!sendQmiLocked(kQmiLocSetOperationModeReq, tlvs)) return false;
        ALOGI("QMI LOC set operation mode standalone");
        return true;
    }

    bool setNmeaTypesLocked() {
        std::vector<uint8_t> tlvs;
        // GGA | RMC | GSV | GSA | VTG plus GLGSV/GNGSA/GNGNS (0x39f).
        addTlvLe(&tlvs, 0x01, uint32_t{0x39f});
        if (!sendQmiLocked(kQmiLocSetNmeaTypesReq, tlvs)) return false;
        ALOGI("QMI LOC enable NMEA GGA/RMC/GSV/GSA/VTG");
        return true;
    }

    bool registerEventsLocked() {
        std::vector<uint8_t> tlvs;
        uint64_t mask = kQmiLocEventPositionReport | kQmiLocEventGnssSvInfo |
                        kQmiLocEventNmea | kQmiLocEventEngineState |
                        kQmiLocEventFixSessionState;
        addTlvLe(&tlvs, 0x01, mask);
        if (!sendQmiLocked(kQmiLocRegEventsReq, tlvs)) return false;
        ALOGI("QMI LOC register events mask=0x%llx", static_cast<unsigned long long>(mask));
        return true;
    }

    bool startSessionLocked() {
        int interval;
        int recurrence;
        {
            std::lock_guard<std::mutex> lock(lock_);
            interval = minIntervalMs_;
            recurrence = recurrence_;
        }
        std::vector<uint8_t> tlvs;
        addTlvLe(&tlvs, 0x01, kQmiLocSessionId);       // session ID
        addTlvLe(&tlvs, 0x10, recurrence);             // 1 periodic, 2 single
        addTlvLe(&tlvs, 0x11, uint32_t{3});            // accuracy high
        addTlvLe(&tlvs, 0x12, uint32_t{1});            // intermediate reports on
        addTlvLe(&tlvs, 0x13, static_cast<uint32_t>(interval));
        if (!sendQmiLocked(kQmiLocStartReq, tlvs)) return false;
        ALOGI("QMI LOC start session interval=%d ms recurrence=%d", interval, recurrence);
        return true;
    }

    bool stopSessionLocked() {
        std::vector<uint8_t> tlvs;
        addTlvLe(&tlvs, 0x01, kQmiLocSessionId);
        bool ok = sendQmiLocked(kQmiLocStopReq, tlvs);
        ALOGI("QMI LOC stop session");
        return ok;
    }

    // --- QMI indication handlers -------------------------------------------

    void handlePositionReport(const uint8_t* pkt, size_t len) {
        bool hasStatus = false, hasSessionId = false;
        uint32_t status = 1;
        uint8_t sessionId = 0;
        bool hasLat = false, hasLon = false;
        double lat = 0, lon = 0;
        bool hasHorCirc = false, hasHorMinor = false, hasHorMajor = false;
        float horCirc = 0, horMinor = 0, horMajor = 0;
        bool hasSpeed = false, hasSpeedUnc = false;
        float speed = 0, speedUnc = 0;
        bool hasAltEllipsoid = false, hasAltMsl = false, hasVertUnc = false;
        float altEllipsoid = 0, altMsl = 0, vertUnc = 0;
        bool hasHeading = false, hasHeadingUnc = false;
        float heading = 0, headingUnc = 0;
        bool hasTech = false;
        uint32_t tech = 0;
        bool hasTimestamp = false;
        uint64_t timestampUtc = 0;
        bool hasTimeUnc = false;
        float timeUnc = 0;
        bool hasAltitudeAssumed = false;
        uint8_t altitudeAssumed = 0;
        bool hasFixId = false;
        uint32_t fixId = 0;

        forEachTlv(pkt, len, [&](const TlvView& t) {
            switch (t.id) {
                case 0x01:
                    if (t.len >= 4) { status = rd32(t.data); hasStatus = true; }
                    break;
                case 0x02:
                    if (t.len >= 1) { sessionId = t.data[0]; hasSessionId = true; }
                    break;
                case 0x10:
                    if (t.len >= 8) { lat = rdd(t.data); hasLat = true; }
                    break;
                case 0x11:
                    if (t.len >= 8) { lon = rdd(t.data); hasLon = true; }
                    break;
                case 0x12:
                    if (t.len >= 4) { horCirc = rdf(t.data); hasHorCirc = true; }
                    break;
                case 0x13:
                    if (t.len >= 4) { horMinor = rdf(t.data); hasHorMinor = true; }
                    break;
                case 0x14:
                    if (t.len >= 4) { horMajor = rdf(t.data); hasHorMajor = true; }
                    break;
                case 0x18:
                    if (t.len >= 4) { speed = rdf(t.data); hasSpeed = true; }
                    break;
                case 0x19:
                    if (t.len >= 4) { speedUnc = rdf(t.data); hasSpeedUnc = true; }
                    break;
                case 0x1a:
                    if (t.len >= 4) { altEllipsoid = rdf(t.data); hasAltEllipsoid = true; }
                    break;
                case 0x1b:
                    if (t.len >= 4) { altMsl = rdf(t.data); hasAltMsl = true; }
                    break;
                case 0x1c:
                    if (t.len >= 4) { vertUnc = rdf(t.data); hasVertUnc = true; }
                    break;
                case 0x20:
                    if (t.len >= 4) { heading = rdf(t.data); hasHeading = true; }
                    break;
                case 0x21:
                    if (t.len >= 4) { headingUnc = rdf(t.data); hasHeadingUnc = true; }
                    break;
                case 0x23:
                    if (t.len >= 4) { tech = rd32(t.data); hasTech = true; }
                    break;
                case 0x25:
                    if (t.len >= 8) { timestampUtc = rd64(t.data); hasTimestamp = true; }
                    break;
                case 0x28:
                    if (t.len >= 4) { timeUnc = rdf(t.data); hasTimeUnc = true; }
                    break;
                case 0x2b:
                    if (t.len >= 4) { fixId = rd32(t.data); hasFixId = true; }
                    break;
                case 0x2d:
                    if (t.len >= 1) { altitudeAssumed = t.data[0]; hasAltitudeAssumed = true; }
                    break;
                default:
                    break;
            }
        });

        // eQMI_LOC_SESS_STATUS_SUCCESS == 0.  Reports with IN_PROGRESS (1)
        // can contain a coarse/default position with huge uncertainty; only
        // deliver real fixes to the framework.
        if (!hasStatus || status != 0) {
            if (hasSessionId && sessionId == kQmiLocSessionId && status == 0) {
                // unreachable, kept for clarity
            }
            return;
        }
        if (!hasLat || !hasLon) return;
        if (!(lat >= -90.0 && lat <= 90.0 && lon >= -180.0 && lon <= 180.0)) return;

        GnssLocation loc{};
        loc.gnssLocationFlags = GnssLocation::HAS_LAT_LONG;
        loc.latitudeDegrees = lat;
        loc.longitudeDegrees = lon;

        double hAcc = 0;
        if (hasHorCirc && horCirc > 0) {
            hAcc = horCirc;
        } else if (hasHorMajor && horMajor > 0) {
            hAcc = horMajor;
        } else if (hasHorMinor && horMinor > 0) {
            hAcc = horMinor;
        }
        if (hAcc > 0) {
            loc.gnssLocationFlags |= GnssLocation::HAS_HORIZONTAL_ACCURACY;
            loc.horizontalAccuracyMeters = hAcc;
        }

        if (hasAltMsl) {
            loc.gnssLocationFlags |= GnssLocation::HAS_ALTITUDE;
            loc.altitudeMeters = altMsl;
        } else if (hasAltEllipsoid) {
            loc.gnssLocationFlags |= GnssLocation::HAS_ALTITUDE;
            loc.altitudeMeters = altEllipsoid;
        }
        if (hasVertUnc && vertUnc > 0) {
            loc.gnssLocationFlags |= GnssLocation::HAS_VERTICAL_ACCURACY;
            loc.verticalAccuracyMeters = vertUnc;
        }

        if (hasSpeed) {
            loc.gnssLocationFlags |= GnssLocation::HAS_SPEED;
            loc.speedMetersPerSec = speed;
            if (hasSpeedUnc && speedUnc >= 0) {
                loc.gnssLocationFlags |= GnssLocation::HAS_SPEED_ACCURACY;
                loc.speedAccuracyMetersPerSecond = speedUnc;
            }
        }
        if (hasHeading) {
            loc.gnssLocationFlags |= GnssLocation::HAS_BEARING;
            loc.bearingDegrees = heading;
            if (hasHeadingUnc && headingUnc >= 0) {
                loc.gnssLocationFlags |= GnssLocation::HAS_BEARING_ACCURACY;
                loc.bearingAccuracyDegrees = headingUnc;
            }
        }

        loc.timestampMillis =
                (hasTimestamp && timestampUtc > 1000000000000ULL)
                        ? static_cast<int64_t>(timestampUtc)
                        : utcMillis();
        loc.elapsedRealtime.flags = ElapsedRealtime::HAS_TIMESTAMP_NS;
        loc.elapsedRealtime.timestampNs = elapsedRealtimeNs();

        ALOGI("fix lat=%.6f lon=%.6f acc=%.1f alt=%.1f flags=0x%x fixId=%u tech=0x%x",
              lat, lon, hAcc, loc.altitudeMeters, loc.gnssLocationFlags,
              hasFixId ? fixId : 0, hasTech ? tech : 0);
        (void)hasTimeUnc;
        (void)hasAltitudeAssumed;
        (void)altitudeAssumed;
        reportLocation(loc);
    }

    void handleSvInfo(const uint8_t* pkt, size_t len) {
        std::vector<IGnssCallback::GnssSvInfo> list;
        forEachTlv(pkt, len, [&](const TlvView& t) {
            if (t.id != 0x10 || t.len < 1) return;
            // TLV 0x10: u8 count followed by count packed 28-byte SV structs:
            //   u32 validMask, u32 system, u16 gnssSvId, u8 health,
            //   u32 svStatus, u8 svInfoMask, f32 elevation, f32 azimuth, f32 snr
            size_t count = t.data[0];
            size_t maxCount = (t.len - 1) / 28;
            if (count > maxCount) count = maxCount;
            for (size_t i = 0; i < count; i++) {
                const uint8_t* p = t.data + 1 + i * 28;
                uint32_t validMask = rd32(p + 0);
                uint32_t system = rd32(p + 4);
                uint16_t svid = rd16(p + 8);
                uint32_t svStatus = rd32(p + 11);
                uint8_t svInfoMask = p[15];
                float elevation = rdf(p + 16);
                float azimuth = rdf(p + 20);
                float snr = rdf(p + 24);

                if (!(validMask & 0x01) || !(validMask & 0x02)) continue;
                GnssConstellationType constellation = qmiSystemToConstellation(system);
                if (constellation == GnssConstellationType::UNKNOWN) continue;

                int32_t outSvid = svid;
                // QMI uses offset SV numbering for some constellations;
                // Android expects the bare 1..N satellite numbers reported by HALs.
                if (constellation == GnssConstellationType::BEIDOU && outSvid > 200) {
                    outSvid -= 200;
                } else if (constellation == GnssConstellationType::GALILEO && outSvid > 300) {
                    outSvid -= 300;
                } else if (constellation == GnssConstellationType::QZSS && outSvid > 192) {
                    outSvid -= 192;
                } else if (constellation == GnssConstellationType::IRNSS && outSvid > 400) {
                    outSvid -= 400;
                }

                IGnssCallback::GnssSvInfo sv{};
                sv.svid = outSvid;
                sv.constellation = constellation;
                sv.cN0Dbhz = (validMask & 0x80) ? snr : 0.0f;
                sv.basebandCN0DbHz = sv.cN0Dbhz;
                sv.elevationDegrees = (validMask & 0x20) ? elevation : 0.0f;
                sv.azimuthDegrees = (validMask & 0x40) ? azimuth : 0.0f;
                int32_t flags = 0;
                if (validMask & 0x10) {
                    if (svInfoMask & 0x01) flags |= static_cast<int32_t>(IGnssCallback::GnssSvFlags::HAS_EPHEMERIS_DATA);
                    if (svInfoMask & 0x02) flags |= static_cast<int32_t>(IGnssCallback::GnssSvFlags::HAS_ALMANAC_DATA);
                }
                if (svStatus == 3) flags |= static_cast<int32_t>(IGnssCallback::GnssSvFlags::USED_IN_FIX);
                if (config_->isBlocklisted(constellation, outSvid)) {
                    flags &= ~static_cast<int32_t>(IGnssCallback::GnssSvFlags::USED_IN_FIX);
                }
                sv.svFlag = flags;

                GnssSignalType st{};
                st.constellation = constellation;
                st.carrierFrequencyHz = carrierFrequencyFor(constellation);
                st.codeType = signalCodeType();
                sv.carrierFrequencyHz = static_cast<int64_t>(st.carrierFrequencyHz);
                sv.signalType = st;

                list.push_back(sv);
            }
        });
        if (!list.empty()) {
            ALOGD("SV status: %zu satellites", list.size());
            reportSvStatus(list);
        }
    }

    void handleNmea(const uint8_t* pkt, size_t len) {
        forEachTlv(pkt, len, [&](const TlvView& t) {
            if (t.id == 0x01) reportNmea(t.data, t.len);
        });
    }

    void handleEngineState(const uint8_t* pkt, size_t len) {
        forEachTlv(pkt, len, [&](const TlvView& t) {
            if (t.id != 0x01 || t.len < 4) return;
            uint32_t state = rd32(t.data);
            if (state == 1) {
                ALOGI("engine on");
                reportStatus(IGnssCallback::GnssStatusValue::ENGINE_ON);
            } else if (state == 2) {
                ALOGI("engine off");
                reportStatus(IGnssCallback::GnssStatusValue::ENGINE_OFF);
            }
        });
    }

    void handleFixSessionState(const uint8_t* pkt, size_t len) {
        forEachTlv(pkt, len, [&](const TlvView& t) {
            if (t.id != 0x01 || t.len < 4) return;
            uint32_t state = rd32(t.data);
            if (state == 1) {
                ALOGI("fix session started");
                reportStatus(IGnssCallback::GnssStatusValue::SESSION_BEGIN);
            } else if (state == 2) {
                ALOGI("fix session finished");
                reportStatus(IGnssCallback::GnssStatusValue::SESSION_END);
            }
        });
    }

    void handleQmiResponse(const uint8_t* pkt, size_t len) {
        QmiHeader h{};
        if (len >= sizeof(h)) std::memcpy(&h, pkt, sizeof(h));
        forEachTlv(pkt, len, [&](const TlvView& t) {
            if (t.id == 0x02 && t.len >= 4) {
                uint16_t result = rd16(t.data);
                uint16_t error = rd16(t.data + 2);
                if (result != 0) {
                    ALOGW("QMI response error msg=0x%x txn=%u result=%u error=%u",
                          le16toh(h.msg), le16toh(h.txn), result, error);
                }
            }
        });
    }

    void handleQmiPacket(const uint8_t* pkt, size_t len) {
        if (len < sizeof(QmiHeader)) return;
        QmiHeader h{};
        std::memcpy(&h, pkt, sizeof(h));
        uint16_t msg = le16toh(h.msg);
        switch (h.type) {
            case kQmiResponse:
                handleQmiResponse(pkt, len);
                break;
            case kQmiIndication:
                switch (msg) {
                    case kQmiLocPositionReportInd:
                        handlePositionReport(pkt, len);
                        break;
                    case kQmiLocGnssSvInfoInd:
                        handleSvInfo(pkt, len);
                        break;
                    case kQmiLocNmeaInd:
                        handleNmea(pkt, len);
                        break;
                    case kQmiLocEngineStateInd:
                        handleEngineState(pkt, len);
                        break;
                    case kQmiLocFixSessionStateInd:
                        handleFixSessionState(pkt, len);
                        break;
                    default:
                        break;
                }
                break;
            default:
                break;
        }
    }

    void drainQrtrLocked() {
        for (;;) {
            uint8_t buf[8192];
            sockaddr_qrtr sq{};
            socklen_t sl = sizeof(sq);
            ssize_t n = recvfrom(qrtrFd_, buf, sizeof(buf), MSG_DONTWAIT,
                                 reinterpret_cast<sockaddr*>(&sq), &sl);
            if (n < 0) break;
            if (sq.sq_port == QRTR_PORT_CTRL) continue;
            if (sq.sq_node != locNode_ || sq.sq_port != locPort_) continue;
            if (!active_.load()) continue;
            handleQmiPacket(buf, static_cast<size_t>(n));
        }
    }

    bool connectLocLocked() {
        if (!openQrtrLocked()) return false;
        if (!findLocServiceLocked(1000)) {
            ALOGW("QMI LOC service not found yet");
            closeQrtrLocked();
            return false;
        }
        return true;
    }

    void workerLoop() {
        bool sessionStarted = false;
        while (running_.load()) {
            bool active = active_.load();
            bool restart = restart_.exchange(false);

            if (restart && sessionStarted) {
                stopSessionLocked();
                sessionStarted = false;
                if (active) reportStatus(IGnssCallback::GnssStatusValue::SESSION_END);
            }

            if (active && !sessionStarted) {
                if (qrtrFd_ < 0 && !connectLocLocked()) {
                    usleep(200000);
                    continue;
                }
                if (qrtrFd_ < 0) {
                    usleep(200000);
                    continue;
                }
                (void)setEngineLockNoneLocked();
                // Let the modem finish the engine-lock transition before
                // queueing configuration requests; pipelined LOC requests can
                // be rejected while the engine is resetting.
                usleep(50000);
                (void)setOperationModeLocked();
                usleep(10000);
                injectUtcTimeLocked(realtimeMs(), 1000);
                usleep(10000);
                (void)setNmeaTypesLocked();
                if (registerEventsLocked() && startSessionLocked()) {
                    sessionStarted = true;
                    reportStatus(IGnssCallback::GnssStatusValue::SESSION_BEGIN);
                } else {
                    closeQrtrLocked();
                    usleep(200000);
                    continue;
                }
            } else if (!active && sessionStarted) {
                stopSessionLocked();
                sessionStarted = false;
                reportStatus(IGnssCallback::GnssStatusValue::SESSION_END);
                closeQrtrLocked();
            }

            if (qrtrFd_ >= 0) {
                bool inject = false;
                uint64_t injectUtc = 0;
                uint32_t injectUnc = 1000;
                {
                    std::lock_guard<std::mutex> lock(lock_);
                    if (pendingTimeInject_) {
                        pendingTimeInject_ = false;
                        inject = true;
                        injectUtc = pendingTimeUtcMs_;
                        injectUnc = pendingTimeUncMs_;
                    }
                }
                if (inject) injectUtcTimeLocked(injectUtc, injectUnc);
                pollfd pfd{qrtrFd_, POLLIN, 0};
                int pr = poll(&pfd, 1, 50);
                if (pr > 0) {
                    drainQrtrLocked();
                } else if (pr < 0) {
                    ALOGW("qrtr poll error: %s", strerror(errno));
                    closeQrtrLocked();
                    if (sessionStarted) {
                        sessionStarted = false;
                        if (active_.load())
                            reportStatus(IGnssCallback::GnssStatusValue::SESSION_END);
                    }
                }
            } else {
                usleep(50000);
            }
        }
        if (sessionStarted) stopSessionLocked();
        closeQrtrLocked();
    }

    std::shared_ptr<GnssConfigurationImpl> config_;
    std::shared_ptr<GnssMeasurementImpl> measurement_;
    std::shared_ptr<GnssPsdsImpl> psds_;
    std::shared_ptr<GnssBatchingImpl> batching_;
    std::shared_ptr<GnssGeofenceImpl> geofence_;
    std::shared_ptr<GnssNavigationMessageImpl> navMessage_;
    std::shared_ptr<MeasurementCorrectionsImpl> corrections_;
    std::shared_ptr<GnssPowerIndicationImpl> power_;
    std::shared_ptr<AGnssImpl> agnss_;
    std::shared_ptr<AGnssRilImpl> agnssRil_;
    std::shared_ptr<GnssDebugImpl> debug_;
    std::shared_ptr<GnssVisibilityControlImpl> visibility_;
    std::shared_ptr<GnssAntennaInfoImpl> antenna_;
    std::shared_ptr<GnssAssistanceImpl> assistance_;

    std::mutex lock_;
    std::shared_ptr<IGnssCallback> callback_;
    int minIntervalMs_ = 1000;
    int recurrence_ = 1;  // QMI periodic
    bool pendingTimeInject_ = false;
    uint64_t pendingTimeUtcMs_ = 0;
    uint32_t pendingTimeUncMs_ = 1000;

    std::atomic<bool> active_{false};
    std::atomic<bool> running_{true};
    std::atomic<bool> restart_{false};
    std::atomic<bool> svEnabled_{false};
    std::atomic<bool> nmeaEnabled_{false};

    // QMI state (only touched by workerLoop)
    int qrtrFd_ = -1;
    uint32_t locNode_ = 0;
    uint32_t locPort_ = 0;
    uint16_t txn_ = 0;
    std::thread worker_;
};

}  // namespace
}  // namespace aidl::android::hardware::gnss

int main() {
    ABinderProcess_setThreadPoolMaxThreadCount(4);
    ABinderProcess_startThreadPool();
    auto gnss = ndk::SharedRefBase::make<aidl::android::hardware::gnss::Gnss>();
    const std::string instance =
            std::string(aidl::android::hardware::gnss::IGnss::descriptor) + "/default";
    binder_status_t status =
            AServiceManager_addService(gnss->asBinder().get(), instance.c_str());
    if (status != STATUS_OK) {
        ALOGE("addService %s failed: %d", instance.c_str(), status);
        return EXIT_FAILURE;
    }
    ALOGI("registered %s", instance.c_str());
    ABinderProcess_joinThreadPool();
    return EXIT_FAILURE;
}
