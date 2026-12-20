/*
 * This file is auto-generated.  DO NOT MODIFY.
 * Using: /tmp/opencode/build-tools-linux/android-15/aidl --lang=ndk --stability=vintf --structured --version=7 -I /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7 -o /tmp/opencode/gen_gnss -h /tmp/opencode/gen_gnss /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/BlocklistedSource.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssCallback.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnss.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/measurement_corrections/SingleSatCorrection.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/measurement_corrections/IMeasurementCorrectionsCallback.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/measurement_corrections/ReflectingPlane.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/measurement_corrections/MeasurementCorrections.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/measurement_corrections/IMeasurementCorrectionsInterface.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/SatellitePvt.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/GnssData.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IAGnssCallback.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IAGnssRilCallback.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/visibility_control/IGnssVisibilityControlCallback.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/visibility_control/IGnssVisibilityControl.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/SatelliteClockInfo.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/GnssPowerStats.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IAGnssRil.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssConfiguration.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/GnssConstellationType.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssPowerIndicationCallback.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/ElapsedRealtime.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssBatching.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssPsds.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssMeasurementInterface.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssGeofence.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IAGnss.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/GnssClock.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssPowerIndication.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/SatelliteVelocityEcef.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/GalileoSatelliteEphemeris.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/GnssAlmanac.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/RealTimeIntegrityModel.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/BeidouSatelliteEphemeris.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/IonexAssistance.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/UtcModel.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/AuxiliaryInformation.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/LeapSecondsModel.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/TimeModel.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/IonosphericCorrection.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/GnssAssistance.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/KeplerianOrbitModel.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/IGnssAssistanceCallback.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/GlonassAlmanac.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/IGnssAssistanceInterface.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/GnssCorrectionComponent.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/GlonassSatelliteEphemeris.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/QzssSatelliteEphemeris.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/GpsSatelliteEphemeris.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/KlobucharIonosphericModel.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/GalileoIonosphericModel.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/gnss_assistance/SatelliteEphemerisTime.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/GnssLocation.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/GnssSignalType.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/GnssMeasurement.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssPsdsCallback.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/CorrelationVector.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssBatchingCallback.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssAntennaInfo.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssMeasurementCallback.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/SatellitePositionEcef.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssDebug.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssNavigationMessageInterface.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssNavigationMessageCallback.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssAntennaInfoCallback.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/IGnssGeofenceCallback.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/PsdsType.aidl /tmp/opencode/hwinterfaces/gnss/aidl/aidl_api/android.hardware.gnss/7/android/hardware/gnss/GnssMultipathIndicator.aidl
 */
#pragma once

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include <android/binder_interface_utils.h>
#include <android/binder_parcelable_utils.h>
#include <android/binder_to_string.h>
#include <aidl/android/hardware/gnss/GnssConstellationType.h>
#include <aidl/android/hardware/gnss/measurement_corrections/ReflectingPlane.h>
#include <aidl/android/hardware/gnss/measurement_corrections/SingleSatCorrection.h>
#ifdef BINDER_STABILITY_SUPPORT
#include <android/binder_stability.h>
#endif  // BINDER_STABILITY_SUPPORT

namespace aidl::android::hardware::gnss::measurement_corrections {
class ReflectingPlane;
}  // namespace aidl::android::hardware::gnss::measurement_corrections
namespace aidl {
namespace android {
namespace hardware {
namespace gnss {
namespace measurement_corrections {
class SingleSatCorrection {
public:
  typedef std::false_type fixed_size;
  static const char* descriptor;

  class ExcessPathInfo {
  public:
    typedef std::false_type fixed_size;
    static const char* descriptor;

    int32_t excessPathInfoFlags = 0;
    float excessPathLengthMeters = 0.000000f;
    float excessPathLengthUncertaintyMeters = 0.000000f;
    ::aidl::android::hardware::gnss::measurement_corrections::ReflectingPlane reflectingPlane;
    float attenuationDb = 0.000000f;

    binder_status_t readFromParcel(const AParcel* parcel);
    binder_status_t writeToParcel(AParcel* parcel) const;

    inline bool operator==(const ExcessPathInfo& _rhs) const {
      return std::tie(excessPathInfoFlags, excessPathLengthMeters, excessPathLengthUncertaintyMeters, reflectingPlane, attenuationDb) == std::tie(_rhs.excessPathInfoFlags, _rhs.excessPathLengthMeters, _rhs.excessPathLengthUncertaintyMeters, _rhs.reflectingPlane, _rhs.attenuationDb);
    }
    inline bool operator<(const ExcessPathInfo& _rhs) const {
      return std::tie(excessPathInfoFlags, excessPathLengthMeters, excessPathLengthUncertaintyMeters, reflectingPlane, attenuationDb) < std::tie(_rhs.excessPathInfoFlags, _rhs.excessPathLengthMeters, _rhs.excessPathLengthUncertaintyMeters, _rhs.reflectingPlane, _rhs.attenuationDb);
    }
    inline bool operator!=(const ExcessPathInfo& _rhs) const {
      return !(*this == _rhs);
    }
    inline bool operator>(const ExcessPathInfo& _rhs) const {
      return _rhs < *this;
    }
    inline bool operator>=(const ExcessPathInfo& _rhs) const {
      return !(*this < _rhs);
    }
    inline bool operator<=(const ExcessPathInfo& _rhs) const {
      return !(_rhs < *this);
    }

