#!/bin/bash
# Build the shamrock sensors HAL with the Android NDK (r27c).
# Output: out/android.hardware.sensors-service.example
# Uses the V1 NDK sources from the VNDK headers, retagged as V2: V2 only adds constants
# (RUNTIME_SENSORS_HANDLE_*), wire format is identical; the framework matrix wants 2-3.
set -e
D=$(cd "$(dirname "$0")" && pwd)
NDK=${NDK:-/mnt/storage/toolchains/android-ndk-r27c}
CXX=$NDK/toolchains/llvm/prebuilt/linux-x86_64/bin/aarch64-linux-android33-clang++
H=$D/../../../external/vndk-v33-headers/arm64/include
HI=$H/generated-headers/hardware/interfaces
BN=$H/frameworks/native/libs/binder/ndk
mkdir -p "$D/out"
rm -rf "$D/out/gen" && mkdir -p "$D/out/gen"
cp -r "$HI/sensors/aidl/android.hardware.sensors-V1-ndk-source/gen/." "$D/out/gen/sensors"
V2HASH=8cdc9f2ea08fd57e6c60a600fea28a51a2ff12f9  # aidl_api/android.hardware.sensors/2/.hash
sed -i -e 's/static const int32_t version = 1;/static const int32_t version = 2;/' \
       -e "s/hash = \"c38c6b75e592ba5a6400b6348ad7f27db3064410\"/hash = \"$V2HASH\"/" \
       "$D/out/gen/sensors/include/aidl/android/hardware/sensors/ISensors.h"
grep -q "version = 2" "$D/out/gen/sensors/include/aidl/android/hardware/sensors/ISensors.h"
FMQ=$HI/common/fmq/aidl/android.hardware.common.fmq-V1-ndk-source/gen
COM=$HI/common/aidl/android.hardware.common-V2-ndk-source/gen
"$CXX" -std=c++17 -O2 -Wall -Wno-deprecated-declarations -DBINDER_STABILITY_SUPPORT -D__ANDROID_VENDOR__ \
    -I"$BN/include_platform" -I"$BN/include_ndk" -I"$BN/include_cpp" \
    -I"$D/out/gen/sensors/include" -I"$FMQ/include" -I"$COM/include" \
    "$D/Sensors.cpp" "$D"/out/gen/sensors/android/hardware/sensors/*.cpp \
    "$FMQ"/android/hardware/common/fmq/*.cpp "$COM"/android/hardware/common/*.cpp \
    -static-libstdc++ -L"$D/../lights/sysroot" -lbinder_ndk -llog \
    -Wl,--gc-sections -s -o "$D/out/android.hardware.sensors-service.example"
echo "built $D/out/android.hardware.sensors-service.example"
