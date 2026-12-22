# qrild (AIDL radio HAL) source patch

`0001-shamrock-single-sim-dsds.patch` applies on top of the `aospm/qrild` source
tree, commit `7aef0f1` (`rewrite` branch). It contains the single-SIM UIM/IMSI
fixes and the in-progress DSDS/data changes used on GM 5 Plus:

- `_android/qmi_uim.c`, `libqril/qrild_qmi.c/.h`: UIM read_result length-prefix
  fix, EF_IMSI/EF_ICCID helpers, per-slot UIM provisioning, WDS subscription/mux
  helpers and WDS stop-network-interface (0x21, handle TLV 0x01).
- `libqril/qmi_tlv.c/.h`: TLV helper added to the tree.
- `libqril/qrild_link.cc`: `rmnet_data0` uses only `RMNET_FLAGS_INGRESS_DEAGGREGATION`.
- `qrild/qrild_android*.cc`, `qrild/qrild_radio.hh`: two AIDL service instances
  (`/slot1`, `/slot2`), per-slot SIM/data/provisioning state, QMI indication
  loop wakeup fix, guarded packet-service status handling and data-call plumbing.

Apply and build in a qrild checkout:

```bash
git apply patches/qrild/0001-shamrock-single-sim-dsds.patch
# build with the Android/Soong or NDK cross-build used for qrild, then install
# the resulting android.hardware.radio-service and the updated .rc/.xml under
# ril/qrild/ (ril/ is gitignored in this repository).
```

The older binary-only single-SIM patch for the pristine prebuilt qrild is still
available as `scripts/patch_qrild_sim.py`. The generated radio binary is not
stored in this repository.

`0002-qmi-voice-wms-sms.patch` is incremental on top of `0001` and adds the
GSM voice/SMS support used on the phone:

- `libqril/qrild_telephony.c/.h`: raw QMI VOICE (`0x09`) and WMS (`0x05`)
  TLV helpers plus UIM slot power helpers.
- `qrild/qrild_android_voice.cc`: QMI VOICE dial/answer/reject/hangup/DTMF,
  call list/state mapping and incoming call/state indications.
- `qrild/qrild_android_messaging.cc`: QMI WMS SMS send/raw-read, incoming
  transfer-route SMS (prepends the missing SMSC-length byte) and
  `acknowledgeLastIncomingGsmSms` -> QMI WMS Send Ack.
- `qrild/qrild_android_sim.cc`: `setSimCardPower` via QMI UIM power off/on and
  UIM card/slot status indication handling.
- `Android.bp` / `libqril/meson.build`: wire in `qmi_tlv.c` and
  `qrild_telephony.c`.

Apply both patches in a qrild checkout at `7aef0f1`:

```bash
git apply patches/qrild/0001-shamrock-single-sim-dsds.patch
git apply patches/qrild/0002-qmi-voice-wms-sms.patch
```

A host-side standalone build of the resulting binary used during bring-up is
kept outside the repository at `/home/backenddeveloper/shamrock-work/opencode/`
(`build_qrild.sh`, `qrild_src/`); the generated radio binary is not stored in
this repository (`ril/` is gitignored). Build with the Android/Soong or NDK
cross-build, then install `android.hardware.radio-service` and its `.rc`/`.xml`
under `ril/qrild/`.

Known open item: when both SIMs are inserted, slot 1's WDS bind subscription is
still passed as `1`; SIM2 data connects and validates, but the subscription
value (likely `2` for secondary) and SIM1 <-> SIM2 switching still need to be
verified. See `docs/CELLULAR-DSDS-STATUS.md`.

---

## Recent Updates (December 2026)

### IMS / VoLTE / VoWiFi Status

The IMS/VoLTE/VoWiFi stack is **not supported** on this device due to **hardware/modem limitations**:

| Limitation | Status | Fixable? |
|------------|--------|----------|
| **Modem single PDN** | Returns `NO_EFFECT` for 2nd PDN | ❌ Requires modem firmware update (vendor only) |
| **No IMS HAL service** | Not implemented in vendor tree | ❌ Massive effort (full AIDL impl, ~6-12 months) |
| **No IMS VINTF** | Vendor VINTF missing `android.hardware.radio.ims` | ❌ Requires IMS HAL first |
| **Carrier config disabled** | `carrier_volte_available_bool=false` | ✅ Can enable, but needs IMS HAL |

**Android logs:** `registerImsRegistrationCallback: ... no ImsService available`

**Why IMS HAL is not feasible:**
- 80+ AIDL methods across `IRadioIms`, `IRadioImsResponse`, `IRadioImsIndication`
- Full SIP/IMS call control, registration, media negotiation
- Proper VNDK dependencies (`android.hardware.radio.ims-V1-ndk.so`)
- VINTF manifest declaration
- Carrier provisioning integration
- **Requires modem multi-PDN support first** (modem firmware limitation)

**VoLTE/VoWiFi is NOT achievable without modem firmware update from vendor.**

### IMS APN Handling Fix (December 2026)

The framework requests IMS APN (`allowed_initial_attach_apn_types_string_array = [ia, default]`) but the modem only supports a single PDN. The fix:

**In `qrild/qrild_android_data.cc`:**
- Accept IMS APN requests (bitmap `0x40`) in `setupDataCall()`
- Internally map IMS APN → "internet" APN parameters for the modem
- Framework sees IMS APN accepted; modem gets working "internet" APN
- Mobile data works on `rmnet_data0` with internet APN

This allows the framework to proceed while providing actual mobile data connectivity.

### MSISDN Auto-Read (December 2026)

- Added MSISDN reading during SIM provisioning (`_provisionDefaultSim()`)
- Fallback to `persist.radio.msisdn.settings` and `global.voice_mail_number` when SIM returns error 16 (MSISDN not on SIM - normal carrier behavior)
- Phone number now displays correctly: `+905380832577` (matches +90 538 083 25 77)

### Voice & SMS Working (December 2026)

- QMI VOICE (0x09) and WMS (0x05) services registered and working
- Voice dial/answer/hangup working with audio path (CS-Voice DAI, q6voice modules loaded)
- SMS send/receive working via QMI WMS
- Network registration shows `[VOICE,SMS,VIDEO]` available

---

**Deployed Binary**: `/vendor/bin/hw/android.hardware.radio-service` (built from `adilaytanofficial/android_device_generalmobile_shamrock` branch `last`)

**Patches pushed to fork**: `adilaytanofficial/android_device_generalmobile_shamrock` branch `last` at commit `cba8170`