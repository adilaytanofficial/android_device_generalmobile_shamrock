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
#include <aidl/android/hardware/gnss/gnss_assistance/GpsSatelliteEphemeris.h>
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
class GpsSatelliteEphemeris {
public:
  typedef std::false_type fixed_size;
  static const char* descriptor;

  class GpsL2Params {
  public:
    typedef std::false_type fixed_size;
    static const char* descriptor;

    int32_t l2Code = 0;
    int32_t l2Flag = 0;

    binder_status_t readFromParcel(const AParcel* parcel);
    binder_status_t writeToParcel(AParcel* parcel) const;

    inline bool operator==(const GpsL2Params& _rhs) const {
      return std::tie(l2Code, l2Flag) == std::tie(_rhs.l2Code, _rhs.l2Flag);
    }
    inline bool operator<(const GpsL2Params& _rhs) const {
      return std::tie(l2Code, l2Flag) < std::tie(_rhs.l2Code, _rhs.l2Flag);
    }
    inline bool operator!=(const GpsL2Params& _rhs) const {
      return !(*this == _rhs);
    }
    inline bool operator>(const GpsL2Params& _rhs) const {
      return _rhs < *this;
    }
    inline bool operator>=(const GpsL2Params& _rhs) const {
      return !(*this < _rhs);
    }
    inline bool operator<=(const GpsL2Params& _rhs) const {
      return !(_rhs < *this);
    }

    static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
    inline std::string toString() const {
      std::ostringstream _aidl_os;
      _aidl_os << "GpsL2Params{";
      _aidl_os << "l2Code: " << ::android::internal::ToString(l2Code);
      _aidl_os << ", l2Flag: " << ::android::internal::ToString(l2Flag);
      _aidl_os << "}";
      return _aidl_os.str();
    }
  };
  class GpsSatelliteClockModel {
  public:
    typedef std::false_type fixed_size;
    static const char* descriptor;

    int64_t timeOfClockSeconds = 0L;
    double af0 = 0.000000;
    double af1 = 0.000000;
    double af2 = 0.000000;
    double tgd = 0.000000;
    int32_t iodc = 0;

    binder_status_t readFromParcel(const AParcel* parcel);
    binder_status_t writeToParcel(AParcel* parcel) const;

    inline bool operator==(const GpsSatelliteClockModel& _rhs) const {
      return std::tie(timeOfClockSeconds, af0, af1, af2, tgd, iodc) == std::tie(_rhs.timeOfClockSeconds, _rhs.af0, _rhs.af1, _rhs.af2, _rhs.tgd, _rhs.iodc);
    }
    inline bool operator<(const GpsSatelliteClockModel& _rhs) const {
      return std::tie(timeOfClockSeconds, af0, af1, af2, tgd, iodc) < std::tie(_rhs.timeOfClockSeconds, _rhs.af0, _rhs.af1, _rhs.af2, _rhs.tgd, _rhs.iodc);
    }
    inline bool operator!=(const GpsSatelliteClockModel& _rhs) const {
      return !(*this == _rhs);
    }
    inline bool operator>(const GpsSatelliteClockModel& _rhs) const {
      return _rhs < *this;
    }
    inline bool operator>=(const GpsSatelliteClockModel& _rhs) const {
      return !(*this < _rhs);
    }
    inline bool operator<=(const GpsSatelliteClockModel& _rhs) const {
      return !(_rhs < *this);
    }

    static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
    inline std::string toString() const {
      std::ostringstream _aidl_os;
      _aidl_os << "GpsSatelliteClockModel{";
      _aidl_os << "timeOfClockSeconds: " << ::android::internal::ToString(timeOfClockSeconds);
      _aidl_os << ", af0: " << ::android::internal::ToString(af0);
      _aidl_os << ", af1: " << ::android::internal::ToString(af1);
      _aidl_os << ", af2: " << ::android::internal::ToString(af2);
      _aidl_os << ", tgd: " << ::android::internal::ToString(tgd);
      _aidl_os << ", iodc: " << ::android::internal::ToString(iodc);
      _aidl_os << "}";
      return _aidl_os.str();
    }
  };
  class GpsSatelliteHealth {
  public:
    typedef std::false_type fixed_size;
    static const char* descriptor;

    int32_t svHealth = 0;
    double svAccur = 0.000000;
    double fitInt = 0.000000;

