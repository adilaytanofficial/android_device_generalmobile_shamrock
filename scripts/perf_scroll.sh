#!/bin/bash
# Scroll benchmark on the connected shamrock: Settings list, 10 up/down swipe pairs, then gfxinfo summary.
# Usage: perf_scroll.sh [label]   (needs adb; prints CPU/GPU caps and temps before and after)
L=${1:-run}
adb shell '
snap() {
  for p in /sys/devices/system/cpu/cpufreq/policy*; do printf "%s max=%s cur=%s | " $(basename $p) $(cat $p/scaling_max_freq) $(cat $p/scaling_cur_freq); done
  printf "gpu=%s | " $(cat /sys/class/devfreq/1c00000.gpu/cur_freq)
  for z in /sys/class/thermal/thermal_zone*; do t=$(cat $z/type); case $t in cpu*|gpu*) printf "%s=%s " $t $(( $(cat $z/temp)/1000 ));; esac; done
  echo
}
input keyevent 224; wm dismiss-keyguard
am start -W -n com.android.settings/.Settings >/dev/null 2>&1; sleep 2
dumpsys gfxinfo com.android.settings reset >/dev/null 2>&1; sleep 1
echo "load before: $(cut -d" " -f1-3 /proc/loadavg)"; snap
for i in 1 2 3 4 5 6 7 8 9 10; do input swipe 540 1500 540 400 220; sleep 0.3; input swipe 540 400 540 1500 220; sleep 0.3; done
snap
dumpsys gfxinfo com.android.settings | grep -E "Total frames|Janky frames:|50th percentile|90th percentile|99th percentile|50th gpu|90th gpu|Slow UI|Slow issue|deadline missed:"
' 2>&1 | tr -d '\r' | sed "s/^/[$L] /"
