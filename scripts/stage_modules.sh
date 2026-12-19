#!/bin/bash
# Stage kernel modules for /vendor/lib/modules (uncompressed, flat android layout via modules.dep)
set -e
K=${W:-$(cd "$(dirname "$(readlink -f "$0")")/.." && pwd)}/kernel
SRC=$K/modules_out/lib/modules/7.1.3-shamrock+
DST=$K/vendor_modules
KVER=7.1.3-shamrock+

if [ -d "$DST" ]; then
    echo "refusing: $DST exists"; exit 1
fi
mkdir -p "$DST/lib/modules"
cp -a "$SRC" "$DST/lib/modules/$KVER"
rm -f "$DST/lib/modules/$KVER/build" "$DST/lib/modules/$KVER/source"
find "$DST/lib/modules/$KVER" -name '*.ko.zst' -print0 | while IFS= read -r -d '' f; do
    zstd -q -d --rm "$f"
done
depmod -b "$DST" -F "$K/android_kernel_generalmobile_shamrock/System.map" "$KVER"
echo "modules: $(find "$DST" -name '*.ko' | wc -l)"
