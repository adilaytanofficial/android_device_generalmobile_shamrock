#!/usr/bin/env python3
"""Let the db845c Bluetooth HAL open hci0 on the 7.1 kernel.

android.hardware.bluetooth-service.default (NetBluetoothMgmt) calls rfkill(1) in openHci()
to soft-block Bluetooth, then binds the HCI user channel. On this kernel hci_dev_open_sync()
refuses a soft-blocked device with -ERFKILL (no user-channel exception), so the bind failed
("Operation not possible due to RF-kill") and com.android.bluetooth aborted in
initializationComplete. Patch openHci's rfkill(1) into rfkill(0) (unblock); closeHci already
calls rfkill(0). Android runs no BlueZ, so hci0 stays down and the user channel can be bound.

Usage: patch_bt_hal.py <in> <out>
"""
import hashlib, struct, sys

SRC_MD5 = "fe805feba14650e8e6e434818ef067c2"
OFF = 0x69C8                      # openHci: mov w1, #1 ; bl rfkill  (.text vaddr == file offset)
OLD, NEW = 0x52800021, 0x52800001  # mov w1,#1 -> mov w1,#0

src, dst = sys.argv[1], sys.argv[2]
d = bytearray(open(src, "rb").read())
if hashlib.md5(d).hexdigest() != SRC_MD5:
    sys.exit(f"{src}: unexpected md5, refusing to patch")
if struct.unpack_from("<I", d, OFF)[0] != OLD:
    sys.exit("unexpected instruction at 0x69c8")
struct.pack_into("<I", d, OFF, NEW)
open(dst, "wb").write(d)
print(f"patched openHci rfkill(1)->rfkill(0) -> {dst}")
