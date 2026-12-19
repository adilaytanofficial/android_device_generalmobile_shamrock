# Android 17 on mainline Linux — General Mobile GM 5 Plus (`shamrock`)

Android 17 (LineageOS 24.0 / any arm64 GSI) on the GM 5 Plus with a **mainline Linux 7.1.3**
kernel, booted by **lk2nd**, with an open source graphics stack (Mesa freedreno + drm_hwcomposer HWC3).

**SoC:** Qualcomm MSM8952 · **GPU:** Adreno 405 · **RAM:** 3 GB · **Kernel:** 7.1.3

Mainline kernel port, vendor and device bring-up by **bukkitcraft** — https://github.com/bukkitcraft

## Repositories

| Repo | Branch | What |
|---|---|---|
| `bukkitcraft/android_device_generalmobile_shamrock` (this) | `lineage-24.0` | vendor image, init/rc, props, HAL configs, build scripts, TWRP installer |
| `bukkitcraft/android_kernel_generalmobile_shamrock` | `lineage-24.0-dec` | Linux 7.1.3 kernel (`shamrock_a17_defconfig`) |
| GitHub release `build-inputs-20261219` of this repo | — | build inputs that are too big for git or not ours (see below) |

## Status

Works: display and touch, GPU (GLES), HWC3 hardware composition, Wi-Fi 2.4/5 GHz, Bluetooth,
audio, sensors, charging, LED, SD card, modem services.
Not yet: SIM / calls / mobile data are unreliable, camera, GPS, FM, off-mode charging screen,
UI is not a steady 60 fps yet (CPU bound in HWUI + Mesa). SELinux is permissive.
Details: `release/README.md`, `docs/FEATURES-CHECKLIST.md`, `docs/PERF-ANDROID.md`.

## Set up on a new PC

Needs: `git`, `gh` (logged in; the repos are private), `zstd`, `aarch64-linux-gnu-gcc`, kernel build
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
patches in `patches/mesa/`.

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
