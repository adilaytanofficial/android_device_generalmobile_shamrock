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
#include <aidl/android/hardware/gnss/ElapsedRealtime.h>
#include <aidl/android/hardware/gnss/GnssConstellationType.h>
#include <aidl/android/hardware/gnss/GnssLocation.h>
#include <aidl/android/hardware/gnss/GnssSignalType.h>
#include <aidl/android/hardware/gnss/IGnssCallback.h>
#ifdef BINDER_STABILITY_SUPPORT
#include <android/binder_stability.h>
#endif  // BINDER_STABILITY_SUPPORT

namespace aidl::android::hardware::gnss {
class ElapsedRealtime;
class GnssLocation;
class GnssSignalType;
}  // namespace aidl::android::hardware::gnss
namespace aidl {
namespace android {
namespace hardware {
namespace gnss {
class IGnssCallbackDelegator;

class IGnssCallback : public ::ndk::ICInterface {
public:
  typedef IGnssCallbackDelegator DefaultDelegator;
  static const char* descriptor;
  IGnssCallback();
  virtual ~IGnssCallback();

  enum class GnssStatusValue : int32_t {
    NONE = 0,
    SESSION_BEGIN = 1,
    SESSION_END = 2,
    ENGINE_ON = 3,
    ENGINE_OFF = 4,
  };

  enum class GnssSvFlags : int32_t {
    NONE = 0,
    HAS_EPHEMERIS_DATA = 1,
    HAS_ALMANAC_DATA = 2,
    USED_IN_FIX = 4,
    HAS_CARRIER_FREQUENCY = 8,
  };

  #pragma clang diagnostic push
  #pragma clang diagnostic ignored "-Wdeprecated-declarations"
  class GnssSvInfo {
  public:
    typedef std::false_type fixed_size;
    static const char* descriptor;

    int32_t svid = 0;
    ::aidl::android::hardware::gnss::GnssConstellationType __attribute__((deprecated("use signalType"))) constellation = ::aidl::android::hardware::gnss::GnssConstellationType(0);
    float cN0Dbhz = 0.000000f;
    float basebandCN0DbHz = 0.000000f;
    float elevationDegrees = 0.000000f;
    float azimuthDegrees = 0.000000f;
    int64_t __attribute__((deprecated("use signalType"))) carrierFrequencyHz = 0L;
    int32_t svFlag = 0;
    std::optional<::aidl::android::hardware::gnss::GnssSignalType> signalType;
    std::optional<::aidl::android::hardware::gnss::ElapsedRealtime> elapsedRealtime;

    binder_status_t readFromParcel(const AParcel* parcel);
    binder_status_t writeToParcel(AParcel* parcel) const;

    inline bool operator==(const GnssSvInfo& _rhs) const {
      return std::tie(svid, constellation, cN0Dbhz, basebandCN0DbHz, elevationDegrees, azimuthDegrees, carrierFrequencyHz, svFlag, signalType, elapsedRealtime) == std::tie(_rhs.svid, _rhs.constellation, _rhs.cN0Dbhz, _rhs.basebandCN0DbHz, _rhs.elevationDegrees, _rhs.azimuthDegrees, _rhs.carrierFrequencyHz, _rhs.svFlag, _rhs.signalType, _rhs.elapsedRealtime);
    }
    inline bool operator<(const GnssSvInfo& _rhs) const {
      return std::tie(svid, constellation, cN0Dbhz, basebandCN0DbHz, elevationDegrees, azimuthDegrees, carrierFrequencyHz, svFlag, signalType, elapsedRealtime) < std::tie(_rhs.svid, _rhs.constellation, _rhs.cN0Dbhz, _rhs.basebandCN0DbHz, _rhs.elevationDegrees, _rhs.azimuthDegrees, _rhs.carrierFrequencyHz, _rhs.svFlag, _rhs.signalType, _rhs.elapsedRealtime);
    }
    inline bool operator!=(const GnssSvInfo& _rhs) const {
      return !(*this == _rhs);
    }
    inline bool operator>(const GnssSvInfo& _rhs) const {
      return _rhs < *this;
    }
    inline bool operator>=(const GnssSvInfo& _rhs) const {
      return !(*this < _rhs);
    }
    inline bool operator<=(const GnssSvInfo& _rhs) const {
      return !(_rhs < *this);
    }

