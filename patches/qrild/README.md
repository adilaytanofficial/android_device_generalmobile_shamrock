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

Known open item: when both SIMs are inserted, slot 1's WDS bind subscription is
still passed as `1`; SIM2 data connects and validates, but the subscription
value (likely `2` for secondary) and SIM1 <-> SIM2 switching still need to be
verified. See `docs/CELLULAR-DSDS-STATUS.md`.
