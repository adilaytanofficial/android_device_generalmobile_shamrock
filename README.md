# Android 17 on mainline Linux — General Mobile GM 5 Plus (`shamrock`)

Android 17 (LineageOS 24.0 / any arm64 GSI) on the GM 5 Plus with a **mainline Linux 7.1.3**
kernel, booted by **lk2nd**, with an open source graphics stack (Mesa freedreno + drm_hwcomposer HWC3).

**SoC:** Qualcomm Snapdragon 617 (MSM8952) · **GPU:** Adreno 405 · **RAM:** 3 GB · **Kernel:** 7.1.3

Mainline kernel port, vendor and device bring-up by **bukkitcraft** — https://github.com/bukkitcraft

## Repositories

| Repo | Branch | What |
|---|---|---|
| `bukkitcraft/android_device_generalmobile_shamrock` (this) | `lineage-24.0` | vendor image, init/rc, props, HAL configs, build scripts, TWRP installer |
| `bukkitcraft/android_kernel_generalmobile_shamrock` | `lineage-24.0-dec` | Linux 7.1.3 kernel (`shamrock_a17_defconfig`) |
| GitHub release `build-inputs-20261219` of this repo | — | build inputs that are too big for git or not ours (see below) |

## Status

Tested on the phone (LineageOS 24.0 GSI, kernel 7.1.3), December 2026.
✅ works · 🟡 partly / not fully tested · ❌ does not work · ➖ no such hardware

