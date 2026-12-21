#!/bin/bash
# Build /vendor for shamrock from the Linaro db845c Android 15 vendor (Mesa freedreno,
# minigbm, drm_hwcomposer) plus shamrock config, firmware and 7.1.3 kernel modules.
set -e
W=${W:-$(cd "$(dirname "$(readlink -f "$0")")/.." && pwd)}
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
      "$OUT/etc/vintf/manifest/android.hardware.boot@1.2.xml" \
      "$OUT/etc/init/android.hardware.camera.provider@2.4-external-service.rc" \
      "$OUT/etc/init/android.hardware.cas@1.2-service.rc" \
      "$OUT/etc/vintf/manifest/android.hardware.cas@1.2-service.xml"
# db845c vendor APEXes target VanillaIceCream dev SDK and crash system_server
rm -f "$OUT"/apex/*.apex
rm -rf "$OUT/firmware/ath10k" "$OUT/firmware/ath11k" "$OUT/firmware/qca" \
       "$OUT/firmware/lt9611uxc_fw.bin" "$OUT/firmware/LICENSE.Lontium"
mkdir -p "$OUT/firmware/qcom"

# Shamrock firmware (Adreno 405 uses a420 microcode, Venus)
cp -a "$W/vendor_root/firmware/." "$OUT/firmware/"
cp -a "$W/vendor_root/firmware/a420_pfp.fw" "$W/vendor_root/firmware/a420_pm4.fw" "$OUT/firmware/qcom/"

# Stock modem/adsp/wcnss firmware lives on the modem (vfat) and persist partitions,
# mounted at /mnt/vendor/{modem,persist} by init.shamrock.rc. Symlink it into
# /vendor/firmware like pmOS msm-firmware-loader does.
while read -r f; do
    ln -sf "/mnt/vendor/modem/image/$f" "$OUT/firmware/$f"
done < "$W/device/shamrock_vendor/fw_modem_links.txt"
# wireless-regdb (signed, ISC): without it cfg80211 stays in world regdomain 00 and
# ignores the country code, so most 5 GHz channels are "no IR"
cp -a "$W/device/shamrock_vendor/firmware/regulatory.db" "$W/device/shamrock_vendor/firmware/regulatory.db.p7s" "$OUT/firmware/"
mkdir -p "$OUT/firmware/wlan/prima"
ln -sf /mnt/vendor/persist/WCNSS_qcom_wlan_nv.bin "$OUT/firmware/wlan/prima/WCNSS_qcom_wlan_nv.bin"
ln -sf /mnt/vendor/persist/WCNSS_qcom_wlan_nv.bin "$OUT/firmware/WCNSS_qcom_wlan_nv.bin"
# Sensor registry for the ADSP sensor manager: qcom_sns_reg (kernel) loads it as firmware
# qcom/sensors/sns.reg and serves it over QMI (service 271). Per-device file on persist.
mkdir -p "$OUT/firmware/qcom/sensors"
ln -sf /mnt/vendor/persist/sensors/sns.reg "$OUT/firmware/qcom/sensors/sns.reg"

# Kernel modules (db845c has a symlink to /vendor_dlkm here; shamrock has no vendor_dlkm)
rm -f "$OUT/lib/modules"
mkdir -p "$OUT/lib/modules"
# Kernel modules — use the most recent installed modules tree.
# modules_out is populated by `make modules_install INSTALL_MOD_PATH=...`
# Fall back to the last known-good backup if modules_out is empty.
_MOD_SRC=""
for _d in "$W/kernel/modules_out" "$W/kernel/vendor_modules.old.1792540257" "$W/kernel/vendor_modules"; do
    if [ -n "$(find "$_d/lib/modules/$KVER/kernel" -name '*.ko' -maxdepth 5 2>/dev/null | head -1)" ]; then
        _MOD_SRC="$_d"; break
    fi
done
[ -n "$_MOD_SRC" ] || { echo "ERROR: no kernel modules found for $KVER"; exit 1; }
echo "Using kernel modules from: $_MOD_SRC"
cp -a "$_MOD_SRC/lib/modules/$KVER/." "$OUT/lib/modules/"
# Create flat symlinks in /vendor/lib/modules/ using RELATIVE paths so they work on-device.
# The kernel/  subtree is preserved for modprobe -d; the flat links let insmod fallback work.
(cd "$OUT/lib/modules" && find kernel -name '*.ko' | while read rel; do
    base=$(basename "$rel")
    # Skip if a real file with that name already exists at the flat level
    [ -e "$base" ] || ln -sf "$rel" "$base"
done)

# Audio policy (MSM8952 / APQ8016 primary + BT SCO + USB + submix)
mkdir -p "$OUT/etc"
cp "$W/device/shamrock_vendor/audio/audio_policy_configuration.xml" "$OUT/etc/audio_policy_configuration.xml"
cp "$W/device/shamrock_vendor/audio/mixer_paths.xml" "$OUT/etc/mixer_paths.xml"
# Audio HAL: db845c HAL + speaker/headphone/earpiece and builtin/headset mic paths (NDK build).
AH=$W/device/shamrock_vendor/audio_hal
[ -f "$AH/out/audio.primary.shamrock.so" ] || "$AH/build.sh"
install -m 0644 "$AH/out/audio.primary.shamrock.so" "$OUT/lib/hw/audio.primary.shamrock.so"

# Input
mkdir -p "$OUT/usr/keylayout" "$OUT/usr/idc"
cp -a "$W/vendor_root/usr/keylayout/." "$OUT/usr/keylayout/"

# Hardware permissions (telephony, wifi, sensors, camera, etc.)
mkdir -p "$OUT/etc/permissions"
cp -a "$W/vendor_root/etc/permissions/." "$OUT/etc/permissions/"

# Shamrock config
cp "$W/device/shamrock_vendor/fstab.shamrock" "$OUT/etc/fstab.shamrock"
cp "$W/device/shamrock_vendor/init.shamrock.rc" "$OUT/etc/init/init.shamrock.rc"
install -D -m 0644 "$W/device/shamrock_vendor/charger/init.charger.rc" "$OUT/etc/init/charger/init.charger.rc"
cp "$W/device/shamrock_vendor/ueventd.rc" "$OUT/etc/ueventd.rc"
cp "$W/device/shamrock_vendor/Goodix_Capacitive_TouchScreen.idc" "$OUT/usr/idc/"
cp "$W/device/shamrock_vendor/load_shamrock_modules.sh" "$OUT/bin/load_shamrock_modules.sh"
chmod 0755 "$OUT/bin/load_shamrock_modules.sh"
install -m 0755 "$W/device/shamrock_vendor/load_shamrock_charger_modules.sh" "$OUT/bin/load_shamrock_charger_modules.sh"
install -m 0755 "$W/device/shamrock_vendor/start_shamrock_rproc.sh" "$OUT/bin/start_shamrock_rproc.sh"
install -m 0755 "$W/device/shamrock_vendor/shamrock_audio_init.sh" "$OUT/bin/shamrock_audio_init.sh"
# audio HAL is started by init.shamrock.rc once the sound card is ready
grep -q "^    disabled" "$OUT/etc/init/android.hardware.audio.service.rc" || \
    sed -i '/^service vendor.audio-hal /a\    disabled' "$OUT/etc/init/android.hardware.audio.service.rc"
# Static RRO: LineageOS LED capabilities (RGB battery + notification LED). Prebuilt by
# device/shamrock_vendor/overlay/ShamrockLeds/build.sh (needs aapt2).
install -D -m 0644 "$W/device/shamrock_vendor/overlay/ShamrockLeds.apk" "$OUT/overlay/ShamrockLeds.apk"
# Static RRO for android: auto-brightness curve (the GSI has none). Prebuilt by overlay/ShamrockFrameworks/build.sh.
install -D -m 0644 "$W/device/shamrock_vendor/overlay/ShamrockFrameworks.apk" "$OUT/overlay/ShamrockFrameworks.apk"
python3 "$W/scripts/patch_vendor_prop.py" "$OUT/build.prop" "$W/device/shamrock_vendor/vendor.prop"
# Upstream drm_hwcomposer HWC3 (AIDL composer3 V5), built in the drm_hwcomposer CI "aospless" container
# (registry.freedesktop.org/drm-hwcomposer/drm-hwcomposer/ubuntu/x86_64_aospless); replaces db845c's HIDL 2.3 HWC.
H=$W/prebuilt-vendor/hwc3
# Defer HWC3's initial modeset until SurfaceFlinger's first frame so the
# kernel keeps the lk2nd/bootloader splash on screen without an extra splash.
python3 "$W/scripts/patch_hwc_defer_initial_modeset.py" \
    "$H/android.hardware.composer.hwc3-service.drm" \
    "$OUT/bin/hw/android.hardware.composer.hwc3-service.drm"
chmod 0755 "$OUT/bin/hw/android.hardware.composer.hwc3-service.drm"
install -m 0644 "$H/hwc3-drm.rc" "$OUT/etc/init/"
install -m 0644 "$H/hwc3-drm.xml" "$OUT/etc/vintf/manifest/"
install -m 0644 "$H"/android.hardware.*-ndk.so "$OUT/lib64/"
rm -f "$OUT/etc/init/android.hardware.graphics.composer@2.3-service.rc"
python3 - "$OUT/etc/vintf/manifest.xml" <<'PY'
import re,sys
p=sys.argv[1]; s=open(p).read()
s2=re.sub(r'\s*<hal format="hidl">\s*<name>android.hardware.graphics.composer</name>.*?</hal>','',s,flags=re.S)
assert s2!=s, "composer@2.3 entry not found"; open(p,'w').write(s2)
PY
# odm identity: db845c leftovers -> shamrock (ro.product.device is taken from odm first, see vendor.prop)
sed -i -e 's/^ro.product.odm.brand=.*/ro.product.odm.brand=GeneralMobile/' -e 's/^ro.product.odm.device=.*/ro.product.odm.device=shamrock/' \
    -e 's/^ro.product.odm.manufacturer=.*/ro.product.odm.manufacturer=General Mobile/' -e 's/^ro.product.odm.model=.*/ro.product.odm.model=GM 5 Plus/' \
    -e 's/^ro.product.odm.name=.*/ro.product.odm.name=shamrock/' "$OUT/odm/etc/build.prop"

