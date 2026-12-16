#!/bin/bash
# Build audio.primary.shamrock.so (32-bit, the audio HAL service is 32-bit) with the NDK.
# Derived from AOSP device/linaro/dragonboard/audio (db845c HAL) with per-device mixer paths.
# sysroot/lib holds the device's libtinyalsa/libaudioroute/libcutils, used for linking only.
set -e
D=$(cd "$(dirname "$0")" && pwd)
NDK=${NDK:-/mnt/storage/toolchains/android-ndk-r27c}
CC=$NDK/toolchains/llvm/prebuilt/linux-x86_64/bin/armv7a-linux-androideabi30-clang
mkdir -p "$D/out"
"$CC" -shared -fPIC -O2 -Wall -Wno-unused-parameter -Wno-unused-function \
    -I"$D" -I"$D/include" \
    "$D/audio_hw.c" "$D/fir_filter.c" "$D/aec_stub.c" \
    -L"$D/sysroot/lib" -ltinyalsa -laudioroute -lcutils -llog -lm \
    -Wl,-soname,audio.primary.shamrock.so -Wl,--no-undefined \
    -o "$D/out/audio.primary.shamrock.so"
echo "built $D/out/audio.primary.shamrock.so"
