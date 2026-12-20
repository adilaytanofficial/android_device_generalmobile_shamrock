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
#include <aidl/android/hardware/gnss/GnssSignalType.h>
#include <aidl/android/hardware/gnss/gnss_assistance/AuxiliaryInformation.h>
#ifdef BINDER_STABILITY_SUPPORT
#include <android/binder_stability.h>
#endif  // BINDER_STABILITY_SUPPORT

namespace aidl::android::hardware::gnss {
class GnssSignalType;
}  // namespace aidl::android::hardware::gnss
namespace aidl {
namespace android {
namespace hardware {
namespace gnss {
namespace gnss_assistance {
class AuxiliaryInformation {
public:
  typedef std::false_type fixed_size;
  static const char* descriptor;

  enum class BeidouB1CSatelliteOrbitType : int32_t {
    UNDEFINED = 0,
    GEO = 1,
    IGSO = 2,
    MEO = 3,
  };

  int32_t svid = 0;
  std::vector<::aidl::android::hardware::gnss::GnssSignalType> availableSignalTypes;
  int32_t frequencyChannelNumber = 0;
  ::aidl::android::hardware::gnss::gnss_assistance::AuxiliaryInformation::BeidouB1CSatelliteOrbitType satType = ::aidl::android::hardware::gnss::gnss_assistance::AuxiliaryInformation::BeidouB1CSatelliteOrbitType(0);

  binder_status_t readFromParcel(const AParcel* parcel);
  binder_status_t writeToParcel(AParcel* parcel) const;

  inline bool operator==(const AuxiliaryInformation& _rhs) const {
    return std::tie(svid, availableSignalTypes, frequencyChannelNumber, satType) == std::tie(_rhs.svid, _rhs.availableSignalTypes, _rhs.frequencyChannelNumber, _rhs.satType);
  }
  inline bool operator<(const AuxiliaryInformation& _rhs) const {
    return std::tie(svid, availableSignalTypes, frequencyChannelNumber, satType) < std::tie(_rhs.svid, _rhs.availableSignalTypes, _rhs.frequencyChannelNumber, _rhs.satType);
  }
  inline bool operator!=(const AuxiliaryInformation& _rhs) const {
    return !(*this == _rhs);
  }
  inline bool operator>(const AuxiliaryInformation& _rhs) const {
    return _rhs < *this;
  }
  inline bool operator>=(const AuxiliaryInformation& _rhs) const {
    return !(*this < _rhs);
  }
  inline bool operator<=(const AuxiliaryInformation& _rhs) const {
    return !(_rhs < *this);
  }

  static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
  inline std::string toString() const {
    std::ostringstream _aidl_os;
    _aidl_os << "AuxiliaryInformation{";
    _aidl_os << "svid: " << ::android::internal::ToString(svid);
    _aidl_os << ", availableSignalTypes: " << ::android::internal::ToString(availableSignalTypes);
    _aidl_os << ", frequencyChannelNumber: " << ::android::internal::ToString(frequencyChannelNumber);
    _aidl_os << ", satType: " << ::android::internal::ToString(satType);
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
[[nodiscard]] static inline std::string toString(AuxiliaryInformation::BeidouB1CSatelliteOrbitType val) {
  switch(val) {
  case AuxiliaryInformation::BeidouB1CSatelliteOrbitType::UNDEFINED:
    return "UNDEFINED";
  case AuxiliaryInformation::BeidouB1CSatelliteOrbitType::GEO:
    return "GEO";
  case AuxiliaryInformation::BeidouB1CSatelliteOrbitType::IGSO:
    return "IGSO";
  case AuxiliaryInformation::BeidouB1CSatelliteOrbitType::MEO:
    return "MEO";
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
constexpr inline std::array<aidl::android::hardware::gnss::gnss_assistance::AuxiliaryInformation::BeidouB1CSatelliteOrbitType, 4> enum_values<aidl::android::hardware::gnss::gnss_assistance::AuxiliaryInformation::BeidouB1CSatelliteOrbitType> = {
  aidl::android::hardware::gnss::gnss_assistance::AuxiliaryInformation::BeidouB1CSatelliteOrbitType::UNDEFINED,
  aidl::android::hardware::gnss::gnss_assistance::AuxiliaryInformation::BeidouB1CSatelliteOrbitType::GEO,
  aidl::android::hardware::gnss::gnss_assistance::AuxiliaryInformation::BeidouB1CSatelliteOrbitType::IGSO,
  aidl::android::hardware::gnss::gnss_assistance::AuxiliaryInformation::BeidouB1CSatelliteOrbitType::MEO,
};
#pragma clang diagnostic pop
}  // namespace internal
}  // namespace ndk
