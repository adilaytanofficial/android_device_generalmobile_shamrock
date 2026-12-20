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
#include <aidl/android/hardware/gnss/gnss_assistance/IonexAssistance.h>
#ifdef BINDER_STABILITY_SUPPORT
#include <android/binder_stability.h>
#endif  // BINDER_STABILITY_SUPPORT

namespace aidl {
namespace android {
namespace hardware {
namespace gnss {
namespace gnss_assistance {
class IonexAssistance {
public:
  typedef std::false_type fixed_size;
  static const char* descriptor;

  class Axis {
  public:
    typedef std::false_type fixed_size;
    static const char* descriptor;

    double startDeg = 0.000000;
    double deltaDeg = 0.000000;
    int32_t numPoints = 0;

    binder_status_t readFromParcel(const AParcel* parcel);
    binder_status_t writeToParcel(AParcel* parcel) const;

    inline bool operator==(const Axis& _rhs) const {
      return std::tie(startDeg, deltaDeg, numPoints) == std::tie(_rhs.startDeg, _rhs.deltaDeg, _rhs.numPoints);
    }
    inline bool operator<(const Axis& _rhs) const {
      return std::tie(startDeg, deltaDeg, numPoints) < std::tie(_rhs.startDeg, _rhs.deltaDeg, _rhs.numPoints);
    }
    inline bool operator!=(const Axis& _rhs) const {
      return !(*this == _rhs);
    }
    inline bool operator>(const Axis& _rhs) const {
      return _rhs < *this;
    }
    inline bool operator>=(const Axis& _rhs) const {
      return !(*this < _rhs);
    }
    inline bool operator<=(const Axis& _rhs) const {
      return !(_rhs < *this);
    }

    static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
    inline std::string toString() const {
      std::ostringstream _aidl_os;
      _aidl_os << "Axis{";
      _aidl_os << "startDeg: " << ::android::internal::ToString(startDeg);
      _aidl_os << ", deltaDeg: " << ::android::internal::ToString(deltaDeg);
      _aidl_os << ", numPoints: " << ::android::internal::ToString(numPoints);
      _aidl_os << "}";
      return _aidl_os.str();
    }
  };
  class Axes {
  public:
    typedef std::false_type fixed_size;
    static const char* descriptor;

    ::aidl::android::hardware::gnss::gnss_assistance::IonexAssistance::Axis latitudeAxis;
    ::aidl::android::hardware::gnss::gnss_assistance::IonexAssistance::Axis longitudeAxis;

    binder_status_t readFromParcel(const AParcel* parcel);
    binder_status_t writeToParcel(AParcel* parcel) const;

    inline bool operator==(const Axes& _rhs) const {
      return std::tie(latitudeAxis, longitudeAxis) == std::tie(_rhs.latitudeAxis, _rhs.longitudeAxis);
    }
    inline bool operator<(const Axes& _rhs) const {
      return std::tie(latitudeAxis, longitudeAxis) < std::tie(_rhs.latitudeAxis, _rhs.longitudeAxis);
    }
    inline bool operator!=(const Axes& _rhs) const {
      return !(*this == _rhs);
    }
    inline bool operator>(const Axes& _rhs) const {
      return _rhs < *this;
    }
    inline bool operator>=(const Axes& _rhs) const {
      return !(*this < _rhs);
    }
    inline bool operator<=(const Axes& _rhs) const {
      return !(_rhs < *this);
    }

    static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
    inline std::string toString() const {
      std::ostringstream _aidl_os;
      _aidl_os << "Axes{";
      _aidl_os << "latitudeAxis: " << ::android::internal::ToString(latitudeAxis);
      _aidl_os << ", longitudeAxis: " << ::android::internal::ToString(longitudeAxis);
      _aidl_os << "}";
      return _aidl_os.str();
    }
  };
  class Header {
  public:
    typedef std::false_type fixed_size;
    static const char* descriptor;

    enum class MappingFunction : int32_t {
      NONE = 0,
      COSZ = 1,
      QFAC = 2,
    };

    ::aidl::android::hardware::gnss::gnss_assistance::IonexAssistance::Header::MappingFunction mappingFunction = ::aidl::android::hardware::gnss::gnss_assistance::IonexAssistance::Header::MappingFunction(0);
    float baseRadiusKm = 0.000000f;
    float heightKm = 0.000000f;
    ::aidl::android::hardware::gnss::gnss_assistance::IonexAssistance::Axes axesInfo;

    binder_status_t readFromParcel(const AParcel* parcel);
    binder_status_t writeToParcel(AParcel* parcel) const;

    inline bool operator==(const Header& _rhs) const {
      return std::tie(mappingFunction, baseRadiusKm, heightKm, axesInfo) == std::tie(_rhs.mappingFunction, _rhs.baseRadiusKm, _rhs.heightKm, _rhs.axesInfo);
    }
    inline bool operator<(const Header& _rhs) const {
      return std::tie(mappingFunction, baseRadiusKm, heightKm, axesInfo) < std::tie(_rhs.mappingFunction, _rhs.baseRadiusKm, _rhs.heightKm, _rhs.axesInfo);
    }
    inline bool operator!=(const Header& _rhs) const {
      return !(*this == _rhs);
    }
    inline bool operator>(const Header& _rhs) const {
      return _rhs < *this;
    }
    inline bool operator>=(const Header& _rhs) const {
      return !(*this < _rhs);
    }
    inline bool operator<=(const Header& _rhs) const {
      return !(_rhs < *this);
    }

