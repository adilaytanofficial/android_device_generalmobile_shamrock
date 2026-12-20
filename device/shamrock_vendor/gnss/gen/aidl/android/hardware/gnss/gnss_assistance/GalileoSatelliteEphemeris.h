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
#include <aidl/android/hardware/gnss/gnss_assistance/GalileoSatelliteEphemeris.h>
#include <aidl/android/hardware/gnss/gnss_assistance/KeplerianOrbitModel.h>
#include <aidl/android/hardware/gnss/gnss_assistance/SatelliteEphemerisTime.h>
#ifdef BINDER_STABILITY_SUPPORT
#include <android/binder_stability.h>
#endif  // BINDER_STABILITY_SUPPORT

namespace aidl::android::hardware::gnss::gnss_assistance {
class KeplerianOrbitModel;
class SatelliteEphemerisTime;
}  // namespace aidl::android::hardware::gnss::gnss_assistance
namespace aidl {
namespace android {
namespace hardware {
namespace gnss {
namespace gnss_assistance {
class GalileoSatelliteEphemeris {
public:
  typedef std::false_type fixed_size;
  static const char* descriptor;

  class GalileoSatelliteClockModel {
  public:
    typedef std::false_type fixed_size;
    static const char* descriptor;

    enum class SatelliteClockType : int32_t {
      UNDEFINED = 0,
      GALILEO_FNAV_CLOCK = 1,
      GALILEO_INAV_CLOCK = 2,
    };

    int64_t timeOfClockSeconds = 0L;
    double af0 = 0.000000;
    double af1 = 0.000000;
    double af2 = 0.000000;
    double bgdSeconds = 0.000000;
    double sisaMeters = 0.000000;
    ::aidl::android::hardware::gnss::gnss_assistance::GalileoSatelliteEphemeris::GalileoSatelliteClockModel::SatelliteClockType satelliteClockType = ::aidl::android::hardware::gnss::gnss_assistance::GalileoSatelliteEphemeris::GalileoSatelliteClockModel::SatelliteClockType(0);

    binder_status_t readFromParcel(const AParcel* parcel);
    binder_status_t writeToParcel(AParcel* parcel) const;

    inline bool operator==(const GalileoSatelliteClockModel& _rhs) const {
      return std::tie(timeOfClockSeconds, af0, af1, af2, bgdSeconds, sisaMeters, satelliteClockType) == std::tie(_rhs.timeOfClockSeconds, _rhs.af0, _rhs.af1, _rhs.af2, _rhs.bgdSeconds, _rhs.sisaMeters, _rhs.satelliteClockType);
    }
    inline bool operator<(const GalileoSatelliteClockModel& _rhs) const {
      return std::tie(timeOfClockSeconds, af0, af1, af2, bgdSeconds, sisaMeters, satelliteClockType) < std::tie(_rhs.timeOfClockSeconds, _rhs.af0, _rhs.af1, _rhs.af2, _rhs.bgdSeconds, _rhs.sisaMeters, _rhs.satelliteClockType);
    }
    inline bool operator!=(const GalileoSatelliteClockModel& _rhs) const {
      return !(*this == _rhs);
    }
    inline bool operator>(const GalileoSatelliteClockModel& _rhs) const {
      return _rhs < *this;
    }
    inline bool operator>=(const GalileoSatelliteClockModel& _rhs) const {
      return !(*this < _rhs);
    }
    inline bool operator<=(const GalileoSatelliteClockModel& _rhs) const {
      return !(_rhs < *this);
    }

    static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
    inline std::string toString() const {
      std::ostringstream _aidl_os;
      _aidl_os << "GalileoSatelliteClockModel{";
      _aidl_os << "timeOfClockSeconds: " << ::android::internal::ToString(timeOfClockSeconds);
      _aidl_os << ", af0: " << ::android::internal::ToString(af0);
      _aidl_os << ", af1: " << ::android::internal::ToString(af1);
      _aidl_os << ", af2: " << ::android::internal::ToString(af2);
      _aidl_os << ", bgdSeconds: " << ::android::internal::ToString(bgdSeconds);
      _aidl_os << ", sisaMeters: " << ::android::internal::ToString(sisaMeters);
      _aidl_os << ", satelliteClockType: " << ::android::internal::ToString(satelliteClockType);
      _aidl_os << "}";
      return _aidl_os.str();
    }
  };
  class GalileoSvHealth {
  public:
    typedef std::false_type fixed_size;
    static const char* descriptor;

    enum class GalileoHealthDataVaidityType : int32_t {
      DATA_VALID = 0,
      WORKING_WITHOUT_GUARANTEE = 1,
    };

