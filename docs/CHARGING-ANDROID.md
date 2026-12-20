# Charging / battery reporting on Android 17 (shamrock), findings 2026-11-12

Measured on aa8fc832 (Lineage 24.0 GSI, kernel 7.1.3-shamrock+ #31, health HAL = `android.hardware.health-service.cuttlefish`).
Device had 14% at 04:3x and 3-4% an hour later, while the UI kept showing "85%".

## What Android shows vs. what the hardware says (same moment)
| Source | level | voltage | temp | other |
|---|---|---|---|---|
| kernel `/sys/class/power_supply/qcom-battery` | 6% | 3.508 V | 54.5 C | current -1.6 A (discharging), health Warm |
| health HAL dump (`dumpsys android.hardware.health.IHealth/default`) | 3-4 | 3.455-3.600 V | 54-55 C | status flips 2/3, health 2/3 (overheat) |
| framework `dumpsys battery` (BatteryService) | **85** | **3600** | **250 (25 C)** | status 2, AC and USB both "powered", charge counter 1900000, max capacity 4000000 |

- The framework values never changed after boot ("latest update +44s276ms", `cmd battery reset` did not change them).
  The HAL itself reports the real, falling values (healthd log `battery l=4 v=3455 t=55.0 ...`).
- Consequence: no low-battery warning, no shutdown at 0%, status bar icon stays full; the phone dies without warning.
  The "85%" the owner noticed on both phones is this stale framework value, not the fuel gauge.
- Not yet known: why BatteryService keeps the first (default-looking) values: HAL callback not delivered, or the cuttlefish
  HAL sending fixed values on its callback path. To check next: `logcat` for BatteryService/Health tags at boot,
  `dumpsys batteryproperties`, and restart `vendor.health-cuttlefish` to see whether the framework updates.

## Charging itself (same device, USB port of the PC/hub)
- Charger type SDP, `input_current_limit` = 500000 uA: the SDP 500 mA patch from the pmOS work is active (not stuck at 100 mA).
- First-boot load (dex2oat, package scan) draws ~1.0-1.6 A, so the battery falls about 0.5-1.1 A even while "Charging".
- Battery was 49.7-55 C during this; health flips between Warm (2) and Overheat (3). JEITA soft-hot sits at 45 C
  (kernel-port notes), so charge current may be reduced. Not measured at the PMIC.
- Use the wall adapter, not a USB data port, for first boots.

## Boot issue found on the same device
- `/metadata` (p47) was raw, not ext4, so it never mounted and aconfig storage was missing: system_server crashed
  36 times (`IllegalArgumentException: Invalid feature flag: android.security.aapm_feature_disable_insecure_wifi_autojoin`).
  `fastboot format:ext4 metadata` fixed it; second boot reached `boot_completed` at uptime 90 s.

## Open
- Replace/fix the framework battery feed so Android uses the real level (see "Not yet known").
- Read `pmi8994_fg_state` (needs adb root; "Rooted debugging" is off on a fresh userdata) to see whether the FG profile is intact.

## Update 2026-11-12 (7bedada)
- FG is healthy on this unit: `pmi8994_fg_state` (debugfs, kernel #32) shows raw SOC 0xa7 -> 65% (same as sysfs),
  profile integrity bit 1, `profile_matches_stock_l9300: yes`. The "profile lost" hypothesis is not needed for the 85% issue.
- Framework still reports level 85 / 3600 mV / 25 C while kernel and the health HAL say 65% / 4.09 V / 43 C; the status bar
  shows "85". Nothing in the image sets it (no `cmd battery set` anywhere). Open: why BatteryService keeps its first values.

## Fixed 2026-12-16 (7bedada): framework battery level was the cuttlefish HAL's fake values
- Cause (proven): the vendor ships `android.hardware.health-service.cuttlefish` (db845c `com.google.cf.health.apex`),
  class `aidl::...::health::HealthImpl`. Its `UpdateHealthInfo()` overwrites the sysfs readings with constants
  (level 85, 3600 mV, 250 = 25 C, AC+USB online, max 500 mA / 5 V, charge counter 1900000), and getCapacity,
  getChargeStatus, getChargeCounterUah, getCurrentNow/Average, getBatteryHealthData return fixed values
  (source: `reference/mainline_generic/hals/health/CuttlefishHealth.cpp`; symbol names from the binary's `.gnu_debugdata`).
  The healthd log line (`battery l=77 v=3834 ...`) is printed before the overwrite, which is why it looked right.
- Fix: `scripts/patch_health_hal.py` points the 7 overridden vtable slots of HealthImpl back to the base
  `Health` methods in the same binary (12 bytes, md5-checked input). Called from `build_vendor.sh`.
- Result after flashing the rebuilt vendor (no bind mount): `dumpsys battery` level 75 = sysfs 75, voltage 3820,
  temp 39.0 C, AC false / USB true. Charge counter now 0 (no `charge_counter` in sysfs), max charging voltage 0.
- Previous vendor image kept as `build/vendor_shamrock.img.before-healthfix`.

## Update 2026-12-20: battery LED fallback and off-mode charging fixed

### Normal Android charging LED
Android 17 ignores vendor RROs targeting system packages (`lineageos.platform`), so `ShamrockLeds.apk` cannot set
`config_deviceLightCapabilities=235` and the framework never sends `LightType::BATTERY` updates. `Lights.cpp` now reads
`/sys/class/power_supply/qcom-battery/{status,capacity}` when no framework light is active (keeping
ATTENTION > NOTIFICATIONS > BATTERY priority and 1 s polling):
- low: `Charging` and capacity <= 15% -> red `0xffff0000`
- charging: `Charging` 16-89% -> yellow `0xffffff00`
- full: `Full` or `Charging` >= 90% -> green `0xff00ff00`
- blue is not used for charging (available to notifications)

Tested live and after flashing the rebuilt vendor image: at 70-71% `Charging`, LEDs read red=255, green=255, blue=0
(yellow); at 68-70% in charger mode the same values were observed.

### Off-mode charging screen (black screen / crash loop)
Charger mode only triggers the `charger` class (`/system/etc/init/charger.rc` imports
`/vendor/etc/init/charger/init.charger.rc`), so normal `post-fs` and `early-boot` never run.
- `init.charger.rc` now loads the DRM/MSM display modules (`load_shamrock_charger_modules.sh`) and starts the health HAL.
- Root cause of the `charger` SIGSEGV: with `ro.minui.pixel_format` unset, minui's DRM backend allocated a 16-bit RGB565
  dumb buffer (`GRSurfaceDrm`, pixel_bytes=2), while `gr_clear()` writes 32-bit pixels using the 2-byte stride; it overran
  the mmap and crashed in `gr_clear()` on the first redraw. Setting `ro.minui.pixel_format=BGRA_8888` in `vendor.prop`
  selects the 32-bit DRM_FORMAT_ARGB8888 path.
- Charger-mode LED: the normal lights HAL is in `class hal` and never starts in charger mode. A charger-only service
  (`vendor.light-shamrock-charger`) runs the same lights HAL in `class charger` as root (LED sysfs is still root-owned
  because `early-boot` does not run); it uses the same battery fallback above.

Verified with a temporary diagnostic boot (cmdline `androidboot.mode=charger`, log written to `/cache` then auto-rebooted):
`ro.bootmode=charger`, `ro.minui.pixel_format=BGRA_8888`, `init.svc.charger=running` (no crash/restart for >12 s),
`init.svc.vendor.light-shamrock-charger=running`, battery `Charging` 70%, LEDs red=255 green=255 blue=0, and no
`SIGSEGV`/`gr_clear` fault in dmesg. In normal Android with SurfaceFlinger/HWC stopped, `/system/bin/charger` likewise
kept drawing frames instead of exiting 139.

### 2026-12-20: boot status LED and backlight timing
- After the lk2nd splash the panel driver (`panel-dijing-otm1901a`) registered the DSI backlight with default
  brightness 225, so when hwcomposer enabled the panel the screen glowed black for several seconds before boot
  animation drew. `init.shamrock.rc` now sets the backlight to 0 in `on fs` (the brightness value is stored even
  though the DSI `update_status` returns `-EINVAL` before the host is powered) and turns it back on to 90
  (~default Android brightness through the lights HAL) when `init.svc.bootanim=running` fires.
- The lights HAL is now started from `on fs` (after the LED/backlight sysfs `chown`/`chmod` moved there) instead of
  waiting for `class_start hal` with SurfaceFlinger, so the charging LED lights ~10 s into boot instead of ~28 s.
  Boot diagnostic log: `ro.boottime.vendor.light-shamrock=9.82 s`, LED 255/255/0 from before 22.7 s; backlight 0
  until 30.65 s and 90 at 31.82 s, with `BootAnimationShownTiming` starting at 30.04 s.
- Charger mode still gets its normal default backlight because it does not run the normal `on fs` action.

### 2026-12-20 (later): keep the lk2nd splash until boot animation
- `drm_kms_helper.fbdev_emulation=0` in the boot cmdline stops the msm DRM fbdev client from doing an
  early blank modeset at module probe (~8 s).
- Continuous splash handoff (`androidboot.cont_splash_handoff=1`, disabled in charger mode) makes the kernel
  keep the bootloader display alive until the first atomic commit: MDSS reset is skipped, MDP runtime
  suspend/clock-off and panel reset/init are deferred, the DSI PHY/host clocks are preserved, and the display
  SMMU domain identity-maps the reserved `cont-splash@83200000` framebuffer before enabling translation.
  Only the MDP keeps an identity default domain (via qcom-iommu `def_domain_type`), so no global
  `iommu.passthrough=1` is needed and the other DMA masters stay translated.
- drm_hwcomposer's initial `SetConfig()` is skipped by a binary patch applied at build time
  (`scripts/patch_hwc_defer_initial_modeset.py`) and commits are deferred while a power mode is staged, so HWC
  does not take over with an empty frame. The first SurfaceFlinger frame performs the real modeset with the
  plane already populated. There is no second splash asset or extra animation frame in `/vendor`.
- Tested on the device: backlight/sysfs stays 0 and the bootloader panel remains active until bootanim starts;
  first HWC commit (`fb=68`, CRTC enable/active) happens at ~28.6 s, backlight moves 0 -> 90 at ~30.4 s, and
  Android reaches `sys.boot_completed=1`.
- Charger mode is unaffected (handoff is disabled; minui uses DRM directly and normal `on fs` backlight override
  does not run).
