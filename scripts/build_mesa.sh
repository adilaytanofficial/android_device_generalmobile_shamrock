#!/bin/bash
# Build Mesa (freedreno, EGL/GLES for Android) with the NDK for shamrock (Adreno 405).
# Output: external/mesa-build/out-<abi>/  (libEGL_mesa.so, libGLESv{1_CM,2}_mesa.so, libgallium-*.so)
set -e
W=${W:-$(cd "$(dirname "$(readlink -f "$0")")/.." && pwd)}
SRC=$W/external/mesa-src
MESA=$SRC/mesa-26.2.6
DRM=$SRC/libdrm-2.4.125
NDK=${NDK:-/mnt/storage/toolchains/android-ndk-r27c}
TC=$NDK/toolchains/llvm/prebuilt/linux-x86_64/bin
API=34
B=$W/external/mesa-build

build_abi() {
    local abi=$1 triple=$2 cpu=$3 clangtriple=$4
    local P=$B/prefix-$abi
    local CROSS=$B/cross-$abi.txt
    cat > $CROSS <<CF
[binaries]
c = '$TC/${clangtriple}${API}-clang'
cpp = '$TC/${clangtriple}${API}-clang++'
ar = '$TC/llvm-ar'
strip = '$TC/llvm-strip'
pkg-config = '/usr/bin/pkg-config'

[built-in options]
c_args = ['-O2']
c_link_args = ['-static-libstdc++']
cpp_link_args = ['-static-libstdc++']
cpp_args = ['-O2']
pkg_config_path = '$P/lib/pkgconfig'

[properties]
needs_exe_wrapper = true
pkg_config_libdir = '$P/lib/pkgconfig'

[host_machine]
system = 'android'
cpu_family = '$cpu'
cpu = '$cpu'
endian = 'little'
CF
    # libdrm, static (no runtime dependency on the device's libdrm version)
    if [ ! -f $P/lib/libdrm.a ]; then
        rm -rf $B/drm-$abi
        meson setup $B/drm-$abi $DRM --cross-file $CROSS --prefix=$P --libdir=lib \
            -Ddefault_library=static -Dintel=disabled -Dradeon=disabled -Damdgpu=disabled \
            -Dnouveau=disabled -Dvmwgfx=disabled -Dfreedreno=enabled -Dvc4=disabled \
            -Detnaviv=disabled -Dexynos=disabled -Domap=disabled -Dtegra=disabled \
            -Dcairo-tests=disabled -Dman-pages=disabled -Dvalgrind=disabled -Dtests=false \
            -Dinstall-test-programs=false
        ninja -C $B/drm-$abi install
    fi
    rm -rf $B/mesa-$abi
    meson setup $B/mesa-$abi $MESA --cross-file $CROSS --prefix=$P --libdir=lib \
        --buildtype=release -Db_ndebug=true \
        -Dplatforms=android -Dplatform-sdk-version=$API -Dandroid-stub=true \
        -Dandroid-libbacktrace=disabled \
        -Dgallium-drivers=freedreno -Dvulkan-drivers= -Dfreedreno-kmds=msm \
        -Degl=enabled -Dgles1=enabled -Dgles2=enabled -Dglx=disabled -Dgbm=disabled \
        -Dopengl=true -Dllvm=disabled -Dshared-llvm=disabled -Dxmlconfig=disabled \
        -Dzstd=disabled -Dexpat=disabled -Dvalgrind=disabled -Dlibunwind=disabled \
        -Dlmsensors=disabled -Dbuild-tests=false -Dtools= \
        -Degl-lib-suffix=_mesa -Dgles-lib-suffix=_mesa \
        -Dcpp_rtti=false
    ninja -C $B/mesa-$abi
    rm -rf $B/out-$abi; mkdir -p $B/out-$abi
    find $B/mesa-$abi/src -name "*.so" -newer $CROSS -exec cp -L {} $B/out-$abi/ \;
    $TC/llvm-strip --strip-unneeded $B/out-$abi/*.so
    ls -la $B/out-$abi
}

case "${1:-all}" in
  arm64) build_abi arm64 aarch64-linux-android aarch64 aarch64-linux-android ;;
  arm)   build_abi arm arm-linux-androideabi arm armv7a-linux-androideabi ;;
  all)   build_abi arm64 aarch64-linux-android aarch64 aarch64-linux-android
         build_abi arm arm-linux-androideabi arm armv7a-linux-androideabi ;;
esac
