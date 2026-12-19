#!/bin/bash
# Measure real on-screen fps of one gesture: counts vsyncs that got a new MDP commit.
# Needs adb root (Developer options -> Rooted debugging, then `adb root`).
# Usage: tools/perf/measure.sh <name> <x1> <y1> <x2> <y2> <ms>
#   drawer (1080p):  tools/perf/measure.sh drawer 540 1750 540 500 300
#   shade  (1080p):  tools/perf/measure.sh shade  540 10 540 1300 300
set -e
D=$(cd "$(dirname "$(readlink -f "$0")")" && pwd)
NAME=${1:?name}; shift
adb push -q "$D/drag3.sh" /data/local/tmp/drag3.sh
adb shell sh /data/local/tmp/drag3.sh "$@"
adb pull -q /data/local/tmp/drag.txt "/tmp/drag-$NAME.txt"
python3 "$D/score.py" "/tmp/drag-$NAME.txt" "$NAME"