| Area | Feature | Status | Notes |
|---|---|---|---|
| Boot | Boot without a PC (lk2nd → Android) | ✅ | ~70 s to home screen |
| Boot | Off-mode charging screen | ✅ | minui/DRM animation + RGB charging LED; fixed `ro.minui.pixel_format`, charger-mode module loading and lights HAL |
| Boot | TWRP install zip | ✅ | installs lk2nd + kernel + vendor + GSI, verifies every write |
| Display | 1080x1920 panel, touch (Goodix GT970) | ✅ | |
| Display | GPU (Adreno 405, Mesa freedreno, GLES) | ✅ | Qualcomm lists OpenGL ES 3.1; the version Mesa exposes here is not checked yet. No Vulkan (not supported by the chip either) |
| Display | Hardware composition (drm_hwcomposer HWC3, MDP5 planes) | ✅ | |
| Display | Brightness, auto brightness | ✅ | light sensor curve via vendor overlay |
| Display | Smoothness | 🟡 | 1080p: drawer open ~57 fps, shade open ~52 fps, shade close ~51 fps, drawer scroll 30-42 fps; goal 60 |
| Display | Auto rotation | ✅ | |
| Power | Battery %, voltage, temperature | ✅ | |
| Power | USB charging | ✅ | 500 mA / 1.5 A ports |
| Power | Fast charging (Quick Charge 3.0 / HVDCP) | 🟡 | supported by the SoC, not implemented / not tested |
| Power | Suspend | 🟡 | s2idle only, not measured |
| Wireless | Wi-Fi 2.4 / 5 GHz | ✅ | WCN3660B confirmed on the phone (IRIS chip ID `0x0400`): 802.11n 1x1 HT40, no 802.11ac/VHT (`iw phy` lists HT20/HT40 only). Measured iperf3: 5 GHz 5640 MHz ~100-104 Mbit/s up / ~119-122 Mbit/s down (150 Mbit/s PHY); 2.4 GHz 2457 MHz ~10-12 Mbit/s up / ~38-53 Mbit/s down (asymmetric). WPA3-SAE on 5 GHz works (connected to `Xiaomi 17` at 5200 MHz, negotiated SAE, not PSK fallback) |
| Wireless | Bluetooth 4.1 / LE | 🟡 | pairs with phone and earbuds; LE scan works; A2DP playback to QCY-T13 (AAC) verified; HFP connects, call/mic audio not tested |
| Wireless | Wi-Fi hotspot | ✅ | 2.4 GHz WPA2 SoftAP (hostapd, 2437 MHz); POCO X3 NFC connected, got a DHCP lease and passed ping/DNS to the internet through LTE/`rmnet_data0` (20 Dec); 5 GHz/bridged mode not tested |
| Cellular | Modem, network registration | ✅ | modem stable (no watchdog crashes) |
| Cellular | Mobile data | ✅ | qrild patched (`scripts/patch_qrild_sim.py`): EF_ICCID/EF_IMSI over UIM read_transparent (fixed 2-byte `read_result` length-prefix parser bug; TS 24.008 IMSI decode), dynamic UIM card selection and primary-GW session type 0. IMSI (15 digits), ICCID, `gsm.sim.operator.*` (Vodafone TR 28602) and LTE default data network (`CONNECTED` on `rmnet_data0`) populate on both physical slots tested individually (20 Dec; first SIM-swap boot once hit a transient WDS `get_current_settings` failure, clean boot/radio restart connected) |
| Cellular | Voice calls, SMS | ✅ | audio path + qrild QMI VOICE (0x09) / WMS (0x05) working; CS-Voice DAI, mixer_paths.xml, q6voice modules loaded; MSISDN auto-read on SIM provisioning |
| Cellular | VoLTE, VoWiFi | ❌ | **Not supported - hardware limitation**: modem single PDN only (returns `NO_EFFECT` for 2nd PDN). No IMS HAL/service (`android.hardware.radio.ims` missing in VINTF). Requires: 1) modem firmware with multi-PDN (vendor only), 2) full IMS HAL AIDL impl (~80 methods, 6-12 months), 3) carrier provisioning. Not feasible without modem firmware update. |
| Cellular | Dual SIM (DSDS) | 🟡 | both physical slots and two logical subscriptions work simultaneously (`/slot1` + `/slot2`, subIds 2/3); single-SIM auto-detect in either physical slot still works. SIM1 data is verified; SIM2 data connects/validates and `curl` works, but the slot-1 WDS bind subscription and SIM1 <-> SIM2 data switching still need verification. See `docs/CELLULAR-DSDS-STATUS.md` |
| Audio | Speaker, earpiece, microphone | ✅ | |
| Audio | Headphones / headset mic | 🟡 | headphone output and jack detection verified (JBL Tune 160, test tone heard); headset mic/remote not detected yet (manual ADC2 capture silent). See `docs/AUDIO-HEADSET-STATUS.md` |
| Sensors | Accelerometer, gyro, magnetometer, proximity, light | ✅ | via ADSP (SMGR) |
| Camera | Rear / front camera, flash | ❌ | kernel has CAMSS + imx258 (SoC has a dual ISP), no camera HAL |
| Media | Hardware video decode/encode (Venus) | ✅ | mainline Venus H.264/H.265 decode + H.264 encode via Android 11 v4l2 Codec2 HAL (`device/shamrock_vendor/v4l2_codec2`, source patch in `patches/v4l2_codec2/`). MediaCodec tests at 320x240: H.264 2-frame decode, HEVC 5-frame decode, H.264 4-frame encode + CSD; 1080p H.264 + stereo AAC playback in Gallery; see `docs/VIDEO-STATUS.md` |
| Other | GPS / GLONASS / BeiDou / Galileo | 🟡 | AIDL V7 GNSS HAL (`device/shamrock_vendor/gnss`) talks QMI LOC (service 0x10) over QRTR; standalone, no SIM/data required. NMEA/session callbacks and Android 17 `gps provider` verified; open-sky satellite fix test pending. See `docs/GNSS-STATUS.md` |
| Other | FM radio | ❌ | hardware and stock support exist (`radio-iris`, `qcom,iris-fm`, APPS_FM SMD port, needs wired headset antenna), but mainline 7.1.3 has no `radio-iris` driver/DT node and there is no `/dev/radio0` |
| Other | Vibration | ✅ | AIDL vibrator HAL drives spmi_haptics FF_RUMBLE; 1.5 s test felt on the phone (20 Dec) |
| Other | Notification / charging LED | ✅ | RGB; red low, yellow charging, green ≥90%/full, also in charger mode |
| Other | SD card | ✅ | FAT32 (no exFAT) |
| Other | USB file transfer (MTP), USB OTG | 🟡 | not tested |
| Other | NFC, fingerprint | ➖ | |
| Security | SELinux | 🟡 | permissive |

Details and history: `docs/FEATURES-CHECKLIST.md` (Turkish), chips on the board: `docs/HARDWARE.md`, performance notes: `docs/PERF-ANDROID.md`.

## Set up on a new PC

Needs: `git`, `gh` (logged in), `zstd`, `aarch64-linux-gnu-gcc`, kernel build
deps (`bc flex bison libssl-dev libelf-dev kmod`), `mkbootimg`, `mke2fs.android`, `e2fsdroid`,
`e2fsprogs` (`debugfs`, `resize2fs`), `python3`, `adb`/`fastboot`.