    binder_status_t readFromParcel(const AParcel* parcel);
    binder_status_t writeToParcel(AParcel* parcel) const;

    inline bool operator==(const GpsSatelliteHealth& _rhs) const {
      return std::tie(svHealth, svAccur, fitInt) == std::tie(_rhs.svHealth, _rhs.svAccur, _rhs.fitInt);
    }
    inline bool operator<(const GpsSatelliteHealth& _rhs) const {
      return std::tie(svHealth, svAccur, fitInt) < std::tie(_rhs.svHealth, _rhs.svAccur, _rhs.fitInt);
    }
    inline bool operator!=(const GpsSatelliteHealth& _rhs) const {
      return !(*this == _rhs);
    }
    inline bool operator>(const GpsSatelliteHealth& _rhs) const {
      return _rhs < *this;
    }
    inline bool operator>=(const GpsSatelliteHealth& _rhs) const {
      return !(*this < _rhs);
    }
    inline bool operator<=(const GpsSatelliteHealth& _rhs) const {
      return !(_rhs < *this);
    }

    static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
    inline std::string toString() const {
      std::ostringstream _aidl_os;
      _aidl_os << "GpsSatelliteHealth{";
      _aidl_os << "svHealth: " << ::android::internal::ToString(svHealth);
      _aidl_os << ", svAccur: " << ::android::internal::ToString(svAccur);
      _aidl_os << ", fitInt: " << ::android::internal::ToString(fitInt);
      _aidl_os << "}";
      return _aidl_os.str();
    }
  };
  int32_t svid = 0;
  ::aidl::android::hardware::gnss::gnss_assistance::GpsSatelliteEphemeris::GpsL2Params gpsL2Params;
  ::aidl::android::hardware::gnss::gnss_assistance::GpsSatelliteEphemeris::GpsSatelliteClockModel satelliteClockModel;
  ::aidl::android::hardware::gnss::gnss_assistance::KeplerianOrbitModel satelliteOrbitModel;
  ::aidl::android::hardware::gnss::gnss_assistance::GpsSatelliteEphemeris::GpsSatelliteHealth satelliteHealth;
  ::aidl::android::hardware::gnss::gnss_assistance::SatelliteEphemerisTime satelliteEphemerisTime;

  binder_status_t readFromParcel(const AParcel* parcel);
  binder_status_t writeToParcel(AParcel* parcel) const;

  inline bool operator==(const GpsSatelliteEphemeris& _rhs) const {
    return std::tie(svid, gpsL2Params, satelliteClockModel, satelliteOrbitModel, satelliteHealth, satelliteEphemerisTime) == std::tie(_rhs.svid, _rhs.gpsL2Params, _rhs.satelliteClockModel, _rhs.satelliteOrbitModel, _rhs.satelliteHealth, _rhs.satelliteEphemerisTime);
  }
  inline bool operator<(const GpsSatelliteEphemeris& _rhs) const {
    return std::tie(svid, gpsL2Params, satelliteClockModel, satelliteOrbitModel, satelliteHealth, satelliteEphemerisTime) < std::tie(_rhs.svid, _rhs.gpsL2Params, _rhs.satelliteClockModel, _rhs.satelliteOrbitModel, _rhs.satelliteHealth, _rhs.satelliteEphemerisTime);
  }
  inline bool operator!=(const GpsSatelliteEphemeris& _rhs) const {
    return !(*this == _rhs);
  }
  inline bool operator>(const GpsSatelliteEphemeris& _rhs) const {
    return _rhs < *this;
  }
  inline bool operator>=(const GpsSatelliteEphemeris& _rhs) const {
    return !(*this < _rhs);
  }
  inline bool operator<=(const GpsSatelliteEphemeris& _rhs) const {
    return !(_rhs < *this);
  }

  static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
  inline std::string toString() const {
    std::ostringstream _aidl_os;
    _aidl_os << "GpsSatelliteEphemeris{";
    _aidl_os << "svid: " << ::android::internal::ToString(svid);
    _aidl_os << ", gpsL2Params: " << ::android::internal::ToString(gpsL2Params);
    _aidl_os << ", satelliteClockModel: " << ::android::internal::ToString(satelliteClockModel);
    _aidl_os << ", satelliteOrbitModel: " << ::android::internal::ToString(satelliteOrbitModel);
    _aidl_os << ", satelliteHealth: " << ::android::internal::ToString(satelliteHealth);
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