# Health + thermal HALs extracted from the db845c vendor APEXes (APEXes themselves
# target the VanillaIceCream dev SDK and crash system_server, so ship them flat)
cp -a "$W/prebuilt/apex_hals/." "$OUT/"
# Cuttlefish health HAL overwrites the real battery with fixed values (85%, 3600 mV, 25 C);
# repoint its overrides to the base Health implementation (see the script).
python3 "$W/scripts/patch_health_hal.py" \
    "$W/prebuilt/apex_hals/bin/hw/android.hardware.health-service.cuttlefish" \
    "$OUT/bin/hw/android.hardware.health-service.cuttlefish"
# Bluetooth HAL soft-blocks hci0 before binding the user channel, which this kernel refuses (-ERFKILL).
python3 "$W/scripts/patch_bt_hal.py" \
    "$W/prebuilt-vendor/db845c/vendor_x/bin/hw/android.hardware.bluetooth-service.default" \
    "$OUT/bin/hw/android.hardware.bluetooth-service.default"

# minigbm aligns 1080 px buffers to a 4352 B stride, which the GPU writes ~25% slower.
python3 "$W/scripts/patch_minigbm_stride.py" \
    "$W/prebuilt-vendor/db845c/vendor_x/lib64/libminigbm_gralloc_msm.so" \
    "$OUT/lib64/libminigbm_gralloc_msm.so"

