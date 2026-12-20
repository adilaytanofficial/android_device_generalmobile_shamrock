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
#include <aidl/android/hardware/gnss/gnss_assistance/AuxiliaryInformation.h>
#include <aidl/android/hardware/gnss/gnss_assistance/BeidouSatelliteEphemeris.h>
#include <aidl/android/hardware/gnss/gnss_assistance/GalileoIonosphericModel.h>
#include <aidl/android/hardware/gnss/gnss_assistance/GalileoSatelliteEphemeris.h>
#include <aidl/android/hardware/gnss/gnss_assistance/GlonassAlmanac.h>
#include <aidl/android/hardware/gnss/gnss_assistance/GlonassSatelliteEphemeris.h>
#include <aidl/android/hardware/gnss/gnss_assistance/GnssAlmanac.h>
#include <aidl/android/hardware/gnss/gnss_assistance/GnssAssistance.h>
#include <aidl/android/hardware/gnss/gnss_assistance/GpsSatelliteEphemeris.h>
#include <aidl/android/hardware/gnss/gnss_assistance/IonexAssistance.h>
#include <aidl/android/hardware/gnss/gnss_assistance/IonosphericCorrection.h>
#include <aidl/android/hardware/gnss/gnss_assistance/KlobucharIonosphericModel.h>
#include <aidl/android/hardware/gnss/gnss_assistance/LeapSecondsModel.h>
#include <aidl/android/hardware/gnss/gnss_assistance/QzssSatelliteEphemeris.h>
#include <aidl/android/hardware/gnss/gnss_assistance/RealTimeIntegrityModel.h>
#include <aidl/android/hardware/gnss/gnss_assistance/TimeModel.h>
#include <aidl/android/hardware/gnss/gnss_assistance/UtcModel.h>
#ifdef BINDER_STABILITY_SUPPORT
#include <android/binder_stability.h>
#endif  // BINDER_STABILITY_SUPPORT

namespace aidl::android::hardware::gnss::gnss_assistance {
class AuxiliaryInformation;
class BeidouSatelliteEphemeris;
class GalileoIonosphericModel;
class GalileoSatelliteEphemeris;
class GlonassAlmanac;
class GlonassSatelliteEphemeris;
class GnssAlmanac;
class GpsSatelliteEphemeris;
class IonexAssistance;
class IonosphericCorrection;
class KlobucharIonosphericModel;
class LeapSecondsModel;
class QzssSatelliteEphemeris;
class RealTimeIntegrityModel;
class TimeModel;
class UtcModel;
}  // namespace aidl::android::hardware::gnss::gnss_assistance
namespace aidl {
namespace android {
namespace hardware {
namespace gnss {
namespace gnss_assistance {
class GnssAssistance {
public:
  typedef std::false_type fixed_size;
  static const char* descriptor;

  class GnssSatelliteCorrections {
  public:
    typedef std::false_type fixed_size;
    static const char* descriptor;

    int32_t svid = 0;
    std::vector<::aidl::android::hardware::gnss::gnss_assistance::IonosphericCorrection> ionosphericCorrections;

    binder_status_t readFromParcel(const AParcel* parcel);
    binder_status_t writeToParcel(AParcel* parcel) const;

    inline bool operator==(const GnssSatelliteCorrections& _rhs) const {
      return std::tie(svid, ionosphericCorrections) == std::tie(_rhs.svid, _rhs.ionosphericCorrections);
    }
    inline bool operator<(const GnssSatelliteCorrections& _rhs) const {
      return std::tie(svid, ionosphericCorrections) < std::tie(_rhs.svid, _rhs.ionosphericCorrections);
    }
    inline bool operator!=(const GnssSatelliteCorrections& _rhs) const {
      return !(*this == _rhs);
    }
    inline bool operator>(const GnssSatelliteCorrections& _rhs) const {
      return _rhs < *this;
    }
    inline bool operator>=(const GnssSatelliteCorrections& _rhs) const {
      return !(*this < _rhs);
    }
    inline bool operator<=(const GnssSatelliteCorrections& _rhs) const {
      return !(_rhs < *this);
    }

