#!/vendor/bin/sh
# Load kernel modules for shamrock (MSM8952 / GM5 Plus).
# modprobe is tried first (resolves deps automatically).
# If modules.softdep is malformed modprobe prints a warning but we fall back
# to an explicit ordered insmod list that satisfies all known dependencies.
D=/vendor/lib/modules

mod() {
    /system/bin/modprobe -d $D "$1" 2>/dev/null || insmod "$D/$1.ko" 2>/dev/null
}

# --- DRM / GPU (msm deps first) ---
mod ubwc_config
mod mdt_loader
mod cec
mod drm_exec
mod drm_gpuvm
mod gpu_sched
mod drm_display_helper
mod msm

# --- Remoteproc (needed by touch, WiFi, modem) ---
mod qcom_common
mod qcom_pil_info
mod qcom_wcnss_pil
mod wcnss_ctrl
mod qcom_q6v5_mss
mod qcom_q6v5_pas

# --- Touchscreen ---
mod goodix_ts
mod himax_hx852x

# --- WiFi ---
mod wcn36xx

# --- Audio ---
mod q6afe
mod q6asm
mod q6adm
mod q6routing
mod q6asm_dai
mod q6afe_dai
mod snd_soc_msm8916_analog
mod snd_soc_msm8916_digital
mod snd_soc_aw8738
mod snd_soc_lpass_apq8016
mod snd_soc_apq8016_sbc

# --- Misc ---
mod typec
mod zram
mod venus_core
mod venus_dec
mod venus_enc
mod pm8xxx_vibrator
mod qcom_spmi_haptics
mod leds_qcom_lpg
mod qcom_rng
mod evdev
mod uhid
mod uinput
mod tun
# rmnet: QMAP mux links on rmnet_ipa0 for mobile data (qrild creates rmnet_data0)
mod rmnet

exit 0
