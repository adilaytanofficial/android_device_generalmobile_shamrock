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
#include <aidl/android/hardware/gnss/IAGnssRil.h>
#include <aidl/android/hardware/gnss/IAGnssRilCallback.h>
#ifdef BINDER_STABILITY_SUPPORT
#include <android/binder_stability.h>
#endif  // BINDER_STABILITY_SUPPORT

namespace aidl::android::hardware::gnss {
class IAGnssRilCallback;
}  // namespace aidl::android::hardware::gnss
namespace aidl {
namespace android {
namespace hardware {
namespace gnss {
class IAGnssRilDelegator;

class IAGnssRil : public ::ndk::ICInterface {
public:
  typedef IAGnssRilDelegator DefaultDelegator;
  static const char* descriptor;
  IAGnssRil();
  virtual ~IAGnssRil();

  enum class AGnssRefLocationType : int32_t {
    GSM_CELLID = 1,
    UMTS_CELLID = 2,
    LTE_CELLID = 4,
    NR_CELLID = 8,
  };

  enum class SetIdType : int32_t {
    NONE = 0,
    IMSI = 1,
    MSISDM = 2,
  };

  class AGnssRefLocationCellID {
  public:
    typedef std::false_type fixed_size;
    static const char* descriptor;

    ::aidl::android::hardware::gnss::IAGnssRil::AGnssRefLocationType type = ::aidl::android::hardware::gnss::IAGnssRil::AGnssRefLocationType(0);
    int32_t mcc = 0;
    int32_t mnc = 0;
    int32_t lac = 0;
    int64_t cid = 0L;
    int32_t tac = 0;
    int32_t pcid = 0;
    int32_t arfcn = 0;

    binder_status_t readFromParcel(const AParcel* parcel);
    binder_status_t writeToParcel(AParcel* parcel) const;

    inline bool operator==(const AGnssRefLocationCellID& _rhs) const {
      return std::tie(type, mcc, mnc, lac, cid, tac, pcid, arfcn) == std::tie(_rhs.type, _rhs.mcc, _rhs.mnc, _rhs.lac, _rhs.cid, _rhs.tac, _rhs.pcid, _rhs.arfcn);
    }
    inline bool operator<(const AGnssRefLocationCellID& _rhs) const {
      return std::tie(type, mcc, mnc, lac, cid, tac, pcid, arfcn) < std::tie(_rhs.type, _rhs.mcc, _rhs.mnc, _rhs.lac, _rhs.cid, _rhs.tac, _rhs.pcid, _rhs.arfcn);
    }
    inline bool operator!=(const AGnssRefLocationCellID& _rhs) const {
      return !(*this == _rhs);
    }
    inline bool operator>(const AGnssRefLocationCellID& _rhs) const {
      return _rhs < *this;
    }
    inline bool operator>=(const AGnssRefLocationCellID& _rhs) const {
      return !(*this < _rhs);
    }
    inline bool operator<=(const AGnssRefLocationCellID& _rhs) const {
      return !(_rhs < *this);
    }

    static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
    inline std::string toString() const {
      std::ostringstream _aidl_os;
      _aidl_os << "AGnssRefLocationCellID{";
      _aidl_os << "type: " << ::android::internal::ToString(type);
      _aidl_os << ", mcc: " << ::android::internal::ToString(mcc);
      _aidl_os << ", mnc: " << ::android::internal::ToString(mnc);
      _aidl_os << ", lac: " << ::android::internal::ToString(lac);
      _aidl_os << ", cid: " << ::android::internal::ToString(cid);
      _aidl_os << ", tac: " << ::android::internal::ToString(tac);
      _aidl_os << ", pcid: " << ::android::internal::ToString(pcid);
      _aidl_os << ", arfcn: " << ::android::internal::ToString(arfcn);
      _aidl_os << "}";
      return _aidl_os.str();
    }
  };
  class AGnssRefLocation {
  public:
    typedef std::false_type fixed_size;
    static const char* descriptor;

    ::aidl::android::hardware::gnss::IAGnssRil::AGnssRefLocationType type = ::aidl::android::hardware::gnss::IAGnssRil::AGnssRefLocationType(0);
    ::aidl::android::hardware::gnss::IAGnssRil::AGnssRefLocationCellID cellID;

    binder_status_t readFromParcel(const AParcel* parcel);
    binder_status_t writeToParcel(AParcel* parcel) const;