    static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
    inline std::string toString() const {
      std::ostringstream _aidl_os;
      _aidl_os << "GnssSatelliteCorrections{";
      _aidl_os << "svid: " << ::android::internal::ToString(svid);
      _aidl_os << ", ionosphericCorrections: " << ::android::internal::ToString(ionosphericCorrections);
      _aidl_os << "}";
      return _aidl_os.str();
    }
  };
  #pragma clang diagnostic push
  #pragma clang diagnostic ignored "-Wdeprecated-declarations"
  class GpsAssistance {
  public:
    typedef std::false_type fixed_size;
    static const char* descriptor;

    std::optional<::aidl::android::hardware::gnss::gnss_assistance::GnssAlmanac> almanac;
    std::optional<::aidl::android::hardware::gnss::gnss_assistance::KlobucharIonosphericModel> ionosphericModel;
    std::optional<::aidl::android::hardware::gnss::gnss_assistance::UtcModel> utcModel;
    std::optional<::aidl::android::hardware::gnss::gnss_assistance::LeapSecondsModel> leapSecondsModel;
    std::vector<::aidl::android::hardware::gnss::gnss_assistance::TimeModel> timeModels;
    std::vector<::aidl::android::hardware::gnss::gnss_assistance::GpsSatelliteEphemeris> satelliteEphemeris;
    std::vector<::aidl::android::hardware::gnss::gnss_assistance::RealTimeIntegrityModel> realTimeIntegrityModels;
    std::vector<::aidl::android::hardware::gnss::gnss_assistance::GnssAssistance::GnssSatelliteCorrections> satelliteCorrections;
    ::aidl::android::hardware::gnss::gnss_assistance::AuxiliaryInformation __attribute__((deprecated("use auxiliaryInformations"))) auxiliaryInformation;
    std::vector<::aidl::android::hardware::gnss::gnss_assistance::AuxiliaryInformation> auxiliaryInformations = {};

    binder_status_t readFromParcel(const AParcel* parcel);
    binder_status_t writeToParcel(AParcel* parcel) const;

    inline bool operator==(const GpsAssistance& _rhs) const {
      return std::tie(almanac, ionosphericModel, utcModel, leapSecondsModel, timeModels, satelliteEphemeris, realTimeIntegrityModels, satelliteCorrections, auxiliaryInformation, auxiliaryInformations) == std::tie(_rhs.almanac, _rhs.ionosphericModel, _rhs.utcModel, _rhs.leapSecondsModel, _rhs.timeModels, _rhs.satelliteEphemeris, _rhs.realTimeIntegrityModels, _rhs.satelliteCorrections, _rhs.auxiliaryInformation, _rhs.auxiliaryInformations);
    }
    inline bool operator<(const GpsAssistance& _rhs) const {
      return std::tie(almanac, ionosphericModel, utcModel, leapSecondsModel, timeModels, satelliteEphemeris, realTimeIntegrityModels, satelliteCorrections, auxiliaryInformation, auxiliaryInformations) < std::tie(_rhs.almanac, _rhs.ionosphericModel, _rhs.utcModel, _rhs.leapSecondsModel, _rhs.timeModels, _rhs.satelliteEphemeris, _rhs.realTimeIntegrityModels, _rhs.satelliteCorrections, _rhs.auxiliaryInformation, _rhs.auxiliaryInformations);
    }
    inline bool operator!=(const GpsAssistance& _rhs) const {
      return !(*this == _rhs);
    }
    inline bool operator>(const GpsAssistance& _rhs) const {
      return _rhs < *this;
    }
    inline bool operator>=(const GpsAssistance& _rhs) const {
      return !(*this < _rhs);
    }
    inline bool operator<=(const GpsAssistance& _rhs) const {
      return !(_rhs < *this);
    }

    static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
    inline std::string toString() const {
      std::ostringstream _aidl_os;
      _aidl_os << "GpsAssistance{";
      _aidl_os << "almanac: " << ::android::internal::ToString(almanac);
      _aidl_os << ", ionosphericModel: " << ::android::internal::ToString(ionosphericModel);
      _aidl_os << ", utcModel: " << ::android::internal::ToString(utcModel);
      _aidl_os << ", leapSecondsModel: " << ::android::internal::ToString(leapSecondsModel);
      _aidl_os << ", timeModels: " << ::android::internal::ToString(timeModels);
      _aidl_os << ", satelliteEphemeris: " << ::android::internal::ToString(satelliteEphemeris);
      _aidl_os << ", realTimeIntegrityModels: " << ::android::internal::ToString(realTimeIntegrityModels);
      _aidl_os << ", satelliteCorrections: " << ::android::internal::ToString(satelliteCorrections);
      _aidl_os << ", auxiliaryInformation: " << ::android::internal::ToString(auxiliaryInformation);
      _aidl_os << ", auxiliaryInformations: " << ::android::internal::ToString(auxiliaryInformations);
      _aidl_os << "}";
      return _aidl_os.str();
    }
  };
  #pragma clang diagnostic pop
  #pragma clang diagnostic push
  #pragma clang diagnostic ignored "-Wdeprecated-declarations"
  class GalileoAssistance {
  public:
    typedef std::false_type fixed_size;
    static const char* descriptor;

