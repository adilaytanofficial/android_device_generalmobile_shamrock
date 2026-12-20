/*
 * This file is auto-generated.  DO NOT MODIFY.
 * Using: /tmp/opencode/build-tools-linux/android-15/aidl --lang=ndk --stability=vintf --structured --version=7 -I /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7 -o /tmp/opencode/gen_gnss -h /tmp/opencode/gen_gnss /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/BlocklistedSource.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssCallback.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnss.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/measurement_corrections/SingleSatCorrection.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/measurement_corrections/IMeasurementCorrectionsCallback.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/measurement_corrections/ReflectingPlane.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/measurement_corrections/MeasurementCorrections.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/measurement_corrections/IMeasurementCorrectionsInterface.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/SatellitePvt.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/GnssData.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IAGnssCallback.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IAGnssRilCallback.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/visibility_control/IGnssVisibilityControlCallback.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/visibility_control/IGnssVisibilityControl.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/SatelliteClockInfo.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/GnssPowerStats.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IAGnssRil.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssConfiguration.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/GnssConstellationType.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssPowerIndicationCallback.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/ElapsedRealtime.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssBatching.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssPsds.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssMeasurementInterface.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssGeofence.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IAGnss.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/GnssClock.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssPowerIndication.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/SatelliteVelocityEcef.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/GalileoSatelliteEphemeris.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/GnssAlmanac.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/RealTimeIntegrityModel.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/BeidouSatelliteEphemeris.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/IonexAssistance.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/UtcModel.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/AuxiliaryInformation.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/LeapSecondsModel.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/TimeModel.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/IonosphericCorrection.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/GnssAssistance.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/KeplerianOrbitModel.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/IGnssAssistanceCallback.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/GlonassAlmanac.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/IGnssAssistanceInterface.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/GnssCorrectionComponent.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/GlonassSatelliteEphemeris.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/QzssSatelliteEphemeris.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/GpsSatelliteEphemeris.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/KlobucharIonosphericModel.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/GalileoIonosphericModel.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/SatelliteEphemerisTime.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/GnssLocation.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/GnssSignalType.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/GnssMeasurement.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssPsdsCallback.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/CorrelationVector.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssBatchingCallback.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssAntennaInfo.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssMeasurementCallback.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/SatellitePositionEcef.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssDebug.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssNavigationMessageInterface.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssNavigationMessageCallback.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssAntennaInfoCallback.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssGeofenceCallback.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/PsdsType.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/GnssMultipathIndicator.aidl
 */
#pragma once

#include <array>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include <android/binder_enums.h>
#include <android/binder_interface_utils.h>
#include <android/binder_parcelable_utils.h>
#include <android/binder_to_string.h>
#include <aidl/android/hardware/gnss/SatelliteClockInfo.h>
#include <aidl/android/hardware/gnss/SatellitePositionEcef.h>
#include <aidl/android/hardware/gnss/SatellitePvt.h>
#include <aidl/android/hardware/gnss/SatelliteVelocityEcef.h>
#ifdef BINDER_STABILITY_SUPPORT
#include <android/binder_stability.h>
#endif  // BINDER_STABILITY_SUPPORT

namespace aidl::android::hardware::gnss {
class SatelliteClockInfo;
class SatellitePositionEcef;
class SatelliteVelocityEcef;
}  // namespace aidl::android::hardware::gnss
namespace aidl {
namespace android {
namespace hardware {
namespace gnss {
class SatellitePvt {
public:
  typedef std::false_type fixed_size;
  static const char* descriptor;

  enum class SatelliteEphemerisSource : int32_t {
    DEMODULATED = 0,
    SERVER_NORMAL = 1,
    SERVER_LONG_TERM = 2,
    OTHER = 3,
  };

  int32_t flags = 0;
  ::aidl::android::hardware::gnss::SatellitePositionEcef satPosEcef;
  ::aidl::android::hardware::gnss::SatelliteVelocityEcef satVelEcef;
  ::aidl::android::hardware::gnss::SatelliteClockInfo satClockInfo;
  double ionoDelayMeters = 0.000000;
  double tropoDelayMeters = 0.000000;
  int64_t timeOfClockSeconds = 0L;
  int32_t issueOfDataClock = 0;
  int64_t timeOfEphemerisSeconds = 0L;
  int32_t issueOfDataEphemeris = 0;
  ::aidl::android::hardware::gnss::SatellitePvt::SatelliteEphemerisSource ephemerisSource = ::aidl::android::hardware::gnss::SatellitePvt::SatelliteEphemerisSource::OTHER;

  binder_status_t readFromParcel(const AParcel* parcel);
  binder_status_t writeToParcel(AParcel* parcel) const;

