#!/bin/bash
# Build the 7.1.3 kernel (Image.gz, shamrock dtb, modules) and stage the modules for /vendor.
# Needs: aarch64-linux-gnu-gcc (the shipped kernel was built with GCC 16), make, bc, flex, bison,
# libssl/libelf headers, zstd, depmod (kmod).
# Usage: scripts/build_kernel.sh [-j N]
set -e
W=${W:-$(cd "$(dirname "$(readlink -f "$0")")/.." && pwd)}
K=$W/kernel/android_kernel_generalmobile_shamrock
J=${2:-$(nproc)}
[ "$1" = "-j" ] || J=$(nproc)
M="make -C $K ARCH=arm64 CROSS_COMPILE=${CROSS_COMPILE:-aarch64-linux-gnu-} -j$J"

[ -f "$K/.config" ] || $M shamrock_a17_defconfig
$M Image.gz qcom/msm8952-generalmobile-shamrock.dtb modules

rm -rf "$W/kernel/modules_out"
$M modules_install INSTALL_MOD_PATH="$W/kernel/modules_out" INSTALL_MOD_STRIP=1

# stage_modules.sh refuses to overwrite; keep the previous tree as a backup
if [ -d "$W/kernel/vendor_modules" ]; then
    rm -rf "$W/kernel/vendor_modules.prev"
    mv "$W/kernel/vendor_modules" "$W/kernel/vendor_modules.prev"
fi
bash "$W/scripts/stage_modules.sh"
echo "kernel done: $K/arch/arm64/boot/Image.gz"