    std::optional<::aidl::android::hardware::gnss::gnss_assistance::GnssAlmanac> almanac;
    std::optional<::aidl::android::hardware::gnss::gnss_assistance::GalileoIonosphericModel> ionosphericModel;
    std::optional<::aidl::android::hardware::gnss::gnss_assistance::UtcModel> utcModel;
    std::optional<::aidl::android::hardware::gnss::gnss_assistance::LeapSecondsModel> leapSecondsModel;
    std::vector<::aidl::android::hardware::gnss::gnss_assistance::TimeModel> timeModels;
    std::vector<::aidl::android::hardware::gnss::gnss_assistance::GalileoSatelliteEphemeris> satelliteEphemeris;
    std::vector<::aidl::android::hardware::gnss::gnss_assistance::RealTimeIntegrityModel> realTimeIntegrityModels;
    std::vector<::aidl::android::hardware::gnss::gnss_assistance::GnssAssistance::GnssSatelliteCorrections> satelliteCorrections;
    ::aidl::android::hardware::gnss::gnss_assistance::AuxiliaryInformation __attribute__((deprecated("use auxiliaryInformations"))) auxiliaryInformation;
    std::vector<::aidl::android::hardware::gnss::gnss_assistance::AuxiliaryInformation> auxiliaryInformations = {};

    binder_status_t readFromParcel(const AParcel* parcel);
    binder_status_t writeToParcel(AParcel* parcel) const;

    inline bool operator==(const GalileoAssistance& _rhs) const {
      return std::tie(almanac, ionosphericModel, utcModel, leapSecondsModel, timeModels, satelliteEphemeris, realTimeIntegrityModels, satelliteCorrections, auxiliaryInformation, auxiliaryInformations) == std::tie(_rhs.almanac, _rhs.ionosphericModel, _rhs.utcModel, _rhs.leapSecondsModel, _rhs.timeModels, _rhs.satelliteEphemeris, _rhs.realTimeIntegrityModels, _rhs.satelliteCorrections, _rhs.auxiliaryInformation, _rhs.auxiliaryInformations);
    }
    inline bool operator<(const GalileoAssistance& _rhs) const {
      return std::tie(almanac, ionosphericModel, utcModel, leapSecondsModel, timeModels, satelliteEphemeris, realTimeIntegrityModels, satelliteCorrections, auxiliaryInformation, auxiliaryInformations) < std::tie(_rhs.almanac, _rhs.ionosphericModel, _rhs.utcModel, _rhs.leapSecondsModel, _rhs.timeModels, _rhs.satelliteEphemeris, _rhs.realTimeIntegrityModels, _rhs.satelliteCorrections, _rhs.auxiliaryInformation, _rhs.auxiliaryInformations);
    }
    inline bool operator!=(const GalileoAssistance& _rhs) const {
      return !(*this == _rhs);
    }
    inline bool operator>(const GalileoAssistance& _rhs) const {
      return _rhs < *this;
    }
    inline bool operator>=(const GalileoAssistance& _rhs) const {
      return !(*this < _rhs);
    }
    inline bool operator<=(const GalileoAssistance& _rhs) const {
      return !(_rhs < *this);
    }

