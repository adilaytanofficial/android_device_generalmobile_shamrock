#!/bin/bash
# Build audio.primary.shamrock.so (32-bit, the audio HAL service is 32-bit) with the NDK.
# Derived from AOSP device/linaro/dragonboard/audio (db845c HAL) with per-device mixer paths.
# sysroot/lib holds the device's libtinyalsa/libaudioroute/libcutils, used for linking only.
set -e
D=$(cd "$(dirname "$0")" && pwd)
# The NDK may be a Linux prebuilt or the Windows-layout SDK copy (only wrappers
# missing); in the latter case use the host clang with the NDK sysroot.
NDK=${NDK:-/mnt/storage/toolchains/android-ndk-r27c}
CC=$NDK/toolchains/llvm/prebuilt/linux-x86_64/bin/armv7a-linux-androideabi30-clang
mkdir -p "$D/out"
if [ ! -x "$CC" ]; then
    HOST_MAJOR=$(/usr/bin/clang --version | sed -n 's/.*version \([0-9]*\).*/\1/p')
    for cand in /mnt/pixelos/AndroidSdk/ndk/*; do
        [ -d "$cand/toolchains/llvm/prebuilt/windows-x86_64/lib/clang/$HOST_MAJOR" ] && { NDK=$cand; break; }
    done
    PRE=$NDK/toolchains/llvm/prebuilt/windows-x86_64
    RES=$PRE/lib/clang/$HOST_MAJOR
    LLD=$(ls -d /mnt/pixelos/pixelos-11/prebuilts/clang/host/linux-x86/*/bin/ld.lld 2>/dev/null | head -1)
    [ -n "$LLD" ] || LLD=$(command -v ld.lld)
    /usr/bin/clang --target=armv7a-linux-androideabi30 \
        --sysroot="$PRE/sysroot" -resource-dir="$RES" -rtlib=compiler-rt \
        -fuse-ld="$LLD" \
        -shared -fPIC -O2 -Wall -Wno-unused-parameter -Wno-unused-function \
        -I"$D" -I"$D/include" \
        "$D/audio_hw.c" "$D/fir_filter.c" "$D/aec_stub.c" \
        -L"$D/sysroot/lib" -ltinyalsa -laudioroute -lcutils -llog -lm \
        -Wl,-soname,audio.primary.shamrock.so -Wl,--no-undefined \
        -o "$D/out/audio.primary.shamrock.so"
else
    "$CC" -shared -fPIC -O2 -Wall -Wno-unused-parameter -Wno-unused-function \
        -I"$D" -I"$D/include" \
        "$D/audio_hw.c" "$D/fir_filter.c" "$D/aec_stub.c" \
        -L"$D/sysroot/lib" -ltinyalsa -laudioroute -lcutils -llog -lm \
        -Wl,-soname,audio.primary.shamrock.so -Wl,--no-undefined \
        -o "$D/out/audio.primary.shamrock.so"
fi
echo "built $D/out/audio.primary.shamrock.so"