    static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
    inline std::string toString() const {
      std::ostringstream _aidl_os;
      _aidl_os << "Header{";
      _aidl_os << "mappingFunction: " << ::android::internal::ToString(mappingFunction);
      _aidl_os << ", baseRadiusKm: " << ::android::internal::ToString(baseRadiusKm);
      _aidl_os << ", heightKm: " << ::android::internal::ToString(heightKm);
      _aidl_os << ", axesInfo: " << ::android::internal::ToString(axesInfo);
      _aidl_os << "}";
      return _aidl_os.str();
    }
  };
  class TecMapSnapshot {
  public:
    typedef std::false_type fixed_size;
    static const char* descriptor;

    int64_t epochTimeSeconds = 0L;
    std::vector<char16_t> tecMap;
    std::vector<char16_t> rmsMap;

    binder_status_t readFromParcel(const AParcel* parcel);
    binder_status_t writeToParcel(AParcel* parcel) const;

    inline bool operator==(const TecMapSnapshot& _rhs) const {
      return std::tie(epochTimeSeconds, tecMap, rmsMap) == std::tie(_rhs.epochTimeSeconds, _rhs.tecMap, _rhs.rmsMap);
    }
    inline bool operator<(const TecMapSnapshot& _rhs) const {
      return std::tie(epochTimeSeconds, tecMap, rmsMap) < std::tie(_rhs.epochTimeSeconds, _rhs.tecMap, _rhs.rmsMap);
    }
    inline bool operator!=(const TecMapSnapshot& _rhs) const {
      return !(*this == _rhs);
    }
    inline bool operator>(const TecMapSnapshot& _rhs) const {
      return _rhs < *this;
    }
    inline bool operator>=(const TecMapSnapshot& _rhs) const {
      return !(*this < _rhs);
    }
    inline bool operator<=(const TecMapSnapshot& _rhs) const {
      return !(_rhs < *this);
    }

    static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
    inline std::string toString() const {
      std::ostringstream _aidl_os;
      _aidl_os << "TecMapSnapshot{";
      _aidl_os << "epochTimeSeconds: " << ::android::internal::ToString(epochTimeSeconds);
      _aidl_os << ", tecMap: " << ::android::internal::ToString(tecMap);
      _aidl_os << ", rmsMap: " << ::android::internal::ToString(rmsMap);
      _aidl_os << "}";
      return _aidl_os.str();
    }
  };
  ::aidl::android::hardware::gnss::gnss_assistance::IonexAssistance::Header header;
  ::aidl::android::hardware::gnss::gnss_assistance::IonexAssistance::TecMapSnapshot tecMapSnapshot;

  binder_status_t readFromParcel(const AParcel* parcel);
  binder_status_t writeToParcel(AParcel* parcel) const;

  inline bool operator==(const IonexAssistance& _rhs) const {
    return std::tie(header, tecMapSnapshot) == std::tie(_rhs.header, _rhs.tecMapSnapshot);
  }
  inline bool operator<(const IonexAssistance& _rhs) const {
    return std::tie(header, tecMapSnapshot) < std::tie(_rhs.header, _rhs.tecMapSnapshot);
  }
  inline bool operator!=(const IonexAssistance& _rhs) const {
    return !(*this == _rhs);
  }
  inline bool operator>(const IonexAssistance& _rhs) const {
    return _rhs < *this;
  }
  inline bool operator>=(const IonexAssistance& _rhs) const {
    return !(*this < _rhs);
  }
  inline bool operator<=(const IonexAssistance& _rhs) const {
    return !(_rhs < *this);
  }

  static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
  inline std::string toString() const {
    std::ostringstream _aidl_os;
    _aidl_os << "IonexAssistance{";
    _aidl_os << "header: " << ::android::internal::ToString(header);
    _aidl_os << ", tecMapSnapshot: " << ::android::internal::ToString(tecMapSnapshot);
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
[[nodiscard]] static inline std::string toString(IonexAssistance::Header::MappingFunction val) {
  switch(val) {
  case IonexAssistance::Header::MappingFunction::NONE:
    return "NONE";
  case IonexAssistance::Header::MappingFunction::COSZ:
    return "COSZ";
  case IonexAssistance::Header::MappingFunction::QFAC:
    return "QFAC";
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
constexpr inline std::array<aidl::android::hardware::gnss::gnss_assistance::IonexAssistance::Header::MappingFunction, 3> enum_values<aidl::android::hardware::gnss::gnss_assistance::IonexAssistance::Header::MappingFunction> = {
  aidl::android::hardware::gnss::gnss_assistance::IonexAssistance::Header::MappingFunction::NONE,
  aidl::android::hardware::gnss::gnss_assistance::IonexAssistance::Header::MappingFunction::COSZ,
  aidl::android::hardware::gnss::gnss_assistance::IonexAssistance::Header::MappingFunction::QFAC,
};
#pragma clang diagnostic pop
}  // namespace internal
}  // namespace ndk
