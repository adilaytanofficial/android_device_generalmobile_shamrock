#!/vendor/bin/sh
# Start the audio HAL only once the ASoC card exists and its front ends are routed.
# The db845c HAL picks the first card whose pcm device 0 can be queried
# (pcm_params_get on cards 0..7). With qdsp6 DPCM a front end (MultiMedia1) cannot
# be opened while no back end is connected, so with the default (all routes off)
# card 0 was skipped -> mixer_open(7) failed -> no primary module, no sound at all.
# The card itself only appears once the ADSP is up (~20 s after boot).
i=0
while [ ! -e /dev/snd/controlC0 ] && [ $i -lt 600 ]; do sleep 0.1; i=$((i+1)); done
/system/bin/tinymix -D 0 "PRI_MI2S_RX Audio Mixer MultiMedia1" 1
/system/bin/tinymix -D 0 "MultiMedia2 Mixer TERT_MI2S_TX" 1
setprop vendor.shamrock.audio ready