# A17 compat libs (libapexsupport, libvndksupport needed by libbinder in vendor namespace)
cp -a "$W/prebuilt/a17_libs/lib64/." "$OUT/lib64/"
cp -a "$W/prebuilt/a17_libs/lib/." "$OUT/lib/"

# RIL (qrild / AIDL radio HAL)
mkdir -p "$OUT/bin/hw" "$OUT/etc/init" "$OUT/etc/vintf/manifest" "$OUT/lib64"
# db845c's device matrix asks for system-sdk "VanillaIceCream" (a codename); the GSI framework
# manifest lists numbers only (29..37), so VINTF failed and Android showed the "internal problem"
# dialog at every boot. 35 is VanillaIceCream's API level.
sed -i 's|<version>VanillaIceCream</version>|<version>35</version>|' "$OUT/etc/vintf/compatibility_matrix.xml"
if [ -f "$W/ril/qrild/android.hardware.radio-service" ]; then
    cp "$W/ril/qrild/android.hardware.radio-service" "$OUT/bin/hw/"
    chmod 0755 "$OUT/bin/hw/android.hardware.radio-service"
    cp "$W/ril/qrild/android.hardware.radio.rc" "$OUT/etc/init/"
    cp "$W/ril/qrild/android.hardware.radio.xml" "$OUT/etc/vintf/manifest/"
