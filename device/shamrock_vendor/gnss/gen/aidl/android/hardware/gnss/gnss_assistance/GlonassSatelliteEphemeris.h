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
#include <aidl/android/hardware/gnss/gnss_assistance/GlonassSatelliteEphemeris.h>
#ifdef BINDER_STABILITY_SUPPORT
#include <android/binder_stability.h>
#endif  // BINDER_STABILITY_SUPPORT

namespace aidl {
namespace android {
namespace hardware {
namespace gnss {
namespace gnss_assistance {
class GlonassSatelliteEphemeris {
public:
  typedef std::false_type fixed_size;
  static const char* descriptor;

  class GlonassSatelliteClockModel {
  public:
    typedef std::false_type fixed_size;
    static const char* descriptor;

    int64_t timeOfClockSeconds = 0L;
    double clockBias = 0.000000;
    double frequencyBias = 0.000000;
    int32_t frequencyChannelNumber = 0;
    double groupDelayDiffSeconds = 0.000000;

    binder_status_t readFromParcel(const AParcel* parcel);
    binder_status_t writeToParcel(AParcel* parcel) const;

    inline bool operator==(const GlonassSatelliteClockModel& _rhs) const {
      return std::tie(timeOfClockSeconds, clockBias, frequencyBias, frequencyChannelNumber, groupDelayDiffSeconds) == std::tie(_rhs.timeOfClockSeconds, _rhs.clockBias, _rhs.frequencyBias, _rhs.frequencyChannelNumber, _rhs.groupDelayDiffSeconds);
    }
    inline bool operator<(const GlonassSatelliteClockModel& _rhs) const {
      return std::tie(timeOfClockSeconds, clockBias, frequencyBias, frequencyChannelNumber, groupDelayDiffSeconds) < std::tie(_rhs.timeOfClockSeconds, _rhs.clockBias, _rhs.frequencyBias, _rhs.frequencyChannelNumber, _rhs.groupDelayDiffSeconds);
    }
    inline bool operator!=(const GlonassSatelliteClockModel& _rhs) const {
      return !(*this == _rhs);
    }
    inline bool operator>(const GlonassSatelliteClockModel& _rhs) const {
      return _rhs < *this;
    }
    inline bool operator>=(const GlonassSatelliteClockModel& _rhs) const {
      return !(*this < _rhs);
    }
    inline bool operator<=(const GlonassSatelliteClockModel& _rhs) const {
      return !(_rhs < *this);
    }

    static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
    inline std::string toString() const {
      std::ostringstream _aidl_os;
      _aidl_os << "GlonassSatelliteClockModel{";
      _aidl_os << "timeOfClockSeconds: " << ::android::internal::ToString(timeOfClockSeconds);
      _aidl_os << ", clockBias: " << ::android::internal::ToString(clockBias);
      _aidl_os << ", frequencyBias: " << ::android::internal::ToString(frequencyBias);
      _aidl_os << ", frequencyChannelNumber: " << ::android::internal::ToString(frequencyChannelNumber);
      _aidl_os << ", groupDelayDiffSeconds: " << ::android::internal::ToString(groupDelayDiffSeconds);
      _aidl_os << "}";
      return _aidl_os.str();
    }
  };
  class GlonassSatelliteOrbitModel {
  public:
    typedef std::false_type fixed_size;
    static const char* descriptor;

    double x = 0.000000;
    double xDot = 0.000000;
    double xAccel = 0.000000;
    double y = 0.000000;
    double yDot = 0.000000;
    double yAccel = 0.000000;
    double z = 0.000000;
    double zDot = 0.000000;
    double zAccel = 0.000000;

    binder_status_t readFromParcel(const AParcel* parcel);
    binder_status_t writeToParcel(AParcel* parcel) const;

    inline bool operator==(const GlonassSatelliteOrbitModel& _rhs) const {
      return std::tie(x, xDot, xAccel, y, yDot, yAccel, z, zDot, zAccel) == std::tie(_rhs.x, _rhs.xDot, _rhs.xAccel, _rhs.y, _rhs.yDot, _rhs.yAccel, _rhs.z, _rhs.zDot, _rhs.zAccel);
    }
    inline bool operator<(const GlonassSatelliteOrbitModel& _rhs) const {
      return std::tie(x, xDot, xAccel, y, yDot, yAccel, z, zDot, zAccel) < std::tie(_rhs.x, _rhs.xDot, _rhs.xAccel, _rhs.y, _rhs.yDot, _rhs.yAccel, _rhs.z, _rhs.zDot, _rhs.zAccel);
    }
    inline bool operator!=(const GlonassSatelliteOrbitModel& _rhs) const {
      return !(*this == _rhs);
    }
    inline bool operator>(const GlonassSatelliteOrbitModel& _rhs) const {
      return _rhs < *this;
    }
    inline bool operator>=(const GlonassSatelliteOrbitModel& _rhs) const {
      return !(*this < _rhs);
    }
    inline bool operator<=(const GlonassSatelliteOrbitModel& _rhs) const {
      return !(_rhs < *this);
    }