    enum class GalileoHealthStatusType : int32_t {
      OK = 0,
      OUT_OF_SERVICE = 1,
      EXTENDED_OPERATION_MODE = 2,
      IN_TEST = 3,
    };

    ::aidl::android::hardware::gnss::gnss_assistance::GalileoSatelliteEphemeris::GalileoSvHealth::GalileoHealthDataVaidityType dataValidityStatusE1b = ::aidl::android::hardware::gnss::gnss_assistance::GalileoSatelliteEphemeris::GalileoSvHealth::GalileoHealthDataVaidityType(0);
    ::aidl::android::hardware::gnss::gnss_assistance::GalileoSatelliteEphemeris::GalileoSvHealth::GalileoHealthStatusType signalHealthStatusE1b = ::aidl::android::hardware::gnss::gnss_assistance::GalileoSatelliteEphemeris::GalileoSvHealth::GalileoHealthStatusType(0);
    ::aidl::android::hardware::gnss::gnss_assistance::GalileoSatelliteEphemeris::GalileoSvHealth::GalileoHealthDataVaidityType dataValidityStatusE5a = ::aidl::android::hardware::gnss::gnss_assistance::GalileoSatelliteEphemeris::GalileoSvHealth::GalileoHealthDataVaidityType(0);
    ::aidl::android::hardware::gnss::gnss_assistance::GalileoSatelliteEphemeris::GalileoSvHealth::GalileoHealthStatusType signalHealthStatusE5a = ::aidl::android::hardware::gnss::gnss_assistance::GalileoSatelliteEphemeris::GalileoSvHealth::GalileoHealthStatusType(0);
    ::aidl::android::hardware::gnss::gnss_assistance::GalileoSatelliteEphemeris::GalileoSvHealth::GalileoHealthDataVaidityType dataValidityStatusE5b = ::aidl::android::hardware::gnss::gnss_assistance::GalileoSatelliteEphemeris::GalileoSvHealth::GalileoHealthDataVaidityType(0);
    ::aidl::android::hardware::gnss::gnss_assistance::GalileoSatelliteEphemeris::GalileoSvHealth::GalileoHealthStatusType signalHealthStatusE5b = ::aidl::android::hardware::gnss::gnss_assistance::GalileoSatelliteEphemeris::GalileoSvHealth::GalileoHealthStatusType(0);

    binder_status_t readFromParcel(const AParcel* parcel);
    binder_status_t writeToParcel(AParcel* parcel) const;

    inline bool operator==(const GalileoSvHealth& _rhs) const {
      return std::tie(dataValidityStatusE1b, signalHealthStatusE1b, dataValidityStatusE5a, signalHealthStatusE5a, dataValidityStatusE5b, signalHealthStatusE5b) == std::tie(_rhs.dataValidityStatusE1b, _rhs.signalHealthStatusE1b, _rhs.dataValidityStatusE5a, _rhs.signalHealthStatusE5a, _rhs.dataValidityStatusE5b, _rhs.signalHealthStatusE5b);
    }
    inline bool operator<(const GalileoSvHealth& _rhs) const {
      return std::tie(dataValidityStatusE1b, signalHealthStatusE1b, dataValidityStatusE5a, signalHealthStatusE5a, dataValidityStatusE5b, signalHealthStatusE5b) < std::tie(_rhs.dataValidityStatusE1b, _rhs.signalHealthStatusE1b, _rhs.dataValidityStatusE5a, _rhs.signalHealthStatusE5a, _rhs.dataValidityStatusE5b, _rhs.signalHealthStatusE5b);
    }
    inline bool operator!=(const GalileoSvHealth& _rhs) const {
      return !(*this == _rhs);
    }
    inline bool operator>(const GalileoSvHealth& _rhs) const {
      return _rhs < *this;
    }
    inline bool operator>=(const GalileoSvHealth& _rhs) const {
      return !(*this < _rhs);
    }
    inline bool operator<=(const GalileoSvHealth& _rhs) const {
      return !(_rhs < *this);
    }

