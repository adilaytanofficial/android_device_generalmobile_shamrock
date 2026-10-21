#!/vendor/bin/sh
# Load the modules shamrock needs early. Others are autoloaded by ueventd modalias.
D=/vendor/lib/modules
for m in msm goodix_ts himax_hx852x qcom_common qcom_pil_info typec zram \
         qcom_wcnss_pil wcnss_ctrl wcn36xx qcom_q6v5_mss qcom_q6v5_pas \
         q6afe q6asm q6adm q6routing q6asm_dai q6afe_dai \
         snd_soc_msm8916_analog snd_soc_msm8916_digital snd_soc_aw8738 \
         snd_soc_lpass_apq8016 snd_soc_apq8016_sbc \
         venus_core venus_dec venus_enc pm8xxx_vibrator qcom_spmi_haptics \
         leds_qcom_lpg qcom_rng evdev uhid uinput tun; do
    /system/bin/modprobe -d $D $m 2>/dev/null || insmod "$D/$m.ko" 2>/dev/null
done
exit 0
