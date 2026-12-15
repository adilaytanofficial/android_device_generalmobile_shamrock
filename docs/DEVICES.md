# GM 5 Plus devices used for the Android 17 work

The owner has several GM 5 Plus phones and swaps to another one when a battery runs out.
Rules: pin the serial on every command (`ANDROID_SERIAL=<serial>`, `fastboot -s <serial>`), never write to the
`boot` partition (lk2nd lives there), and ask before flashing or erasing any device that is not marked "OK to flash" here.

| Serial | Role | Flashed / state (as last seen) | OK to flash/erase? |
|---|---|---|---|
| 7bedada | Android 17 target (active again 2026-11-12 14:40: new vendor image, kernel #32 fgdbg, patched msm.ko, battery 65%) | p18 system = eyzner LineageOS 24.0 GSI `arm64_bvN` 2026-10-29 (ext4); p21 vendor = `build/vendor_shamrock.img` (22 Oct); p48 userdata re-made as ext4 on 2026-11-12. RAM-booted with `build/boot-android-shamrock.img`. Dropped off USB 2026-11-12 05:05:57 and did not come back (owner says the battery ran out; not proven). | yes (owner said so for this device) |
| aa8fc832 | pmOS before; now the active Android target (owner switched to it on 2026-11-12 after 7bedada's battery ran out) | already ran lk2nd 0.5 (`lk2nd-msm8952`); owner explicitly allowed writing `boot` here: `lk2nd-msm8952.img` (md5 44688c9867197a65dd35ee0f2f4668e7) flashed to boot; vendor = rebuilt `vendor_shamrock.img` (patched msm.ko); userdata re-made ext4; system = Lineage GSI flash started (log `flash_system_aa8.log` in the session scratchpad). The pmOS data on it is gone. | yes (owner said so on 2026-11-12) |
| a6c0d062 | pmOS (kernel-port notes) | unknown now | not stated, ask |

## Before working on a device that is not 7bedada
1. `fastboot devices` / `adb devices`: read the serial, compare with the table.
2. Ask the owner whether system, vendor and userdata of that phone may be overwritten (it wipes what is on them,
   e.g. a pmOS rootfs).
3. Add the device to this table.

## Images ready (not flashed anywhere yet)
- `build/vendor_shamrock.img` rebuilt 2026-11-12 05:11 with the patched `msm.ko` (srcversion 720725812F88CC6181F7C7B,
  verified inside the image). The previous image is kept as `build/vendor_shamrock.img.good-20261022`.
- `kernel/modules_out/.../msm/msm.ko` now holds the patched module; the old one is `msm.ko.orig-before-gemfix`.
- To use it: `fastboot -s <serial> flash vendor build/vendor_shamrock.img`, then RAM boot.
- `build/boot-android-shamrock-fgdbg.img` (2026-11-12): same ramdisk and cmdline as `boot-android-shamrock.img`
  (kept as `.good-20261022`), new kernel with a read-only FG diagnostic. RAM boot only (`fastboot -s <serial> boot ...`).
  After boot: `adb root; mount -t debugfs debugfs /sys/kernel/debug; cat /sys/kernel/debug/pmi8994_fg_state`
  prints raw monotonic SOC, profile integrity bit, "profile_matches_stock_l9300" and the SRAM 0x400..0x55f dump.
  Source: `drivers/power/supply/pmi8994_fg.c` in the kernel tree (debugfs only, no state change).

## Pending work to repeat on a newly charged device
- Deploy the patched `msm.ko` (GEM leak fix, `msm_gem_close_gpu_vm()` in `drivers/gpu/drm/msm/msm_gem.c`), built at
  `kernel/android_kernel_generalmobile_shamrock/drivers/gpu/drm/msm/msm.ko`; original saved as the vendor copy.
- Re-run the 10-launch GEM test (see PERF-ANDROID.md) to confirm the leak is gone.
- Log battery `capacity`, `voltage_now`, `current_now` over a few minutes (charge reporting check).

## 2026-12-16: 7bedada boots Android without a PC
- lk2nd exposes `lk2nd` (0x80000) and `boot` (0x3f80000, starts after lk2nd), so `fastboot flash boot` from lk2nd
  does not touch lk2nd. Flashed `build/boot-android-shamrock-fgdbg.img` (md5 dfb1425a5cfaa6a51392a1732147d629) to boot;
  a plain reboot came up in Android (kernel #32, boot_completed=1). Owner allowed this.
- Vendor on 7bedada = rebuilt image with the health HAL fix (CHARGING-ANDROID.md).
- lk2nd quirks: `getvar all` hangs lk2nd; the first fastboot command after connecting often fails, the second works.