    static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
    enum : int32_t { EXCESS_PATH_INFO_HAS_EXCESS_PATH_LENGTH = 1 };
    enum : int32_t { EXCESS_PATH_INFO_HAS_EXCESS_PATH_LENGTH_UNC = 2 };
    enum : int32_t { EXCESS_PATH_INFO_HAS_REFLECTING_PLANE = 4 };
    enum : int32_t { EXCESS_PATH_INFO_HAS_ATTENUATION = 8 };
    inline std::string toString() const {
      std::ostringstream _aidl_os;
      _aidl_os << "ExcessPathInfo{";
      _aidl_os << "excessPathInfoFlags: " << ::android::internal::ToString(excessPathInfoFlags);
      _aidl_os << ", excessPathLengthMeters: " << ::android::internal::ToString(excessPathLengthMeters);
      _aidl_os << ", excessPathLengthUncertaintyMeters: " << ::android::internal::ToString(excessPathLengthUncertaintyMeters);
      _aidl_os << ", reflectingPlane: " << ::android::internal::ToString(reflectingPlane);
      _aidl_os << ", attenuationDb: " << ::android::internal::ToString(attenuationDb);
      _aidl_os << "}";
      return _aidl_os.str();
    }
  };
  int32_t singleSatCorrectionFlags = 0;
  ::aidl::android::hardware::gnss::GnssConstellationType constellation = ::aidl::android::hardware::gnss::GnssConstellationType(0);
  int32_t svid = 0;
  int64_t carrierFrequencyHz = 0L;
  float probSatIsLos = 0.000000f;
  float combinedExcessPathLengthMeters = 0.000000f;
  float combinedExcessPathLengthUncertaintyMeters = 0.000000f;
  float combinedAttenuationDb = 0.000000f;
  std::vector<::aidl::android::hardware::gnss::measurement_corrections::SingleSatCorrection::ExcessPathInfo> excessPathInfos;

  binder_status_t readFromParcel(const AParcel* parcel);
  binder_status_t writeToParcel(AParcel* parcel) const;

  inline bool operator==(const SingleSatCorrection& _rhs) const {
    return std::tie(singleSatCorrectionFlags, constellation, svid, carrierFrequencyHz, probSatIsLos, combinedExcessPathLengthMeters, combinedExcessPathLengthUncertaintyMeters, combinedAttenuationDb, excessPathInfos) == std::tie(_rhs.singleSatCorrectionFlags, _rhs.constellation, _rhs.svid, _rhs.carrierFrequencyHz, _rhs.probSatIsLos, _rhs.combinedExcessPathLengthMeters, _rhs.combinedExcessPathLengthUncertaintyMeters, _rhs.combinedAttenuationDb, _rhs.excessPathInfos);
  }
  inline bool operator<(const SingleSatCorrection& _rhs) const {
    return std::tie(singleSatCorrectionFlags, constellation, svid, carrierFrequencyHz, probSatIsLos, combinedExcessPathLengthMeters, combinedExcessPathLengthUncertaintyMeters, combinedAttenuationDb, excessPathInfos) < std::tie(_rhs.singleSatCorrectionFlags, _rhs.constellation, _rhs.svid, _rhs.carrierFrequencyHz, _rhs.probSatIsLos, _rhs.combinedExcessPathLengthMeters, _rhs.combinedExcessPathLengthUncertaintyMeters, _rhs.combinedAttenuationDb, _rhs.excessPathInfos);
  }
  inline bool operator!=(const SingleSatCorrection& _rhs) const {
    return !(*this == _rhs);
  }
  inline bool operator>(const SingleSatCorrection& _rhs) const {
    return _rhs < *this;
  }
  inline bool operator>=(const SingleSatCorrection& _rhs) const {
    return !(*this < _rhs);
  }
  inline bool operator<=(const SingleSatCorrection& _rhs) const {
    return !(_rhs < *this);
  }

  static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
  enum : int32_t { SINGLE_SAT_CORRECTION_HAS_SAT_IS_LOS_PROBABILITY = 1 };
  enum : int32_t { SINGLE_SAT_CORRECTION_HAS_COMBINED_EXCESS_PATH_LENGTH = 2 };
  enum : int32_t { SINGLE_SAT_CORRECTION_HAS_COMBINED_EXCESS_PATH_LENGTH_UNC = 4 };
  enum : int32_t { SINGLE_SAT_CORRECTION_HAS_COMBINED_ATTENUATION = 16 };
  inline std::string toString() const {
    std::ostringstream _aidl_os;
    _aidl_os << "SingleSatCorrection{";
    _aidl_os << "singleSatCorrectionFlags: " << ::android::internal::ToString(singleSatCorrectionFlags);
    _aidl_os << ", constellation: " << ::android::internal::ToString(constellation);
    _aidl_os << ", svid: " << ::android::internal::ToString(svid);
    _aidl_os << ", carrierFrequencyHz: " << ::android::internal::ToString(carrierFrequencyHz);
    _aidl_os << ", probSatIsLos: " << ::android::internal::ToString(probSatIsLos);
    _aidl_os << ", combinedExcessPathLengthMeters: " << ::android::internal::ToString(combinedExcessPathLengthMeters);
    _aidl_os << ", combinedExcessPathLengthUncertaintyMeters: " << ::android::internal::ToString(combinedExcessPathLengthUncertaintyMeters);
    _aidl_os << ", combinedAttenuationDb: " << ::android::internal::ToString(combinedAttenuationDb);
    _aidl_os << ", excessPathInfos: " << ::android::internal::ToString(excessPathInfos);
    _aidl_os << "}";
    return _aidl_os.str();
  }
};
}  // namespace measurement_corrections
}  // namespace gnss
}  // namespace hardware
}  // namespace android
}  // namespace aidl
