#!/bin/bash
# Build the shamrock GNSS HAL (AIDL V7) with the Android NDK (r27c).
# Output: out/android.hardware.gnss-service.example
# The generated AIDL V7 NDK headers/sources and binder NDK headers are kept in
# gen/ and include/ so this HAL builds without the Android source tree.
set -e
D=$(cd "$(dirname "$0")" && pwd)
NDK=${NDK:-/mnt/storage/toolchains/android-ndk-r27c}
CXX=$NDK/toolchains/llvm/prebuilt/linux-x86_64/bin/aarch64-linux-android33-clang++
GEN=$D/gen
mkdir -p "$D/out"
"$CXX" -std=c++17 -O2 -Wall -Wno-deprecated-declarations -Wno-unused-parameter \
    -DBINDER_STABILITY_SUPPORT -D__ANDROID_VENDOR__ -D__ANDROID_VNDK__ \
    -I"$D/include" -I"$GEN" \
    "$D/Gnss.cpp" $(find "$GEN/android" -name '*.cpp' | sort) \
    -static-libstdc++ -L"$D/../lights/sysroot" -lbinder_ndk -llog \
    -Wl,--gc-sections -s -o "$D/out/android.hardware.gnss-service.example"
echo "built $D/out/android.hardware.gnss-service.example"
