#!/bin/bash
# Rebuild the v4l2 Codec2 HAL in an Android 11/PixelOS 11 tree and refresh
# device/shamrock_vendor/v4l2_codec2/hal.  Apply
# patches/v4l2_codec2/0001-shamrock-venus-codec2-support.patch to the tree first.
set -e
D=$(cd "$(dirname "$(readlink -f "$0")")" && pwd)
PIXELOS=${PIXELOS:-/mnt/pixelos/pixelos-11}
NINJA=$PIXELOS/prebuilts/build-tools/linux-x86/bin/ninja
"$NINJA" -C "$PIXELOS" -f out/combined-aosp_shamrock.ninja \
    android.hardware.media.c2@1.0-service-v4l2 \
    libv4l2_codec2_components \
    libv4l2_codec2_store
PIXELOS="$PIXELOS" python3 "$D/stage_from_pixelos.py" "$D/hal"
