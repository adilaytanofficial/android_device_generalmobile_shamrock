#!/bin/bash
# Build /vendor for shamrock from the Linaro db845c Android 15 vendor (Mesa freedreno,
# minigbm, drm_hwcomposer) plus shamrock config, firmware and 7.1.3 kernel modules.
set -e
W=/mnt/storage/android17_shamrock
DB=$W/prebuilt-vendor/db845c/vendor_x
OUT=$W/build/vendor_shamrock_$(date +%Y%m%d_%H%M%S)
IMG=$W/build/vendor_shamrock.img
KVER=7.1.3-shamrock+

mkdir -p "$W/build"
cp -a "$DB" "$OUT"
ln -sfn "$OUT" "$W/build/vendor_shamrock.latest"

# Drop db845c-only bits
rm -f "$OUT/etc/init/init.db845c.rc" "$OUT/etc/init/init.db845c.usb.rc" \
      "$OUT/etc/init/dlkm_loader.rc" "$OUT/etc/init/bdaddr.rc" "$OUT/etc/init/ethaddr.rc" \
      "$OUT/etc/fstab.db845c" "$OUT/etc/init/android.hardware.boot@1.2-service.rc" \
      "$OUT/etc/vintf/manifest/android.hardware.boot@1.2.xml"
# db845c vendor APEXes target VanillaIceCream dev SDK and crash system_server
rm -f "$OUT"/apex/*.apex
rm -rf "$OUT/firmware/ath10k" "$OUT/firmware/ath11k" "$OUT/firmware/qca" \
       "$OUT/firmware/lt9611uxc_fw.bin" "$OUT/firmware/LICENSE.Lontium"
mkdir -p "$OUT/firmware/qcom"

# Shamrock firmware (Adreno 405 uses a420 microcode, Venus)
cp -a "$W/vendor_root/firmware/." "$OUT/firmware/"
cp -a "$W/vendor_root/firmware/a420_pfp.fw" "$W/vendor_root/firmware/a420_pm4.fw" "$OUT/firmware/qcom/"

# Kernel modules (db845c has a symlink to /vendor_dlkm here; shamrock has no vendor_dlkm)
rm -f "$OUT/lib/modules"
mkdir -p "$OUT/lib/modules"
cp -a "$W/kernel/vendor_modules/lib/modules/$KVER/." "$OUT/lib/modules/"

# Input
mkdir -p "$OUT/usr/keylayout" "$OUT/usr/idc"
cp -a "$W/vendor_root/usr/keylayout/." "$OUT/usr/keylayout/"

# Shamrock config
cp "$W/device/shamrock_vendor/fstab.shamrock" "$OUT/etc/fstab.shamrock"
cp "$W/device/shamrock_vendor/init.shamrock.rc" "$OUT/etc/init/init.shamrock.rc"
cp "$W/device/shamrock_vendor/ueventd.rc" "$OUT/etc/ueventd.rc"
cp "$W/device/shamrock_vendor/Goodix_Capacitive_TouchScreen.idc" "$OUT/usr/idc/"
cp "$W/device/shamrock_vendor/load_shamrock_modules.sh" "$OUT/bin/load_shamrock_modules.sh"
chmod 0755 "$OUT/bin/load_shamrock_modules.sh"
python3 "$W/scripts/patch_vendor_prop.py" "$OUT/build.prop" "$W/device/shamrock_vendor/vendor.prop"

# File contexts for labelling
FC=$W/build/vendor_file_contexts.all
cat "$W/build/plat_file_contexts" "$OUT/etc/selinux/vendor_file_contexts" > "$FC"
cat >> "$FC" <<'EOF'
/vendor/lib/modules(/.*)?           u:object_r:vendor_kernel_modules:s0
/vendor/firmware(/.*)?              u:object_r:vendor_firmware_file:s0
/vendor/etc/fstab\.shamrock         u:object_r:vendor_configs_file:s0
/vendor/bin/load_shamrock_modules\.sh u:object_r:vendor_toolbox_exec:s0
EOF

SIZE=524083200
rm -f "$IMG"
mke2fs.android -t ext4 -b 4096 -L vendor -O ^has_journal,^metadata_csum "$IMG" $(( SIZE / 4096 )) >/dev/null
e2fsdroid -e -T 1792000000 -a /vendor -S "$FC" -f "$OUT" "$IMG"
e2fsck -fn "$IMG" >/dev/null 2>&1 && echo "fsck ok"
ls -la "$IMG"