    static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
    inline std::string toString() const {
      std::ostringstream _aidl_os;
      _aidl_os << "GalileoAssistance{";
      _aidl_os << "almanac: " << ::android::internal::ToString(almanac);
      _aidl_os << ", ionosphericModel: " << ::android::internal::ToString(ionosphericModel);
      _aidl_os << ", utcModel: " << ::android::internal::ToString(utcModel);
      _aidl_os << ", leapSecondsModel: " << ::android::internal::ToString(leapSecondsModel);
      _aidl_os << ", timeModels: " << ::android::internal::ToString(timeModels);
      _aidl_os << ", satelliteEphemeris: " << ::android::internal::ToString(satelliteEphemeris);
      _aidl_os << ", realTimeIntegrityModels: " << ::android::internal::ToString(realTimeIntegrityModels);
      _aidl_os << ", satelliteCorrections: " << ::android::internal::ToString(satelliteCorrections);
      _aidl_os << ", auxiliaryInformation: " << ::android::internal::ToString(auxiliaryInformation);
      _aidl_os << ", auxiliaryInformations: " << ::android::internal::ToString(auxiliaryInformations);
      _aidl_os << "}";
      return _aidl_os.str();
    }
  };
  #pragma clang diagnostic pop
  #pragma clang diagnostic push
  #pragma clang diagnostic ignored "-Wdeprecated-declarations"
  class GlonassAssistance {
  public:
    typedef std::false_type fixed_size;
    static const char* descriptor;

    std::optional<::aidl::android::hardware::gnss::gnss_assistance::GlonassAlmanac> almanac;
    std::optional<::aidl::android::hardware::gnss::gnss_assistance::UtcModel> utcModel;
    std::vector<::aidl::android::hardware::gnss::gnss_assistance::TimeModel> timeModels;
    std::vector<::aidl::android::hardware::gnss::gnss_assistance::GlonassSatelliteEphemeris> satelliteEphemeris;
    std::vector<::aidl::android::hardware::gnss::gnss_assistance::GnssAssistance::GnssSatelliteCorrections> satelliteCorrections;
    ::aidl::android::hardware::gnss::gnss_assistance::AuxiliaryInformation __attribute__((deprecated("use auxiliaryInformations"))) auxiliaryInformation;
    std::vector<::aidl::android::hardware::gnss::gnss_assistance::RealTimeIntegrityModel> realTimeIntegrityModels = {};
    std::vector<::aidl::android::hardware::gnss::gnss_assistance::AuxiliaryInformation> auxiliaryInformations = {};

    binder_status_t readFromParcel(const AParcel* parcel);
    binder_status_t writeToParcel(AParcel* parcel) const;

    inline bool operator==(const GlonassAssistance& _rhs) const {
      return std::tie(almanac, utcModel, timeModels, satelliteEphemeris, satelliteCorrections, auxiliaryInformation, realTimeIntegrityModels, auxiliaryInformations) == std::tie(_rhs.almanac, _rhs.utcModel, _rhs.timeModels, _rhs.satelliteEphemeris, _rhs.satelliteCorrections, _rhs.auxiliaryInformation, _rhs.realTimeIntegrityModels, _rhs.auxiliaryInformations);
    }
    inline bool operator<(const GlonassAssistance& _rhs) const {
      return std::tie(almanac, utcModel, timeModels, satelliteEphemeris, satelliteCorrections, auxiliaryInformation, realTimeIntegrityModels, auxiliaryInformations) < std::tie(_rhs.almanac, _rhs.utcModel, _rhs.timeModels, _rhs.satelliteEphemeris, _rhs.satelliteCorrections, _rhs.auxiliaryInformation, _rhs.realTimeIntegrityModels, _rhs.auxiliaryInformations);
    }
    inline bool operator!=(const GlonassAssistance& _rhs) const {
      return !(*this == _rhs);
    }
    inline bool operator>(const GlonassAssistance& _rhs) const {
      return _rhs < *this;
    }
    inline bool operator>=(const GlonassAssistance& _rhs) const {
      return !(*this < _rhs);
    }
    inline bool operator<=(const GlonassAssistance& _rhs) const {
      return !(_rhs < *this);
    }

