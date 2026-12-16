#!/bin/bash
# Build the shamrock vibrator HAL with the Android NDK (r27c). Output: out/android.hardware.vibrator-service.example
set -e
D=$(cd "$(dirname "$0")" && pwd)
NDK=${NDK:-/mnt/storage/toolchains/android-ndk-r27c}
CXX=$NDK/toolchains/llvm/prebuilt/linux-x86_64/bin/aarch64-linux-android33-clang++
GEN=$D/../../../external/vndk-v33-headers/arm64/include/generated-headers/hardware/interfaces/vibrator/aidl/android.hardware.vibrator-V2-ndk-source/gen
BN=$D/../../../external/vndk-v33-headers/arm64/include/frameworks/native/libs/binder/ndk
mkdir -p "$D/out"
"$CXX" -std=c++17 -O2 -Wall -Wno-deprecated-declarations -DBINDER_STABILITY_SUPPORT -D__ANDROID_VENDOR__ \
    -I"$BN/include_platform" -I"$BN/include_ndk" -I"$BN/include_cpp" -I"$GEN/include" \
    "$D/Vibrator.cpp" "$GEN"/android/hardware/vibrator/*.cpp \
    -static-libstdc++ -L"$D/../lights/sysroot" -lbinder_ndk -llog \
    -Wl,--gc-sections -s -o "$D/out/android.hardware.vibrator-service.example"
echo "built $D/out/android.hardware.vibrator-service.example"
