#!/usr/bin/env python3
"""
Patch drm_hwcomposer's prebuilt HWC3 service so its first DRM modeset is
deferred until SurfaceFlinger sends the first real frame.

The bootloader/lk2nd splash stays on the panel until the Android boot
animation is ready.  On startup HWC3 normally calls SetBestInitialMode() ->
SetConfig() with PowerMode::kOn, which commits an empty modeset and makes the
kernel shut down the bootloader scanout before any Android frame exists.

The patch:
  * skips the initial SetConfig() in SetBestInitialMode() and stages
    PowerMode::kOn instead (0x5edd8 -> branch to 0x5ee20);
  * makes SetConfig() defer while defer_commits_until_power_on_ or a staged
    power mode is active (0x5a3e4 -> new code cave at 0xbdae0);
  * extends the executable LOAD segment by 0x100 bytes so the cave is mapped.

Usage: patch_hwc_defer_initial_modeset.py <input> <output>
"""
import hashlib
import sys
from pathlib import Path

EXPECTED_INPUT_SHA256 = "9145fd9412da26449d2803d6e302b8bcdf58507b557ec02fbf3c2b733cc1743f"
EXPECTED_OUTPUT_SHA256 = "ecccbce04b4dabdba8be6ffb2e2f081a9ce3ac5eab8852ca37cf0cf7fe749abe"

PATCHES = [
    # LOAD R E p_filesz: 0x81ae0 -> 0x81be0
    (0x109, bytes.fromhex("1a"), bytes.fromhex("1b")),
    # LOAD R E p_memsz: 0x81ae0 -> 0x81be0
    (0x111, bytes.fromhex("1a"), bytes.fromhex("1b")),
    # HwcDisplay::SetConfig(): defer while commits are staged
    (0x5a3e4, bytes.fromhex("68aa4139"), bytes.fromhex("bf8d0114")),
    # HwcDisplay::SetBestInitialMode(): skip initial SetConfig()
    (0x5edd8, bytes.fromhex("e00313aa"), bytes.fromhex("12000014")),
    # New code cave: check defer_commits_until_power_on_ / staged_power_mode_
    (0xbdae0, bytes.fromhex("00" * 20),
     bytes.fromhex("68aa4139699241390801092a2848ce356c72fe17")),
]


def main():
    if len(sys.argv) != 3:
        sys.exit(f"usage: {sys.argv[0]} <input> <output>")
    src, dst = Path(sys.argv[1]), Path(sys.argv[2])
    data = bytearray(src.read_bytes())

    got = hashlib.sha256(data).hexdigest()
    if got != EXPECTED_INPUT_SHA256:
        sys.exit(f"unexpected HWC binary sha256: {got}\n"
                 f"expected {EXPECTED_INPUT_SHA256} (wrong drm_hwcomposer build?)")

    for off, old, new in PATCHES:
        cur = bytes(data[off:off + len(old)])
        if cur != old:
            sys.exit(f"patch offset {off:#x}: unexpected bytes {cur.hex()} "
                     f"(expected {old.hex()})")
        data[off:off + len(new)] = new

    out_sha = hashlib.sha256(data).hexdigest()
    if out_sha != EXPECTED_OUTPUT_SHA256:
        sys.exit(f"patched HWC hash mismatch: {out_sha}")
    dst.write_bytes(data)
    dst.chmod(0o755)
    print(f"patched HWC3: {src} -> {dst} ({out_sha[:16]}...)")


if __name__ == "__main__":
    main()