    static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
    inline std::string toString() const {
      std::ostringstream _aidl_os;
      _aidl_os << "GlonassSatelliteOrbitModel{";
      _aidl_os << "x: " << ::android::internal::ToString(x);
      _aidl_os << ", xDot: " << ::android::internal::ToString(xDot);
      _aidl_os << ", xAccel: " << ::android::internal::ToString(xAccel);
      _aidl_os << ", y: " << ::android::internal::ToString(y);
      _aidl_os << ", yDot: " << ::android::internal::ToString(yDot);
      _aidl_os << ", yAccel: " << ::android::internal::ToString(yAccel);
      _aidl_os << ", z: " << ::android::internal::ToString(z);
      _aidl_os << ", zDot: " << ::android::internal::ToString(zDot);
      _aidl_os << ", zAccel: " << ::android::internal::ToString(zAccel);
      _aidl_os << "}";
      return _aidl_os.str();
    }
  };
  int32_t slotNumber = 0;
  int32_t svHealth = 0;
  double frameTimeSeconds = 0.000000;
  int32_t ageInDays = 0;
  int32_t updateIntervalMinutes = 0;
  bool isOddUpdateInterval = false;
  bool isGlonassM = false;
  ::aidl::android::hardware::gnss::gnss_assistance::GlonassSatelliteEphemeris::GlonassSatelliteClockModel satelliteClockModel;
  ::aidl::android::hardware::gnss::gnss_assistance::GlonassSatelliteEphemeris::GlonassSatelliteOrbitModel satelliteOrbitModel;

  binder_status_t readFromParcel(const AParcel* parcel);
  binder_status_t writeToParcel(AParcel* parcel) const;

  inline bool operator==(const GlonassSatelliteEphemeris& _rhs) const {
    return std::tie(slotNumber, svHealth, frameTimeSeconds, ageInDays, updateIntervalMinutes, isOddUpdateInterval, isGlonassM, satelliteClockModel, satelliteOrbitModel) == std::tie(_rhs.slotNumber, _rhs.svHealth, _rhs.frameTimeSeconds, _rhs.ageInDays, _rhs.updateIntervalMinutes, _rhs.isOddUpdateInterval, _rhs.isGlonassM, _rhs.satelliteClockModel, _rhs.satelliteOrbitModel);
  }
  inline bool operator<(const GlonassSatelliteEphemeris& _rhs) const {
    return std::tie(slotNumber, svHealth, frameTimeSeconds, ageInDays, updateIntervalMinutes, isOddUpdateInterval, isGlonassM, satelliteClockModel, satelliteOrbitModel) < std::tie(_rhs.slotNumber, _rhs.svHealth, _rhs.frameTimeSeconds, _rhs.ageInDays, _rhs.updateIntervalMinutes, _rhs.isOddUpdateInterval, _rhs.isGlonassM, _rhs.satelliteClockModel, _rhs.satelliteOrbitModel);
  }
  inline bool operator!=(const GlonassSatelliteEphemeris& _rhs) const {
    return !(*this == _rhs);
  }
  inline bool operator>(const GlonassSatelliteEphemeris& _rhs) const {
    return _rhs < *this;
  }
  inline bool operator>=(const GlonassSatelliteEphemeris& _rhs) const {
    return !(*this < _rhs);
  }
  inline bool operator<=(const GlonassSatelliteEphemeris& _rhs) const {
    return !(_rhs < *this);
  }

  static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
  enum : int32_t { GLONASS_HEALTH_STATUS_HEALTHY = 0 };
  enum : int32_t { GLONASS_HEALTH_STATUS_UNHEALTHY = 1 };
  inline std::string toString() const {
    std::ostringstream _aidl_os;
    _aidl_os << "GlonassSatelliteEphemeris{";
    _aidl_os << "slotNumber: " << ::android::internal::ToString(slotNumber);
    _aidl_os << ", svHealth: " << ::android::internal::ToString(svHealth);
    _aidl_os << ", frameTimeSeconds: " << ::android::internal::ToString(frameTimeSeconds);
    _aidl_os << ", ageInDays: " << ::android::internal::ToString(ageInDays);
    _aidl_os << ", updateIntervalMinutes: " << ::android::internal::ToString(updateIntervalMinutes);
    _aidl_os << ", isOddUpdateInterval: " << ::android::internal::ToString(isOddUpdateInterval);
    _aidl_os << ", isGlonassM: " << ::android::internal::ToString(isGlonassM);
    _aidl_os << ", satelliteClockModel: " << ::android::internal::ToString(satelliteClockModel);
    _aidl_os << ", satelliteOrbitModel: " << ::android::internal::ToString(satelliteOrbitModel);
    _aidl_os << "}";
    return _aidl_os.str();
  }
};
}  // namespace gnss_assistance
}  // namespace gnss
}  // namespace hardware
}  // namespace android
}  // namespace aidl
