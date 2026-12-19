#!/bin/bash
# Set up a fresh clone of this repo on a new PC:
#  - clone the kernel into kernel/android_kernel_generalmobile_shamrock
#  - download and unpack the build inputs that are not in git (db845c vendor base,
#    HWC3, firmware, HALs, plat_file_contexts) from this repo's GitHub release
# Needs: git, gh (logged in, the repos are private), zstd, tar.
set -e
W=$(cd "$(dirname "$(readlink -f "$0")")/.." && pwd)
DEVICE_REPO=bukkitcraft/android_device_generalmobile_shamrock
KERNEL_REPO=bukkitcraft/android_kernel_generalmobile_shamrock
KERNEL_BRANCH=lineage-24.0-dec
INPUTS_TAG=build-inputs-20261219
INPUTS=shamrock-build-inputs-20261219.tar.zst

cd "$W"

if [ ! -d kernel/android_kernel_generalmobile_shamrock/.git ]; then
    mkdir -p kernel
    gh repo clone "$KERNEL_REPO" kernel/android_kernel_generalmobile_shamrock -- -b "$KERNEL_BRANCH"
else
    echo "kernel already cloned"
fi

if [ ! -d prebuilt-vendor/db845c/vendor_x ]; then
    mkdir -p external/inputs
    gh release download "$INPUTS_TAG" -R "$DEVICE_REPO" -D external/inputs --clobber \
        -p "$INPUTS" -p "$INPUTS.sha256"
    (cd external/inputs && sed "s|external/inputs/||" "$INPUTS.sha256" | sha256sum -c -)
    zstd -dc "external/inputs/$INPUTS" | tar -xf -
else
    echo "build inputs already present"
fi

cat <<'EOF'

Done. Next steps (see README.md):
  kernel:  scripts/build_kernel.sh
  boot:    scripts/build_boot.sh      -> build/boot-android-shamrock.img
  vendor:  scripts/build_vendor.sh    -> build/vendor_shamrock.img
EOF