```bash
gh repo clone bukkitcraft/android_device_generalmobile_shamrock -- -b lineage-24.0
cd android_device_generalmobile_shamrock
scripts/setup_workspace.sh     # clones the kernel, downloads + unpacks the build inputs
```

The scripts find the workspace from their own location, so the clone can live anywhere.

## Build

```bash
scripts/build_kernel.sh        # Image.gz + dtb + modules -> kernel/vendor_modules
scripts/build_boot.sh          # -> build/boot-android-shamrock.img
scripts/build_vendor.sh        # -> build/vendor_shamrock.img (500 MB ext4)
scripts/prepare_gsi.sh <gsi system.img> <out.img>   # make a GSI fit the 3 GB system partition
```

Mesa (optional, the db845c base already ships one): `NDK=/path/to/android-ndk-r27c scripts/build_mesa.sh`,
patches in `patches/mesa/` (apply in order to a clean mesa-26.2.6 with `patch -p1`).

The Venus V4L2 Codec2 HAL is built from Android 11's `external/v4l2_codec2`:
apply `patches/v4l2_codec2/0002-android11-dmabuf-heap-compat.patch` from the
Android 11 root, then `patches/v4l2_codec2/0001-shamrock-venus-codec2-support.patch`
in `external/v4l2_codec2`, and run
`PIXELOS=<tree> device/shamrock_vendor/v4l2_codec2/build.sh` to refresh the
tracked prebuilt in `device/shamrock_vendor/v4l2_codec2/hal/`.

### Build inputs (release asset, not in git)

`shamrock-build-inputs-20261219.tar.zst` unpacks to:

| Path | What |
|---|---|
| `prebuilt-vendor/db845c/vendor_x` | AOSP db845c (Dragonboard 845c) Android vendor tree, the base of our vendor (Mesa, minigbm, HALs) |
| `prebuilt-vendor/db845c/gki_rd` | db845c first-stage ramdisk, the base of our boot ramdisk |
| `prebuilt-vendor/hwc3` | drm_hwcomposer HWC3 service + NDK libs (built in the drm_hwcomposer aospless CI container) |
| `prebuilt/a17_libs`, `prebuilt/apex_hals` | Android 17 compat libs, health/thermal HALs |
| `vendor_root/firmware` | device firmware (GPU, Venus, touch) |
| `build/plat_file_contexts` | platform SELinux file contexts used to label the vendor image |

The RIL (`ril/qrild`) is not included; without it `build_vendor.sh` builds without the radio HAL.
The older SIM/IMSI/dynamic-slot binary patch for the pristine qrild `android.hardware.radio-service` is
`scripts/patch_qrild_sim.py <original-service> <out>`; the current single-SIM + DSDS source changes are in
`patches/qrild/0001-shamrock-single-sim-dsds.patch` (see `patches/qrild/README.md`). Cellular/DSDS status details
are recorded in `docs/CELLULAR-DSDS-STATUS.md`.

## Flash

**Easiest:** the TWRP zip (lk2nd + kernel + vendor + GSI), see `release/README.md`.

**Manual, from lk2nd fastboot** (send `fastboot getvar version` twice first, lk2nd drops the first command):

```bash
fastboot flash boot   build/boot-android-shamrock.img   # lk2nd writes this after itself (boot+512K)
fastboot flash vendor build/vendor_shamrock.img
fastboot flash system <prepared GSI>.img
```

Do not `dd` over the start of the `boot` partition: lk2nd lives there.

## Layout

```
device/shamrock_vendor/   rc, fstab, props, audio, HAL sources (lights, sensors, vibrator), overlays, sepolicy
scripts/                  build_*, setup_workspace.sh, prepare_gsi.sh, helpers
release/                  TWRP installer (zip/), release README
patches/                  Mesa patches, reverted experiments
tools/gpubench/           small GPU/memory benchmarks (source)
tools/perf/               on-screen fps measurement (ftrace)
docs/                     notes: charging, perf, devices, features
```

## Contributing

Full guide (Turkish): `CONTRIBUTING.md`.

Fork, branch off `lineage-24.0` (device) or `lineage-24.0-dec` (kernel), open a PR.
Say which device and GSI you tested on, and include before/after numbers for performance changes.

## License

This repository: Apache-2.0 (see `LICENSE`). The kernel is GPL-2.0. Third-party parts keep their own
licenses: the embedded GSI (LineageOS / AOSP), the db845c vendor base, drm_hwcomposer, Mesa,
lk2nd, and the device firmware in the build-inputs release (redistributed as-is for this device).
