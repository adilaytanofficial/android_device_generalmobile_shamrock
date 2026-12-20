#!/bin/bash
# Build an Android boot.img for shamrock: 7.1.3 kernel + DTB + Android first-stage ramdisk.
set -e
W=${W:-$(cd "$(dirname "$(readlink -f "$0")")/.." && pwd)}
K=$W/kernel/android_kernel_generalmobile_shamrock
GKI=$W/prebuilt-vendor/db845c/gki_rd
MODS=$W/kernel/vendor_modules/lib/modules/7.1.3-shamrock+
OUT=$W/build/ramdisk_$(date +%Y%m%d_%H%M%S)
BOOT=$W/build/boot-android-shamrock.img

mkdir -p "$OUT"
cp -a "$GKI/." "$OUT/"
rm -f "$OUT/first_stage_ramdisk/fstab.db845c"
cp "$W/device/shamrock_vendor/fstab.shamrock" "$OUT/first_stage_ramdisk/fstab.shamrock"
cp "$W/device/shamrock_vendor/fstab.shamrock" "$OUT/fstab.shamrock"

# First-stage modules (only what is needed to reach the eMMC and mount system/vendor)
mkdir -p "$OUT/lib/modules"
: > "$OUT/lib/modules/modules.load"
for m in dm-bufio dm-verity erofs; do
    p=$(grep -E "/$m\.ko:" "$MODS/modules.dep" | cut -d: -f1 || true)
    [ -n "$p" ] || continue
    for dep in $p $(grep -E "^$p:" "$MODS/modules.dep" | cut -d: -f2); do
        b=$(basename "$dep")
        [ -e "$OUT/lib/modules/$b" ] || cp "$MODS/$dep" "$OUT/lib/modules/$b"
    done
done
ls "$OUT/lib/modules" | grep '\.ko$' > "$OUT/lib/modules/modules.load" || true
: > "$OUT/lib/modules/modules.dep"
for f in "$OUT"/lib/modules/*.ko; do echo "$(basename "$f"):" >> "$OUT/lib/modules/modules.dep"; done
: > "$OUT/lib/modules/modules.alias"
: > "$OUT/lib/modules/modules.softdep"

( cd "$OUT" && find . | sort | cpio -o -H newc -R 0:0 2>/dev/null | gzip -9 ) > "$W/build/ramdisk-android.cpio.gz"

cat "$K/arch/arm64/boot/Image.gz" "$K/arch/arm64/boot/dts/qcom/msm8952-generalmobile-shamrock.dtb" > "$W/build/Image.gz-dtb"

CMDLINE="earlycon clk_ignore_unused regulator_ignore_unused pd_ignore_unused \
qcom_wdt.enable=0 nowatchdog \
androidboot.hardware=shamrock androidboot.boot_devices=soc@0/7824900.mmc \
androidboot.selinux=permissive androidboot.android_dt_dir=/x \
androidboot.verifiedbootstate=orange androidboot.veritymode=disabled \
androidboot.force_normal_boot=1 lk2nd.pass-ramoops \
firmware_class.path=/vendor/firmware \
loop.max_part=7 printk.devkmsg=on \
drm_kms_helper.fbdev_emulation=0 androidboot.cont_splash_handoff=1"

mkbootimg --kernel "$W/build/Image.gz-dtb" --ramdisk "$W/build/ramdisk-android.cpio.gz" \
    --base 0x80000000 --kernel_offset 0x00008000 --ramdisk_offset 0x04000000 \
    --tags_offset 0x00000100 --pagesize 2048 --header_version 0 \
    --cmdline "$CMDLINE" -o "$BOOT"
ls -la "$BOOT" "$W/build/ramdisk-android.cpio.gz"