    static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
    inline std::string toString() const {
      std::ostringstream _aidl_os;
      _aidl_os << "GalileoSvHealth{";
      _aidl_os << "dataValidityStatusE1b: " << ::android::internal::ToString(dataValidityStatusE1b);
      _aidl_os << ", signalHealthStatusE1b: " << ::android::internal::ToString(signalHealthStatusE1b);
      _aidl_os << ", dataValidityStatusE5a: " << ::android::internal::ToString(dataValidityStatusE5a);
      _aidl_os << ", signalHealthStatusE5a: " << ::android::internal::ToString(signalHealthStatusE5a);
      _aidl_os << ", dataValidityStatusE5b: " << ::android::internal::ToString(dataValidityStatusE5b);
      _aidl_os << ", signalHealthStatusE5b: " << ::android::internal::ToString(signalHealthStatusE5b);
      _aidl_os << "}";
      return _aidl_os.str();
    }
  };
  int32_t svid = 0;
  std::vector<::aidl::android::hardware::gnss::gnss_assistance::GalileoSatelliteEphemeris::GalileoSatelliteClockModel> satelliteClockModel;
  ::aidl::android::hardware::gnss::gnss_assistance::KeplerianOrbitModel satelliteOrbitModel;
  ::aidl::android::hardware::gnss::gnss_assistance::GalileoSatelliteEphemeris::GalileoSvHealth svHealth;
  ::aidl::android::hardware::gnss::gnss_assistance::SatelliteEphemerisTime satelliteEphemerisTime;

  binder_status_t readFromParcel(const AParcel* parcel);
  binder_status_t writeToParcel(AParcel* parcel) const;

  inline bool operator==(const GalileoSatelliteEphemeris& _rhs) const {
    return std::tie(svid, satelliteClockModel, satelliteOrbitModel, svHealth, satelliteEphemerisTime) == std::tie(_rhs.svid, _rhs.satelliteClockModel, _rhs.satelliteOrbitModel, _rhs.svHealth, _rhs.satelliteEphemerisTime);
  }
  inline bool operator<(const GalileoSatelliteEphemeris& _rhs) const {
    return std::tie(svid, satelliteClockModel, satelliteOrbitModel, svHealth, satelliteEphemerisTime) < std::tie(_rhs.svid, _rhs.satelliteClockModel, _rhs.satelliteOrbitModel, _rhs.svHealth, _rhs.satelliteEphemerisTime);
  }
  inline bool operator!=(const GalileoSatelliteEphemeris& _rhs) const {
    return !(*this == _rhs);
  }
  inline bool operator>(const GalileoSatelliteEphemeris& _rhs) const {
    return _rhs < *this;
  }
  inline bool operator>=(const GalileoSatelliteEphemeris& _rhs) const {
    return !(*this < _rhs);
  }
  inline bool operator<=(const GalileoSatelliteEphemeris& _rhs) const {
    return !(_rhs < *this);
  }