    static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
    inline std::string toString() const {
      std::ostringstream _aidl_os;
      _aidl_os << "GlonassAssistance{";
      _aidl_os << "almanac: " << ::android::internal::ToString(almanac);
      _aidl_os << ", utcModel: " << ::android::internal::ToString(utcModel);
      _aidl_os << ", timeModels: " << ::android::internal::ToString(timeModels);
      _aidl_os << ", satelliteEphemeris: " << ::android::internal::ToString(satelliteEphemeris);
      _aidl_os << ", satelliteCorrections: " << ::android::internal::ToString(satelliteCorrections);
      _aidl_os << ", auxiliaryInformation: " << ::android::internal::ToString(auxiliaryInformation);
      _aidl_os << ", realTimeIntegrityModels: " << ::android::internal::ToString(realTimeIntegrityModels);
      _aidl_os << ", auxiliaryInformations: " << ::android::internal::ToString(auxiliaryInformations);
      _aidl_os << "}";
      return _aidl_os.str();
    }
  };
  #pragma clang diagnostic pop
  #pragma clang diagnostic push
  #pragma clang diagnostic ignored "-Wdeprecated-declarations"
  class QzssAssistance {
  public:
    typedef std::false_type fixed_size;
    static const char* descriptor;

    std::optional<::aidl::android::hardware::gnss::gnss_assistance::GnssAlmanac> almanac;
    std::optional<::aidl::android::hardware::gnss::gnss_assistance::KlobucharIonosphericModel> ionosphericModel;
    std::optional<::aidl::android::hardware::gnss::gnss_assistance::UtcModel> utcModel;
    std::optional<::aidl::android::hardware::gnss::gnss_assistance::LeapSecondsModel> leapSecondsModel;
    std::vector<::aidl::android::hardware::gnss::gnss_assistance::TimeModel> timeModels;
    std::vector<::aidl::android::hardware::gnss::gnss_assistance::QzssSatelliteEphemeris> satelliteEphemeris;
    std::vector<::aidl::android::hardware::gnss::gnss_assistance::RealTimeIntegrityModel> realTimeIntegrityModels;
    std::vector<::aidl::android::hardware::gnss::gnss_assistance::GnssAssistance::GnssSatelliteCorrections> satelliteCorrections;
    ::aidl::android::hardware::gnss::gnss_assistance::AuxiliaryInformation __attribute__((deprecated("use auxiliaryInformations"))) auxiliaryInformation;
    std::vector<::aidl::android::hardware::gnss::gnss_assistance::AuxiliaryInformation> auxiliaryInformations = {};

    binder_status_t readFromParcel(const AParcel* parcel);
    binder_status_t writeToParcel(AParcel* parcel) const;

    inline bool operator==(const QzssAssistance& _rhs) const {
      return std::tie(almanac, ionosphericModel, utcModel, leapSecondsModel, timeModels, satelliteEphemeris, realTimeIntegrityModels, satelliteCorrections, auxiliaryInformation, auxiliaryInformations) == std::tie(_rhs.almanac, _rhs.ionosphericModel, _rhs.utcModel, _rhs.leapSecondsModel, _rhs.timeModels, _rhs.satelliteEphemeris, _rhs.realTimeIntegrityModels, _rhs.satelliteCorrections, _rhs.auxiliaryInformation, _rhs.auxiliaryInformations);
    }
    inline bool operator<(const QzssAssistance& _rhs) const {
      return std::tie(almanac, ionosphericModel, utcModel, leapSecondsModel, timeModels, satelliteEphemeris, realTimeIntegrityModels, satelliteCorrections, auxiliaryInformation, auxiliaryInformations) < std::tie(_rhs.almanac, _rhs.ionosphericModel, _rhs.utcModel, _rhs.leapSecondsModel, _rhs.timeModels, _rhs.satelliteEphemeris, _rhs.realTimeIntegrityModels, _rhs.satelliteCorrections, _rhs.auxiliaryInformation, _rhs.auxiliaryInformations);
    }
    inline bool operator!=(const QzssAssistance& _rhs) const {
      return !(*this == _rhs);
    }
    inline bool operator>(const QzssAssistance& _rhs) const {
      return _rhs < *this;
    }
    inline bool operator>=(const QzssAssistance& _rhs) const {
      return !(*this < _rhs);
    }
    inline bool operator<=(const QzssAssistance& _rhs) const {
      return !(_rhs < *this);
    }

