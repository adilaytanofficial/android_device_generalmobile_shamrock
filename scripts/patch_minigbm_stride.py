#!/usr/bin/env python3
"""Align minigbm msm buffer widths to 128 pixels instead of 64.

The db845c minigbm msm backend (msm_calculate_layout) aligns the width of
linear buffers to 64 pixels (128 only for YV12). A 1080 px RGBA window
buffer therefore gets a 1088 px = 4352 byte stride, and on MSM8952 the
Adreno 405 writes rows with that stride about 25% slower than with any
nearby stride: GMEM resolve of a full 1080x1920 frame takes 1.78 ms at
4352 B vs 1.44 ms at 4608 B, measured with GPU timestamps. 8704 B (2x)
is equally slow; 2048-9216 B otherwise all perform the same. On the
SystemUI shade the resolve went from 3.0-3.2 to 2.5-2.9 ms per frame.

Fix: make both alignment constants 128 (two instructions): 1080 -> 1152 px.

Usage: patch_minigbm_stride.py <in> <out>
"""
import hashlib
import struct
import sys

SRC_SHA256 = "d65ef65b8bc6db11"  # prefix of the db845c lib64 binary
# file offset == vaddr in this text segment
PATCHES = [
    (0xC484, 0x52800808, 0x52801008),  # mov w8, #64  -> mov w8, #128   (add)
    (0xC4C4, 0x128007E8, 0x12800FE8),  # mov w8, #-64 -> mov w8, #-128  (mask)
]

src, dst = sys.argv[1], sys.argv[2]
data = bytearray(open(src, "rb").read())
if not hashlib.sha256(data).hexdigest().startswith(SRC_SHA256):
    sys.exit(f"{src}: unexpected binary, refusing to patch")
for off, old, new in PATCHES:
    cur = struct.unpack_from("<I", data, off)[0]
    if cur != old:
        sys.exit(f"{src}: 0x{off:x} is 0x{cur:08x}, expected 0x{old:08x}")
    struct.pack_into("<I", data, off, new)
open(dst, "wb").write(data)
print(f"patched minigbm width alignment 64 -> 128: {dst}")