    static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
    inline std::string toString() const {
      std::ostringstream _aidl_os;
      _aidl_os << "GnssSvInfo{";
      _aidl_os << "svid: " << ::android::internal::ToString(svid);
      _aidl_os << ", constellation: " << ::android::internal::ToString(constellation);
      _aidl_os << ", cN0Dbhz: " << ::android::internal::ToString(cN0Dbhz);
      _aidl_os << ", basebandCN0DbHz: " << ::android::internal::ToString(basebandCN0DbHz);
      _aidl_os << ", elevationDegrees: " << ::android::internal::ToString(elevationDegrees);
      _aidl_os << ", azimuthDegrees: " << ::android::internal::ToString(azimuthDegrees);
      _aidl_os << ", carrierFrequencyHz: " << ::android::internal::ToString(carrierFrequencyHz);
      _aidl_os << ", svFlag: " << ::android::internal::ToString(svFlag);
      _aidl_os << ", signalType: " << ::android::internal::ToString(signalType);
      _aidl_os << ", elapsedRealtime: " << ::android::internal::ToString(elapsedRealtime);
      _aidl_os << "}";
      return _aidl_os.str();
    }
  };
  #pragma clang diagnostic pop
  class GnssSystemInfo {
  public:
    typedef std::false_type fixed_size;
    static const char* descriptor;

    int32_t yearOfHw = 0;
    std::string name;

    binder_status_t readFromParcel(const AParcel* parcel);
    binder_status_t writeToParcel(AParcel* parcel) const;

    inline bool operator==(const GnssSystemInfo& _rhs) const {
      return std::tie(yearOfHw, name) == std::tie(_rhs.yearOfHw, _rhs.name);
    }
    inline bool operator<(const GnssSystemInfo& _rhs) const {
      return std::tie(yearOfHw, name) < std::tie(_rhs.yearOfHw, _rhs.name);
    }
    inline bool operator!=(const GnssSystemInfo& _rhs) const {
      return !(*this == _rhs);
    }
    inline bool operator>(const GnssSystemInfo& _rhs) const {
      return _rhs < *this;
    }
    inline bool operator>=(const GnssSystemInfo& _rhs) const {
      return !(*this < _rhs);
    }
    inline bool operator<=(const GnssSystemInfo& _rhs) const {
      return !(_rhs < *this);
    }

    static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
    inline std::string toString() const {
      std::ostringstream _aidl_os;
      _aidl_os << "GnssSystemInfo{";
      _aidl_os << "yearOfHw: " << ::android::internal::ToString(yearOfHw);
      _aidl_os << ", name: " << ::android::internal::ToString(name);
      _aidl_os << "}";
      return _aidl_os.str();
    }
  };
  enum : int32_t { CAPABILITY_SCHEDULING = 1 };
  enum : int32_t { CAPABILITY_MSB = 2 };
  enum : int32_t { CAPABILITY_MSA = 4 };
  enum : int32_t { CAPABILITY_SINGLE_SHOT = 8 };
  enum : int32_t { CAPABILITY_ON_DEMAND_TIME = 16 };
  enum : int32_t { CAPABILITY_GEOFENCING = 32 };
  enum : int32_t { CAPABILITY_MEASUREMENTS = 64 };
  enum : int32_t { CAPABILITY_NAV_MESSAGES = 128 };
  enum : int32_t { CAPABILITY_LOW_POWER_MODE = 256 };
  enum : int32_t { CAPABILITY_SATELLITE_BLOCKLIST = 512 };
  enum : int32_t { CAPABILITY_MEASUREMENT_CORRECTIONS = 1024 };
  enum : int32_t { CAPABILITY_ANTENNA_INFO = 2048 };
  enum : int32_t { CAPABILITY_CORRELATION_VECTOR = 4096 };
  enum : int32_t { CAPABILITY_SATELLITE_PVT = 8192 };
  enum : int32_t { CAPABILITY_MEASUREMENT_CORRECTIONS_FOR_DRIVING = 16384 };
  enum : int32_t { CAPABILITY_ACCUMULATED_DELTA_RANGE = 32768 };
  enum : int32_t { CAPABILITY_ENGINE_RESTART_AFTER_POWER_MODE_CHANGE = 65536 };
  static inline const int32_t version = 7;
  static constexpr uint32_t TRANSACTION_gnssSetCapabilitiesCb = FIRST_CALL_TRANSACTION + 0;
  static constexpr uint32_t TRANSACTION_gnssStatusCb = FIRST_CALL_TRANSACTION + 1;
  static constexpr uint32_t TRANSACTION_gnssSvStatusCb = FIRST_CALL_TRANSACTION + 2;
  static constexpr uint32_t TRANSACTION_gnssLocationCb = FIRST_CALL_TRANSACTION + 3;
  static constexpr uint32_t TRANSACTION_gnssNmeaCb = FIRST_CALL_TRANSACTION + 4;
  static constexpr uint32_t TRANSACTION_gnssAcquireWakelockCb = FIRST_CALL_TRANSACTION + 5;
  static constexpr uint32_t TRANSACTION_gnssReleaseWakelockCb = FIRST_CALL_TRANSACTION + 6;
  static constexpr uint32_t TRANSACTION_gnssSetSystemInfoCb = FIRST_CALL_TRANSACTION + 7;
  static constexpr uint32_t TRANSACTION_gnssRequestTimeCb = FIRST_CALL_TRANSACTION + 8;
  static constexpr uint32_t TRANSACTION_gnssRequestLocationCb = FIRST_CALL_TRANSACTION + 9;
  static constexpr uint32_t TRANSACTION_gnssSetSignalTypeCapabilitiesCb = FIRST_CALL_TRANSACTION + 10;

