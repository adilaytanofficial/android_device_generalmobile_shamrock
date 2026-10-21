# Android 17 (AOSP CP2A GSI) — General Mobile GM 5 Plus (`shamrock`)

Port of Android 17 (AOSP CP2A, ARM64 Vanilla GSI) to the General Mobile GM 5 Plus
using a mainline Linux 7.1.3 kernel, booted via `lk2nd` fastboot RAM boot, without
vendor blobs (100% open source Mesa/freedreno GPU stack).

**SoC:** Qualcomm MSM8952 · **GPU:** Adreno 405 (Mesa freedreno) · **Kernel:** 7.1.3

---

## ⚠️ Device Safety — Read Before Flashing

- **Never flash the `boot` partition** — lk2nd lives there and must be preserved.
  Always use `fastboot boot lk2nd.img` to chainload, then `fastboot flash vendor`.
- **Never touch any other device in the workspace** — only the GM5 Plus target.
- All work stays inside `/mnt/storage/android17_shamrock`. Never modify
  `/mnt/storage/kernel-port` or `/mnt/storage/pmos-build`.

### Flash procedure
```bash
fastboot boot lk2nd.img                     # chainload lk2nd
fastboot flash vendor vendor_shamrock.img
# Do NOT: fastboot flash boot <anything>
```

---

## Status

| Component | Status | Notes |
|-----------|--------|-------|
| Boot | ✅ | Boots to Android 17 Settings |
| GPU / Display | ✅ | Mesa freedreno, minigbm_msm, drm_hwcomposer |
| ADB / USB | ✅ | adb, mtp, ptp gadget |
| Battery / Health / Thermal | ✅ | |
| Touchscreen | 🔧 | Goodix GT970/GT911 — modprobe order fixed, needs fresh flash |
| WiFi | 🔧 | cfg80211 OCE scan fix applied; wlan0 UP still failing |
| RIL / Voice call | ❌ | qrild not yet compiled |
| Audio | ❌ | Policy XML written, not yet deployed |
| Bluetooth | ❓ | wcnss present, untested |

---

## Building the vendor image

```bash
cd /mnt/storage/android17_shamrock
bash scripts/build_vendor.sh
# Output: build/vendor_shamrock.img (512 MB ext4)
```

Requires: `e2fsdroid`, `mke2fs.android`, `aarch64-linux-gnu` toolchain.

---

## Repo layout

```
device/shamrock_vendor/   device-specific configs, rc files, keylayout
scripts/                  build_vendor.sh, patch_vendor_prop.py
kernel/                   vendor_modules/ (7.1.3-shamrock+ .ko tree)
prebuilt-vendor/          db845c vendor base (Mesa, minigbm, HWC)
prebuilt/                 apex_hals/, a17_libs/
external/                 qrild, libqril, qrtr (RIL stack, not yet built)
```

---

## Known issues / TODO

1. **Vendor image rebuild** — relative `.ko` symlink fix needs a fresh `build_vendor.sh` run + flash.
2. **WiFi wlan0 UP** — wcnss firmware timing or wificond `setupInterface` binder failure.
3. **RIL** — compile `qrild` with VNDK v33 headers; wire into vendor image + VINTF manifest.
4. **Audio** — deploy `audio_policy_configuration.xml` + `mixer_paths.xml` via `build_vendor.sh`.
5. **Touchscreen** — Goodix GT970/GT911 probe depends on remoteproc; should work after #1.
6. **`traced`** — perfetto APEX version mismatch causes restart loop (cosmetic, does not block boot).
