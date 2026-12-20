#!/vendor/bin/sh
# Minimal module set for off-mode charging (charger boot mode).
# The charger UI draws through minui/DRM, so it needs the DRM/MSM display
# stack; the battery/charger drivers and panel/backlight are built-in.
D=/vendor/lib/modules

mod() {
    /system/bin/modprobe -d $D "$1" 2>/dev/null || insmod "$D/$1.ko" 2>/dev/null
}

mod ubwc_config
mod mdt_loader
mod cec
mod drm_exec
mod drm_gpuvm
mod gpu_sched
mod drm_display_helper
mod msm

exit 0