    inline bool operator==(const AGnssRefLocation& _rhs) const {
      return std::tie(type, cellID) == std::tie(_rhs.type, _rhs.cellID);
    }
    inline bool operator<(const AGnssRefLocation& _rhs) const {
      return std::tie(type, cellID) < std::tie(_rhs.type, _rhs.cellID);
    }
    inline bool operator!=(const AGnssRefLocation& _rhs) const {
      return !(*this == _rhs);
    }
    inline bool operator>(const AGnssRefLocation& _rhs) const {
      return _rhs < *this;
    }
    inline bool operator>=(const AGnssRefLocation& _rhs) const {
      return !(*this < _rhs);
    }
    inline bool operator<=(const AGnssRefLocation& _rhs) const {
      return !(_rhs < *this);
    }

    static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
    inline std::string toString() const {
      std::ostringstream _aidl_os;
      _aidl_os << "AGnssRefLocation{";
      _aidl_os << "type: " << ::android::internal::ToString(type);
      _aidl_os << ", cellID: " << ::android::internal::ToString(cellID);
      _aidl_os << "}";
      return _aidl_os.str();
    }
  };
  class NetworkAttributes {
  public:
    typedef std::false_type fixed_size;
    static const char* descriptor;

    int64_t networkHandle = 0L;
    bool isConnected = false;
    int32_t capabilities = 0;
    std::string apn;

    binder_status_t readFromParcel(const AParcel* parcel);
    binder_status_t writeToParcel(AParcel* parcel) const;

    inline bool operator==(const NetworkAttributes& _rhs) const {
      return std::tie(networkHandle, isConnected, capabilities, apn) == std::tie(_rhs.networkHandle, _rhs.isConnected, _rhs.capabilities, _rhs.apn);
    }
    inline bool operator<(const NetworkAttributes& _rhs) const {
      return std::tie(networkHandle, isConnected, capabilities, apn) < std::tie(_rhs.networkHandle, _rhs.isConnected, _rhs.capabilities, _rhs.apn);
    }
    inline bool operator!=(const NetworkAttributes& _rhs) const {
      return !(*this == _rhs);
    }
    inline bool operator>(const NetworkAttributes& _rhs) const {
      return _rhs < *this;
    }
    inline bool operator>=(const NetworkAttributes& _rhs) const {
      return !(*this < _rhs);
    }
    inline bool operator<=(const NetworkAttributes& _rhs) const {
      return !(_rhs < *this);
    }

    static const ::ndk::parcelable_stability_t _aidl_stability = ::ndk::STABILITY_VINTF;
    inline std::string toString() const {
      std::ostringstream _aidl_os;
      _aidl_os << "NetworkAttributes{";
      _aidl_os << "networkHandle: " << ::android::internal::ToString(networkHandle);
      _aidl_os << ", isConnected: " << ::android::internal::ToString(isConnected);
      _aidl_os << ", capabilities: " << ::android::internal::ToString(capabilities);
      _aidl_os << ", apn: " << ::android::internal::ToString(apn);
      _aidl_os << "}";
      return _aidl_os.str();
    }
  };
  enum : int32_t { NETWORK_CAPABILITY_NOT_METERED = 1 };
  enum : int32_t { NETWORK_CAPABILITY_NOT_ROAMING = 2 };
  static inline const int32_t version = 7;
  static constexpr uint32_t TRANSACTION_setCallback = FIRST_CALL_TRANSACTION + 0;
  static constexpr uint32_t TRANSACTION_setRefLocation = FIRST_CALL_TRANSACTION + 1;
  static constexpr uint32_t TRANSACTION_setSetId = FIRST_CALL_TRANSACTION + 2;
  static constexpr uint32_t TRANSACTION_updateNetworkState = FIRST_CALL_TRANSACTION + 3;
  static constexpr uint32_t TRANSACTION_injectNiSuplMessageData = FIRST_CALL_TRANSACTION + 4;