    static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
    inline std::string toString() const {
      std::ostringstream _aidl_os;
      _aidl_os << "QzssAssistance{";
      _aidl_os << "almanac: " << ::android::internal::ToString(almanac);
      _aidl_os << ", ionosphericModel: " << ::android::internal::ToString(ionosphericModel);
      _aidl_os << ", utcModel: " << ::android::internal::ToString(utcModel);
      _aidl_os << ", leapSecondsModel: " << ::android::internal::ToString(leapSecondsModel);
      _aidl_os << ", timeModels: " << ::android::internal::ToString(timeModels);
      _aidl_os << ", satelliteEphemeris: " << ::android::internal::ToString(satelliteEphemeris);
      _aidl_os << ", realTimeIntegrityModels: " << ::android::internal::ToString(realTimeIntegrityModels);
      _aidl_os << ", satelliteCorrections: " << ::android::internal::ToString(satelliteCorrections);
      _aidl_os << ", auxiliaryInformation: " << ::android::internal::ToString(auxiliaryInformation);
      _aidl_os << ", auxiliaryInformations: " << ::android::internal::ToString(auxiliaryInformations);
      _aidl_os << "}";
      return _aidl_os.str();
    }
  };
  #pragma clang diagnostic pop
  #pragma clang diagnostic push
  #pragma clang diagnostic ignored "-Wdeprecated-declarations"
  class BeidouAssistance {
  public:
    typedef std::false_type fixed_size;
    static const char* descriptor;

    std::optional<::aidl::android::hardware::gnss::gnss_assistance::GnssAlmanac> almanac;
    std::optional<::aidl::android::hardware::gnss::gnss_assistance::KlobucharIonosphericModel> ionosphericModel;
    std::optional<::aidl::android::hardware::gnss::gnss_assistance::UtcModel> utcModel;
    std::optional<::aidl::android::hardware::gnss::gnss_assistance::LeapSecondsModel> leapSecondsModel;
    std::vector<::aidl::android::hardware::gnss::gnss_assistance::TimeModel> timeModels;
    std::vector<::aidl::android::hardware::gnss::gnss_assistance::BeidouSatelliteEphemeris> satelliteEphemeris;
    std::vector<::aidl::android::hardware::gnss::gnss_assistance::RealTimeIntegrityModel> realTimeIntegrityModels;
    std::vector<::aidl::android::hardware::gnss::gnss_assistance::GnssAssistance::GnssSatelliteCorrections> satelliteCorrections;
    ::aidl::android::hardware::gnss::gnss_assistance::AuxiliaryInformation __attribute__((deprecated("use auxiliaryInformations"))) auxiliaryInformation;
    std::vector<::aidl::android::hardware::gnss::gnss_assistance::AuxiliaryInformation> auxiliaryInformations = {};

    binder_status_t readFromParcel(const AParcel* parcel);
    binder_status_t writeToParcel(AParcel* parcel) const;

    inline bool operator==(const BeidouAssistance& _rhs) const {
      return std::tie(almanac, ionosphericModel, utcModel, leapSecondsModel, timeModels, satelliteEphemeris, realTimeIntegrityModels, satelliteCorrections, auxiliaryInformation, auxiliaryInformations) == std::tie(_rhs.almanac, _rhs.ionosphericModel, _rhs.utcModel, _rhs.leapSecondsModel, _rhs.timeModels, _rhs.satelliteEphemeris, _rhs.realTimeIntegrityModels, _rhs.satelliteCorrections, _rhs.auxiliaryInformation, _rhs.auxiliaryInformations);
    }
    inline bool operator<(const BeidouAssistance& _rhs) const {
      return std::tie(almanac, ionosphericModel, utcModel, leapSecondsModel, timeModels, satelliteEphemeris, realTimeIntegrityModels, satelliteCorrections, auxiliaryInformation, auxiliaryInformations) < std::tie(_rhs.almanac, _rhs.ionosphericModel, _rhs.utcModel, _rhs.leapSecondsModel, _rhs.timeModels, _rhs.satelliteEphemeris, _rhs.realTimeIntegrityModels, _rhs.satelliteCorrections, _rhs.auxiliaryInformation, _rhs.auxiliaryInformations);
    }
    inline bool operator!=(const BeidouAssistance& _rhs) const {
      return !(*this == _rhs);
    }
    inline bool operator>(const BeidouAssistance& _rhs) const {
      return _rhs < *this;
    }
    inline bool operator>=(const BeidouAssistance& _rhs) const {
      return !(*this < _rhs);
    }
    inline bool operator<=(const BeidouAssistance& _rhs) const {
      return !(_rhs < *this);
    }

