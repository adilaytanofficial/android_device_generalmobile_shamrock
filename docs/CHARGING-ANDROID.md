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
