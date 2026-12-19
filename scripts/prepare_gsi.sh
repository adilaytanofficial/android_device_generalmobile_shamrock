#!/bin/bash
# Make a GSI system.img writable and fit for shamrock, preserving all ownership,
# modes, capabilities and SELinux labels (in-place ext4 edits, no re-packing):
#  - unshare deduplicated blocks (shared_blocks makes the fs read-only)
#  - grow to the system partition size
#  - comment out reboot_on_failure in init rc files
set -e
SRC=${1:?usage: prepare_gsi.sh <gsi system.img> <out.img>}
OUT=${2:?}
W=${W:-$(cd "$(dirname "$(readlink -f "$0")")/.." && pwd)}
TMP=$W/build/gsi_rc_$$
SZ_BLOCKS=786432   # 3 GiB / 4K, partition p18 is 3221453312 bytes

mkdir -p "$TMP"
cp --sparse=always "$SRC" "$OUT"
truncate -s $(( SZ_BLOCKS * 4096 )) "$OUT"
e2fsck -fy -E unshare_blocks "$OUT" >/dev/null 2>&1 || true
resize2fs "$OUT" ${SZ_BLOCKS} >/dev/null 2>&1
dumpe2fs -h "$OUT" 2>/dev/null | grep -E "^Filesystem features" 

# Patch rc files in place
for dir in /system/etc/init /system/etc/init/hw; do
    for f in $(debugfs -R "ls -p $dir" "$OUT" 2>/dev/null | awk -F/ '$6 ~ /\.rc$/ {print $6}'); do
        p="$dir/$f"
        debugfs -R "dump $p $TMP/x.rc" "$OUT" >/dev/null 2>&1
        grep -q "^\s*reboot_on_failure" "$TMP/x.rc" || continue
        sed -i 's/^\(\s*\)reboot_on_failure/\1# reboot_on_failure/' "$TMP/x.rc"
        # capture metadata, replace file, restore metadata
        mode=$(debugfs -R "stat $p" "$OUT" 2>/dev/null | awk '/Mode:/{print $4; exit}')
        label=$(debugfs -R "ea_get $p security.selinux" "$OUT" 2>/dev/null | tr -d '\0' | tail -1)
        [ -n "$label" ] || label=u:object_r:system_file:s0  # newer debugfs prints nothing usable here
        debugfs -w -R "rm $p" "$OUT" >/dev/null 2>&1
        debugfs -w -f - "$OUT" >/dev/null 2>&1 <<EOF
cd $dir
write $TMP/x.rc $f
sif $p mode 0100$mode
sif $p uid 0
sif $p gid 0
ea_set $p security.selinux "$label"
EOF
        echo "patched $p ($label)"
    done
done
e2fsck -fn "$OUT" >/dev/null 2>&1 && echo "fsck ok" || echo "fsck reported issues"
ls -la "$OUT"
