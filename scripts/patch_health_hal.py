#!/usr/bin/env python3
"""Make the db845c cuttlefish health HAL report the real battery.

The prebuilt android.hardware.health-service.cuttlefish (from com.google.cf.health.apex)
is aidl HealthImpl: it reads sysfs like the default Health, then UpdateHealthInfo()
overwrites everything with fixed values (level 85, 3600 mV, 25 C, AC+USB online,
charge counter 1900000), and getCapacity/getChargeStatus/... return constants.
Android's BatteryService therefore never saw the real battery.

Fix: in HealthImpl's vtable, point the overridden slots back to the base
aidl::...::Health implementations that live in the same binary (names from the
binary's .gnu_debugdata). Only the 7 slots below change (12 bytes).

Usage: patch_health_hal.py <in> <out>
"""
import hashlib
import struct
import sys

SRC_MD5 = "63b8de9e9454264d20aa93fb96f5af6e"
VTAB = 0x52000          # .data.rel.ro file offset == vaddr
DELTA = 54              # Health vtable slot = HealthImpl slot + 54
# slot: (HealthImpl override, Health base)
SLOTS = {
    937: (0x3DB40, 0x3EEB0),  # getChargeCounterUah
    938: (0x3DB70, 0x3F070),  # getCurrentNowMicroamps
    939: (0x3DBA0, 0x3F080),  # getCurrentAverageMicroamps
    940: (0x3DBD0, 0x3F090),  # getCapacity
    942: (0x3DC00, 0x3F260),  # getChargeStatus
    948: (0x3DC30, 0x3F6B0),  # getBatteryHealthData
    956: (0x3DAB0, 0x3E0B0),  # UpdateHealthInfo (base is a no-op)
}

src, dst = sys.argv[1], sys.argv[2]
data = bytearray(open(src, "rb").read())
if hashlib.md5(data).hexdigest() != SRC_MD5:
    sys.exit(f"{src}: unexpected md5, refusing to patch")
for slot, (impl, base) in SLOTS.items():
    off = VTAB + slot * 8
    cur = struct.unpack_from("<Q", data, off)[0]
    ref = struct.unpack_from("<Q", data, VTAB + (slot + DELTA) * 8)[0]
    if cur != impl or ref != base:
        sys.exit(f"slot {slot}: {cur:#x}/{ref:#x}, expected {impl:#x}/{base:#x}")
    struct.pack_into("<Q", data, off, base)
open(dst, "wb").write(data)
print(f"patched {len(SLOTS)} vtable slots -> {dst}")
