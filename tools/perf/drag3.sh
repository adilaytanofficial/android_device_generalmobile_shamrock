# drag3.sh x1 y1 x2 y2 ms : raw ftrace only (no atrace)
T=/sys/kernel/tracing
echo 0 > $T/tracing_on; echo > $T/trace; echo 2048 > $T/buffer_size_kb
echo 1 > $T/events/drm_msm_atomic/msm_atomic_flush_commit/enable; echo 1 > $T/events/drm/drm_vblank_event/enable
echo 1 > $T/tracing_on
input swipe $1 $2 $3 $4 $5; sleep 0.9
echo 0 > $T/tracing_on
echo 0 > $T/events/drm_msm_atomic/msm_atomic_flush_commit/enable; echo 0 > $T/events/drm/drm_vblank_event/enable
cat $T/trace > /data/local/tmp/drag.txt