  static std::shared_ptr<IGnssCallback> fromBinder(const ::ndk::SpAIBinder& binder);
  static binder_status_t writeToParcel(AParcel* parcel, const std::shared_ptr<IGnssCallback>& instance);
  static binder_status_t readFromParcel(const AParcel* parcel, std::shared_ptr<IGnssCallback>* instance);
  static bool setDefaultImpl(const std::shared_ptr<IGnssCallback>& impl);
  static const std::shared_ptr<IGnssCallback>& getDefaultImpl();
  virtual ::ndk::ScopedAStatus gnssSetCapabilitiesCb(int32_t in_capabilities) = 0;
  virtual ::ndk::ScopedAStatus gnssStatusCb(::aidl::android::hardware::gnss::IGnssCallback::GnssStatusValue in_status) = 0;
  virtual ::ndk::ScopedAStatus gnssSvStatusCb(const std::vector<::aidl::android::hardware::gnss::IGnssCallback::GnssSvInfo>& in_svInfoList) = 0;
  virtual ::ndk::ScopedAStatus gnssLocationCb(const ::aidl::android::hardware::gnss::GnssLocation& in_location) = 0;
  virtual ::ndk::ScopedAStatus gnssNmeaCb(int64_t in_timestamp, const std::string& in_nmea) = 0;
  virtual ::ndk::ScopedAStatus gnssAcquireWakelockCb() = 0;
  virtual ::ndk::ScopedAStatus gnssReleaseWakelockCb() = 0;
  virtual ::ndk::ScopedAStatus gnssSetSystemInfoCb(const ::aidl::android::hardware::gnss::IGnssCallback::GnssSystemInfo& in_info) = 0;
  virtual ::ndk::ScopedAStatus gnssRequestTimeCb() = 0;
  virtual ::ndk::ScopedAStatus gnssRequestLocationCb(bool in_independentFromGnss, bool in_isUserEmergency) = 0;
  virtual ::ndk::ScopedAStatus gnssSetSignalTypeCapabilitiesCb(const std::vector<::aidl::android::hardware::gnss::GnssSignalType>& in_gnssSignalTypes) = 0;
  virtual ::ndk::ScopedAStatus getInterfaceVersion(int32_t* _aidl_return) = 0;
private:
  static std::shared_ptr<IGnssCallback> default_impl;
};
class IGnssCallbackDefault : public IGnssCallback {
public:
  ::ndk::ScopedAStatus gnssSetCapabilitiesCb(int32_t in_capabilities) override;
  ::ndk::ScopedAStatus gnssStatusCb(::aidl::android::hardware::gnss::IGnssCallback::GnssStatusValue in_status) override;
  ::ndk::ScopedAStatus gnssSvStatusCb(const std::vector<::aidl::android::hardware::gnss::IGnssCallback::GnssSvInfo>& in_svInfoList) override;
  ::ndk::ScopedAStatus gnssLocationCb(const ::aidl::android::hardware::gnss::GnssLocation& in_location) override;
  ::ndk::ScopedAStatus gnssNmeaCb(int64_t in_timestamp, const std::string& in_nmea) override;
  ::ndk::ScopedAStatus gnssAcquireWakelockCb() override;
  ::ndk::ScopedAStatus gnssReleaseWakelockCb() override;
  ::ndk::ScopedAStatus gnssSetSystemInfoCb(const ::aidl::android::hardware::gnss::IGnssCallback::GnssSystemInfo& in_info) override;
  ::ndk::ScopedAStatus gnssRequestTimeCb() override;
  ::ndk::ScopedAStatus gnssRequestLocationCb(bool in_independentFromGnss, bool in_isUserEmergency) override;
  ::ndk::ScopedAStatus gnssSetSignalTypeCapabilitiesCb(const std::vector<::aidl::android::hardware::gnss::GnssSignalType>& in_gnssSignalTypes) override;
  ::ndk::ScopedAStatus getInterfaceVersion(int32_t* _aidl_return) override;
  ::ndk::SpAIBinder asBinder() override;
  bool isRemote() override;
};
}  // namespace gnss
}  // namespace hardware
}  // namespace android
}  // namespace aidl
namespace aidl {
namespace android {
namespace hardware {
namespace gnss {
[[nodiscard]] static inline std::string toString(IGnssCallback::GnssStatusValue val) {
  switch(val) {
  case IGnssCallback::GnssStatusValue::NONE:
    return "NONE";
  case IGnssCallback::GnssStatusValue::SESSION_BEGIN:
    return "SESSION_BEGIN";
  case IGnssCallback::GnssStatusValue::SESSION_END:
    return "SESSION_END";
  case IGnssCallback::GnssStatusValue::ENGINE_ON:
    return "ENGINE_ON";
  case IGnssCallback::GnssStatusValue::ENGINE_OFF:
    return "ENGINE_OFF";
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
constexpr inline std::array<aidl::android::hardware::gnss::IGnssCallback::GnssStatusValue, 5> enum_values<aidl::android::hardware::gnss::IGnssCallback::GnssStatusValue> = {
  aidl::android::hardware::gnss::IGnssCallback::GnssStatusValue::NONE,
  aidl::android::hardware::gnss::IGnssCallback::GnssStatusValue::SESSION_BEGIN,
  aidl::android::hardware::gnss::IGnssCallback::GnssStatusValue::SESSION_END,
  aidl::android::hardware::gnss::IGnssCallback::GnssStatusValue::ENGINE_ON,
  aidl::android::hardware::gnss::IGnssCallback::GnssStatusValue::ENGINE_OFF,
};
#pragma clang diagnostic pop
}  // namespace internal
}  // namespace ndk
namespace aidl {
namespace android {
namespace hardware {
namespace gnss {
[[nodiscard]] static inline std::string toString(IGnssCallback::GnssSvFlags val) {
  switch(val) {
  case IGnssCallback::GnssSvFlags::NONE:
    return "NONE";
  case IGnssCallback::GnssSvFlags::HAS_EPHEMERIS_DATA:
    return "HAS_EPHEMERIS_DATA";
  case IGnssCallback::GnssSvFlags::HAS_ALMANAC_DATA:
    return "HAS_ALMANAC_DATA";
  case IGnssCallback::GnssSvFlags::USED_IN_FIX:
    return "USED_IN_FIX";
  case IGnssCallback::GnssSvFlags::HAS_CARRIER_FREQUENCY:
    return "HAS_CARRIER_FREQUENCY";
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
constexpr inline std::array<aidl::android::hardware::gnss::IGnssCallback::GnssSvFlags, 5> enum_values<aidl::android::hardware::gnss::IGnssCallback::GnssSvFlags> = {
  aidl::android::hardware::gnss::IGnssCallback::GnssSvFlags::NONE,
  aidl::android::hardware::gnss::IGnssCallback::GnssSvFlags::HAS_EPHEMERIS_DATA,
  aidl::android::hardware::gnss::IGnssCallback::GnssSvFlags::HAS_ALMANAC_DATA,
  aidl::android::hardware::gnss::IGnssCallback::GnssSvFlags::USED_IN_FIX,
  aidl::android::hardware::gnss::IGnssCallback::GnssSvFlags::HAS_CARRIER_FREQUENCY,
};
#pragma clang diagnostic pop
}  // namespace internal
}  // namespace ndk