  static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
  inline std::string toString() const {
    std::ostringstream _aidl_os;
    _aidl_os << "GalileoSatelliteEphemeris{";
    _aidl_os << "svid: " << ::android::internal::ToString(svid);
    _aidl_os << ", satelliteClockModel: " << ::android::internal::ToString(satelliteClockModel);
    _aidl_os << ", satelliteOrbitModel: " << ::android::internal::ToString(satelliteOrbitModel);
    _aidl_os << ", svHealth: " << ::android::internal::ToString(svHealth);
    _aidl_os << ", satelliteEphemerisTime: " << ::android::internal::ToString(satelliteEphemerisTime);
    _aidl_os << "}";
    return _aidl_os.str();
  }
};
}  // namespace gnss_assistance
}  // namespace gnss
}  // namespace hardware
}  // namespace android
}  // namespace aidl
namespace aidl {
namespace android {
namespace hardware {
namespace gnss {
namespace gnss_assistance {
[[nodiscard]] static inline std::string toString(GalileoSatelliteEphemeris::GalileoSatelliteClockModel::SatelliteClockType val) {
  switch(val) {
  case GalileoSatelliteEphemeris::GalileoSatelliteClockModel::SatelliteClockType::UNDEFINED:
    return "UNDEFINED";
  case GalileoSatelliteEphemeris::GalileoSatelliteClockModel::SatelliteClockType::GALILEO_FNAV_CLOCK:
    return "GALILEO_FNAV_CLOCK";
  case GalileoSatelliteEphemeris::GalileoSatelliteClockModel::SatelliteClockType::GALILEO_INAV_CLOCK:
    return "GALILEO_INAV_CLOCK";
  default:
    return std::to_string(static_cast<int32_t>(val));
  }
}
}  // namespace gnss_assistance
}  // namespace gnss
}  // namespace hardware
}  // namespace android
}  // namespace aidl
namespace ndk {
namespace internal {
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wc++17-extensions"
template <>
constexpr inline std::array<aidl::android::hardware::gnss::gnss_assistance::GalileoSatelliteEphemeris::GalileoSatelliteClockModel::SatelliteClockType, 3> enum_values<aidl::android::hardware::gnss::gnss_assistance::GalileoSatelliteEphemeris::GalileoSatelliteClockModel::SatelliteClockType> = {
  aidl::android::hardware::gnss::gnss_assistance::GalileoSatelliteEphemeris::GalileoSatelliteClockModel::SatelliteClockType::UNDEFINED,
  aidl::android::hardware::gnss::gnss_assistance::GalileoSatelliteEphemeris::GalileoSatelliteClockModel::SatelliteClockType::GALILEO_FNAV_CLOCK,
  aidl::android::hardware::gnss::gnss_assistance::GalileoSatelliteEphemeris::GalileoSatelliteClockModel::SatelliteClockType::GALILEO_INAV_CLOCK,
};
#pragma clang diagnostic pop
}  // namespace internal
}  // namespace ndk
namespace aidl {
namespace android {
namespace hardware {
namespace gnss {
namespace gnss_assistance {
[[nodiscard]] static inline std::string toString(GalileoSatelliteEphemeris::GalileoSvHealth::GalileoHealthDataVaidityType val) {
  switch(val) {
  case GalileoSatelliteEphemeris::GalileoSvHealth::GalileoHealthDataVaidityType::DATA_VALID:
    return "DATA_VALID";
  case GalileoSatelliteEphemeris::GalileoSvHealth::GalileoHealthDataVaidityType::WORKING_WITHOUT_GUARANTEE:
    return "WORKING_WITHOUT_GUARANTEE";
  default:
    return std::to_string(static_cast<int32_t>(val));
  }
}
}  // namespace gnss_assistance
}  // namespace gnss
}  // namespace hardware
}  // namespace android
}  // namespace aidl
namespace ndk {
namespace internal {
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wc++17-extensions"
template <>
constexpr inline std::array<aidl::android::hardware::gnss::gnss_assistance::GalileoSatelliteEphemeris::GalileoSvHealth::GalileoHealthDataVaidityType, 2> enum_values<aidl::android::hardware::gnss::gnss_assistance::GalileoSatelliteEphemeris::GalileoSvHealth::GalileoHealthDataVaidityType> = {
  aidl::android::hardware::gnss::gnss_assistance::GalileoSatelliteEphemeris::GalileoSvHealth::GalileoHealthDataVaidityType::DATA_VALID,
  aidl::android::hardware::gnss::gnss_assistance::GalileoSatelliteEphemeris::GalileoSvHealth::GalileoHealthDataVaidityType::WORKING_WITHOUT_GUARANTEE,
};
#pragma clang diagnostic pop
}  // namespace internal
}  // namespace ndk
namespace aidl {
namespace android {
namespace hardware {
namespace gnss {
namespace gnss_assistance {
[[nodiscard]] static inline std::string toString(GalileoSatelliteEphemeris::GalileoSvHealth::GalileoHealthStatusType val) {
  switch(val) {
  case GalileoSatelliteEphemeris::GalileoSvHealth::GalileoHealthStatusType::OK:
    return "OK";
  case GalileoSatelliteEphemeris::GalileoSvHealth::GalileoHealthStatusType::OUT_OF_SERVICE:
    return "OUT_OF_SERVICE";
  case GalileoSatelliteEphemeris::GalileoSvHealth::GalileoHealthStatusType::EXTENDED_OPERATION_MODE:
    return "EXTENDED_OPERATION_MODE";
  case GalileoSatelliteEphemeris::GalileoSvHealth::GalileoHealthStatusType::IN_TEST:
    return "IN_TEST";
  default:
    return std::to_string(static_cast<int32_t>(val));
  }
}
}  // namespace gnss_assistance
}  // namespace gnss
}  // namespace hardware
}  // namespace android
}  // namespace aidl
namespace ndk {
namespace internal {
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wc++17-extensions"
template <>
constexpr inline std::array<aidl::android::hardware::gnss::gnss_assistance::GalileoSatelliteEphemeris::GalileoSvHealth::GalileoHealthStatusType, 4> enum_values<aidl::android::hardware::gnss::gnss_assistance::GalileoSatelliteEphemeris::GalileoSvHealth::GalileoHealthStatusType> = {
  aidl::android::hardware::gnss::gnss_assistance::GalileoSatelliteEphemeris::GalileoSvHealth::GalileoHealthStatusType::OK,
  aidl::android::hardware::gnss::gnss_assistance::GalileoSatelliteEphemeris::GalileoSvHealth::GalileoHealthStatusType::OUT_OF_SERVICE,
  aidl::android::hardware::gnss::gnss_assistance::GalileoSatelliteEphemeris::GalileoSvHealth::GalileoHealthStatusType::EXTENDED_OPERATION_MODE,
  aidl::android::hardware::gnss::gnss_assistance::GalileoSatelliteEphemeris::GalileoSvHealth::GalileoHealthStatusType::IN_TEST,
};
#pragma clang diagnostic pop
}  // namespace internal
}  // namespace ndk