  inline bool operator==(const SatellitePvt& _rhs) const {
    return std::tie(flags, satPosEcef, satVelEcef, satClockInfo, ionoDelayMeters, tropoDelayMeters, timeOfClockSeconds, issueOfDataClock, timeOfEphemerisSeconds, issueOfDataEphemeris, ephemerisSource) == std::tie(_rhs.flags, _rhs.satPosEcef, _rhs.satVelEcef, _rhs.satClockInfo, _rhs.ionoDelayMeters, _rhs.tropoDelayMeters, _rhs.timeOfClockSeconds, _rhs.issueOfDataClock, _rhs.timeOfEphemerisSeconds, _rhs.issueOfDataEphemeris, _rhs.ephemerisSource);
  }
  inline bool operator<(const SatellitePvt& _rhs) const {
    return std::tie(flags, satPosEcef, satVelEcef, satClockInfo, ionoDelayMeters, tropoDelayMeters, timeOfClockSeconds, issueOfDataClock, timeOfEphemerisSeconds, issueOfDataEphemeris, ephemerisSource) < std::tie(_rhs.flags, _rhs.satPosEcef, _rhs.satVelEcef, _rhs.satClockInfo, _rhs.ionoDelayMeters, _rhs.tropoDelayMeters, _rhs.timeOfClockSeconds, _rhs.issueOfDataClock, _rhs.timeOfEphemerisSeconds, _rhs.issueOfDataEphemeris, _rhs.ephemerisSource);
  }
  inline bool operator!=(const SatellitePvt& _rhs) const {
    return !(*this == _rhs);
  }
  inline bool operator>(const SatellitePvt& _rhs) const {
    return _rhs < *this;
  }
  inline bool operator>=(const SatellitePvt& _rhs) const {
    return !(*this < _rhs);
  }
  inline bool operator<=(const SatellitePvt& _rhs) const {
    return !(_rhs < *this);
  }

  static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
  enum : int32_t { HAS_POSITION_VELOCITY_CLOCK_INFO = 1 };
  enum : int32_t { HAS_IONO = 2 };
  enum : int32_t { HAS_TROPO = 4 };
  inline std::string toString() const {
    std::ostringstream _aidl_os;
    _aidl_os << "SatellitePvt{";
    _aidl_os << "flags: " << ::android::internal::ToString(flags);
    _aidl_os << ", satPosEcef: " << ::android::internal::ToString(satPosEcef);
    _aidl_os << ", satVelEcef: " << ::android::internal::ToString(satVelEcef);
    _aidl_os << ", satClockInfo: " << ::android::internal::ToString(satClockInfo);
    _aidl_os << ", ionoDelayMeters: " << ::android::internal::ToString(ionoDelayMeters);
    _aidl_os << ", tropoDelayMeters: " << ::android::internal::ToString(tropoDelayMeters);
    _aidl_os << ", timeOfClockSeconds: " << ::android::internal::ToString(timeOfClockSeconds);
    _aidl_os << ", issueOfDataClock: " << ::android::internal::ToString(issueOfDataClock);
    _aidl_os << ", timeOfEphemerisSeconds: " << ::android::internal::ToString(timeOfEphemerisSeconds);
    _aidl_os << ", issueOfDataEphemeris: " << ::android::internal::ToString(issueOfDataEphemeris);
    _aidl_os << ", ephemerisSource: " << ::android::internal::ToString(ephemerisSource);
    _aidl_os << "}";
    return _aidl_os.str();
  }
};
}  // namespace gnss
}  // namespace hardware
}  // namespace android
}  // namespace aidl
namespace aidl {
namespace android {
namespace hardware {
namespace gnss {
[[nodiscard]] static inline std::string toString(SatellitePvt::SatelliteEphemerisSource val) {
  switch(val) {
  case SatellitePvt::SatelliteEphemerisSource::DEMODULATED:
    return "DEMODULATED";
  case SatellitePvt::SatelliteEphemerisSource::SERVER_NORMAL:
    return "SERVER_NORMAL";
  case SatellitePvt::SatelliteEphemerisSource::SERVER_LONG_TERM:
    return "SERVER_LONG_TERM";
  case SatellitePvt::SatelliteEphemerisSource::OTHER:
    return "OTHER";
  default:
    return std::to_string(static_cast<int32_t>(val));
  }
}
}  // namespace gnss
}  // namespace hardware
}  // namespace android
}  // namespace aidl
namespace ndk {
namespace internal {
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wc++17-extensions"
template <>
constexpr inline std::array<aidl::android::hardware::gnss::SatellitePvt::SatelliteEphemerisSource, 4> enum_values<aidl::android::hardware::gnss::SatellitePvt::SatelliteEphemerisSource> = {
  aidl::android::hardware::gnss::SatellitePvt::SatelliteEphemerisSource::DEMODULATED,
  aidl::android::hardware::gnss::SatellitePvt::SatelliteEphemerisSource::SERVER_NORMAL,
  aidl::android::hardware::gnss::SatellitePvt::SatelliteEphemerisSource::SERVER_LONG_TERM,
  aidl::android::hardware::gnss::SatellitePvt::SatelliteEphemerisSource::OTHER,
};
#pragma clang diagnostic pop
}  // namespace internal
}  // namespace ndk