else
    echo "WARNING: ril/qrild not found, building vendor without the radio HAL (no modem services)" >&2
fi

# Lights HAL (panel backlight only), built with device/shamrock_vendor/lights/build.sh (NDK).
# Named *.example so the existing hal_light_default_exec file context applies.
LH=$W/device/shamrock_vendor/lights
[ -x "$LH/out/android.hardware.lights-service.example" ] || "$LH/build.sh"
install -m 0755 "$LH/out/android.hardware.lights-service.example" "$OUT/bin/hw/"
cp "$LH/android.hardware.lights-service.shamrock.rc" "$OUT/etc/init/"
cp "$LH/android.hardware.lights-service.shamrock.xml" "$OUT/etc/vintf/manifest/"
# Sensors HAL (AIDL V2) on top of the qcom_smgr IIO devices
SH=$W/device/shamrock_vendor/sensors
[ -x "$SH/out/android.hardware.sensors-service.example" ] || "$SH/build.sh"
install -m 0755 "$SH/out/android.hardware.sensors-service.example" "$OUT/bin/hw/"
cp "$SH/android.hardware.sensors-service.shamrock.rc" "$OUT/etc/init/"
cp "$SH/android.hardware.sensors-service.shamrock.xml" "$OUT/etc/vintf/manifest/"
# Vibrator HAL (AIDL V2) on the qcom_spmi_haptics force-feedback input device
VH=$W/device/shamrock_vendor/vibrator
[ -x "$VH/out/android.hardware.vibrator-service.example" ] || "$VH/build.sh"
install -m 0755 "$VH/out/android.hardware.vibrator-service.example" "$OUT/bin/hw/"
cp "$VH/android.hardware.vibrator-service.shamrock.rc" "$OUT/etc/init/"
cp "$VH/android.hardware.vibrator-service.shamrock.xml" "$OUT/etc/vintf/manifest/"
# GNSS HAL (AIDL V7) on top of QMI LOC (service 0x10) over QRTR; standalone
# satellite fixes, no SIM/data required.
GH=$W/device/shamrock_vendor/gnss
[ -x "$GH/out/android.hardware.gnss-service.example" ] || "$GH/build.sh"
install -m 0755 "$GH/out/android.hardware.gnss-service.example" "$OUT/bin/hw/"
cp "$GH/android.hardware.gnss-service.shamrock.rc" "$OUT/etc/init/"
cp "$GH/android.hardware.gnss-service.shamrock.xml" "$OUT/etc/vintf/manifest/"
# V4L2 Codec2 HAL (Android 11 HAL with private A11 libs isolated as c2p_*)
V4L2=$W/device/shamrock_vendor/v4l2_codec2/hal
install -m 0755 "$V4L2/bin/android.hardware.media.c2@1.0-service-v4l2" "$OUT/bin/hw/"
install -m 0644 "$V4L2"/lib/*.so "$OUT/lib/"
mkdir -p "$OUT/etc/seccomp_policy" "$OUT/etc/vintf/manifest"
install -m 0644 "$V4L2/etc/init/android.hardware.media.c2@1.0-service-v4l2.rc" "$OUT/etc/init/"
install -m 0644 "$V4L2/etc/media_codecs_c2.xml" "$OUT/etc/"
install -m 0644 "$V4L2/etc/seccomp_policy/android.hardware.media.c2@1.1-default-seccomp_policy" "$OUT/etc/seccomp_policy/"
install -m 0644 "$V4L2/etc/seccomp_policy/codec2.vendor.ext.policy" "$OUT/etc/seccomp_policy/"
install -m 0644 "$V4L2/etc/vintf/manifest/android.hardware.media.c2@1.0-service-v4l2.xml" "$OUT/etc/vintf/manifest/"
echo '/vendor/bin/hw/android\.hardware\.media\.c2@1\.0-service-v4l2		u:object_r:mediacodec_exec:s0' >> "$OUT/etc/selinux/vendor_file_contexts"
# Keep db845c's bionic libqrtr.so: ril/qrild/sysroot/lib64/libqrtr.so is a glibc build (needs libc.so.6)
# and copying it over broke rmtfs/tqftpserv/pd-mapper -> no modem EFS -> modem watchdog
# "stalled initialization" every ~50 s. qrild's radio-service wants the .so.1 name.
ln -sf libqrtr.so "$OUT/lib64/libqrtr.so.1"
# AIDL radio V1 NDK libraries qrild links against (platform libc++ ABI, from its sysroot);
# without them the radio service crash-looped (android.hardware.radio.config-V1-ndk.so not found).
cp -a "$W"/ril/qrild/sysroot/lib64/android.hardware.radio*-V1-ndk.so "$OUT/lib64/"
# The GNSS HAL talks QIPCRTR sockets directly to the modem's QMI LOC service.
echo "(allow hal_gnss_default self (qipcrtr_socket (read write create getattr setattr lock append map bind connect getopt setopt shutdown)))" >> "$OUT/etc/selinux/vendor_sepolicy.cil"
echo "(allow hal_gnss_default servicemanager_202504 (binder (call transfer)))" >> "$OUT/etc/selinux/vendor_sepolicy.cil"
echo "(allow hal_gnss_default system_server_202504 (binder (call transfer)))" >> "$OUT/etc/selinux/vendor_sepolicy.cil"
# The kernel's qcom_pd_mapper module already serves the PD mapper (QRTR service 0x40); do not
# register a second one from the db845c userspace pd-mapper.
sed -i 's/^    start pd_mapper$/    # start pd_mapper  (shamrock: in-kernel qcom_pd_mapper)/' "$OUT/etc/init/init.utils.rc"
grep -q "start pd_mapper  (shamrock" "$OUT/etc/init/init.utils.rc"

# Android 17 platform mapping (202504.cil) expects attributes the A15 db845c
# plat_pub_versioned.cil does not declare; declare them so secilc can compile.
while read -r t; do
    [ -n "$t" ] || continue
    grep -q "(typeattribute $t)" "$OUT/etc/selinux/plat_pub_versioned.cil" || \
        echo "(typeattribute $t)" >> "$OUT/etc/selinux/plat_pub_versioned.cil"
done < "$W/device/shamrock_vendor/sepolicy_missing_202504.txt"

# Allow surfaceflinger, graphics and radio HALs to run permissively
for dom in surfaceflinger hal_graphics_composer_default hal_graphics_allocator_default system_server vendor_init hal_radio_default rild; do
    echo "(typepermissive $dom)" >> "$OUT/etc/selinux/vendor_sepolicy.cil"
done
# precompiled policy no longer matches the platform: force on-device compile
rm -f "$OUT/etc/selinux/precompiled_sepolicy" "$OUT"/etc/selinux/precompiled_sepolicy.*.sha256

# File contexts for labelling
FC=$W/build/vendor_file_contexts.all
cat "$W/build/plat_file_contexts" "$OUT/etc/selinux/vendor_file_contexts" > "$FC"
cat >> "$FC" <<'EOF'
/vendor/lib/modules(/.*)?           u:object_r:vendor_file:s0
/vendor/firmware(/.*)?              u:object_r:vendor_file:s0
/vendor/etc/fstab\.shamrock         u:object_r:vendor_configs_file:s0
/vendor/bin/hw/android\.hardware\.health-service\.cuttlefish u:object_r:hal_health_default_exec:s0
/vendor/bin/hw/android\.hardware\.thermal-service\.example u:object_r:hal_thermal_default_exec:s0
/vendor/bin/hw/android\.hardware\.radio-service u:object_r:hal_radio_default_exec:s0
/vendor/bin/load_shamrock_modules\.sh u:object_r:vendor_file:s0
/vendor/bin/load_shamrock_charger_modules\.sh u:object_r:vendor_file:s0
/vendor/bin/start_shamrock_rproc\.sh u:object_r:vendor_file:s0
/vendor/bin/shamrock_audio_init\.sh u:object_r:vendor_file:s0
EOF

SIZE=524083200
rm -f "$IMG"
mke2fs.android -t ext4 -b 4096 -L vendor -O ^has_journal,^metadata_csum "$IMG" $(( SIZE / 4096 )) >/dev/null
e2fsdroid -e -T 1792000000 -a /vendor -S "$FC" -f "$OUT" "$IMG"
e2fsck -fn "$IMG" >/dev/null 2>&1 && echo "fsck ok"
ls -la "$IMG"