    static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
    inline std::string toString() const {
      std::ostringstream _aidl_os;
      _aidl_os << "BeidouAssistance{";
      _aidl_os << "almanac: " << ::android::internal::ToString(almanac);
      _aidl_os << ", ionosphericModel: " << ::android::internal::ToString(ionosphericModel);
      _aidl_os << ", utcModel: " << ::android::internal::ToString(utcModel);
      _aidl_os << ", leapSecondsModel: " << ::android::internal::ToString(leapSecondsModel);
      _aidl_os << ", timeModels: " << ::android::internal::ToString(timeModels);
      _aidl_os << ", satelliteEphemeris: " << ::android::internal::ToString(satelliteEphemeris);
      _aidl_os << ", realTimeIntegrityModels: " << ::android::internal::ToString(realTimeIntegrityModels);
      _aidl_os << ", satelliteCorrections: " << ::android::internal::ToString(satelliteCorrections);
      _aidl_os << ", auxiliaryInformation: " << ::android::internal::ToString(auxiliaryInformation);
      _aidl_os << ", auxiliaryInformations: " << ::android::internal::ToString(auxiliaryInformations);
      _aidl_os << "}";
      return _aidl_os.str();
    }
  };
  #pragma clang diagnostic pop
  std::optional<::aidl::android::hardware::gnss::gnss_assistance::GnssAssistance::GpsAssistance> gpsAssistance;
  std::optional<::aidl::android::hardware::gnss::gnss_assistance::GnssAssistance::GlonassAssistance> glonassAssistance;
  std::optional<::aidl::android::hardware::gnss::gnss_assistance::GnssAssistance::GalileoAssistance> galileoAssistance;
  std::optional<::aidl::android::hardware::gnss::gnss_assistance::GnssAssistance::BeidouAssistance> beidouAssistance;
  std::optional<::aidl::android::hardware::gnss::gnss_assistance::GnssAssistance::QzssAssistance> qzssAssistance;
  std::optional<::aidl::android::hardware::gnss::gnss_assistance::IonexAssistance> ionexAssistance;

  binder_status_t readFromParcel(const AParcel* parcel);
  binder_status_t writeToParcel(AParcel* parcel) const;

  inline bool operator==(const GnssAssistance& _rhs) const {
    return std::tie(gpsAssistance, glonassAssistance, galileoAssistance, beidouAssistance, qzssAssistance, ionexAssistance) == std::tie(_rhs.gpsAssistance, _rhs.glonassAssistance, _rhs.galileoAssistance, _rhs.beidouAssistance, _rhs.qzssAssistance, _rhs.ionexAssistance);
  }
  inline bool operator<(const GnssAssistance& _rhs) const {
    return std::tie(gpsAssistance, glonassAssistance, galileoAssistance, beidouAssistance, qzssAssistance, ionexAssistance) < std::tie(_rhs.gpsAssistance, _rhs.glonassAssistance, _rhs.galileoAssistance, _rhs.beidouAssistance, _rhs.qzssAssistance, _rhs.ionexAssistance);
  }
  inline bool operator!=(const GnssAssistance& _rhs) const {
    return !(*this == _rhs);
  }
  inline bool operator>(const GnssAssistance& _rhs) const {
    return _rhs < *this;
  }
  inline bool operator>=(const GnssAssistance& _rhs) const {
    return !(*this < _rhs);
  }
  inline bool operator<=(const GnssAssistance& _rhs) const {
    return !(_rhs < *this);
  }

  static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
  inline std::string toString() const {
    std::ostringstream _aidl_os;
    _aidl_os << "GnssAssistance{";
    _aidl_os << "gpsAssistance: " << ::android::internal::ToString(gpsAssistance);
    _aidl_os << ", glonassAssistance: " << ::android::internal::ToString(glonassAssistance);
    _aidl_os << ", galileoAssistance: " << ::android::internal::ToString(galileoAssistance);
    _aidl_os << ", beidouAssistance: " << ::android::internal::ToString(beidouAssistance);
    _aidl_os << ", qzssAssistance: " << ::android::internal::ToString(qzssAssistance);
    _aidl_os << ", ionexAssistance: " << ::android::internal::ToString(ionexAssistance);
    _aidl_os << "}";
    return _aidl_os.str();
  }
};
}  // namespace gnss_assistance
}  // namespace gnss
}  // namespace hardware
}  // namespace android
}  // namespace aidl