  static std::shared_ptr<IAGnssRil> fromBinder(const ::ndk::SpAIBinder& binder);
  static binder_status_t writeToParcel(AParcel* parcel, const std::shared_ptr<IAGnssRil>& instance);
  static binder_status_t readFromParcel(const AParcel* parcel, std::shared_ptr<IAGnssRil>* instance);
  static bool setDefaultImpl(const std::shared_ptr<IAGnssRil>& impl);
  static const std::shared_ptr<IAGnssRil>& getDefaultImpl();
  virtual ::ndk::ScopedAStatus setCallback(const std::shared_ptr<::aidl::android::hardware::gnss::IAGnssRilCallback>& in_callback) = 0;
  virtual ::ndk::ScopedAStatus setRefLocation(const ::aidl::android::hardware::gnss::IAGnssRil::AGnssRefLocation& in_agnssReflocation) = 0;
  virtual ::ndk::ScopedAStatus setSetId(::aidl::android::hardware::gnss::IAGnssRil::SetIdType in_type, const std::string& in_setid) = 0;
  virtual ::ndk::ScopedAStatus updateNetworkState(const ::aidl::android::hardware::gnss::IAGnssRil::NetworkAttributes& in_attributes) = 0;
  virtual ::ndk::ScopedAStatus injectNiSuplMessageData(const std::vector<uint8_t>& in_msgData, int32_t in_slotIndex) = 0;
  virtual ::ndk::ScopedAStatus getInterfaceVersion(int32_t* _aidl_return) = 0;
private:
  static std::shared_ptr<IAGnssRil> default_impl;
};
class IAGnssRilDefault : public IAGnssRil {
public:
  ::ndk::ScopedAStatus setCallback(const std::shared_ptr<::aidl::android::hardware::gnss::IAGnssRilCallback>& in_callback) override;
  ::ndk::ScopedAStatus setRefLocation(const ::aidl::android::hardware::gnss::IAGnssRil::AGnssRefLocation& in_agnssReflocation) override;
  ::ndk::ScopedAStatus setSetId(::aidl::android::hardware::gnss::IAGnssRil::SetIdType in_type, const std::string& in_setid) override;
  ::ndk::ScopedAStatus updateNetworkState(const ::aidl::android::hardware::gnss::IAGnssRil::NetworkAttributes& in_attributes) override;
  ::ndk::ScopedAStatus injectNiSuplMessageData(const std::vector<uint8_t>& in_msgData, int32_t in_slotIndex) override;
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
[[nodiscard]] static inline std::string toString(IAGnssRil::AGnssRefLocationType val) {
  switch(val) {
  case IAGnssRil::AGnssRefLocationType::GSM_CELLID:
    return "GSM_CELLID";
  case IAGnssRil::AGnssRefLocationType::UMTS_CELLID:
    return "UMTS_CELLID";
  case IAGnssRil::AGnssRefLocationType::LTE_CELLID:
    return "LTE_CELLID";
  case IAGnssRil::AGnssRefLocationType::NR_CELLID:
    return "NR_CELLID";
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
constexpr inline std::array<aidl::android::hardware::gnss::IAGnssRil::AGnssRefLocationType, 4> enum_values<aidl::android::hardware::gnss::IAGnssRil::AGnssRefLocationType> = {
  aidl::android::hardware::gnss::IAGnssRil::AGnssRefLocationType::GSM_CELLID,
  aidl::android::hardware::gnss::IAGnssRil::AGnssRefLocationType::UMTS_CELLID,
  aidl::android::hardware::gnss::IAGnssRil::AGnssRefLocationType::LTE_CELLID,
  aidl::android::hardware::gnss::IAGnssRil::AGnssRefLocationType::NR_CELLID,
};
#pragma clang diagnostic pop
}  // namespace internal
}  // namespace ndk
namespace aidl {
namespace android {
namespace hardware {
namespace gnss {
[[nodiscard]] static inline std::string toString(IAGnssRil::SetIdType val) {
  switch(val) {
  case IAGnssRil::SetIdType::NONE:
    return "NONE";
  case IAGnssRil::SetIdType::IMSI:
    return "IMSI";
  case IAGnssRil::SetIdType::MSISDM:
    return "MSISDM";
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
constexpr inline std::array<aidl::android::hardware::gnss::IAGnssRil::SetIdType, 3> enum_values<aidl::android::hardware::gnss::IAGnssRil::SetIdType> = {
  aidl::android::hardware::gnss::IAGnssRil::SetIdType::NONE,
  aidl::android::hardware::gnss::IAGnssRil::SetIdType::IMSI,
  aidl::android::hardware::gnss::IAGnssRil::SetIdType::MSISDM,
};
#pragma clang diagnostic pop
}  // namespace internal
}  // namespace ndk
