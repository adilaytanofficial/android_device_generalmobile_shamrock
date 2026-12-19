#!/usr/bin/env bash
set -e

SERIAL="7bedada"
WORKDIR="$(cd "$(dirname "$(readlink -f "$0")")" && pwd)"

echo "=== Shamrock (GM 5 Plus) Android 17 Flashing & Boot Script ==="
echo "Target device: $SERIAL"

echo "[1/5] Waiting for fastboot device $SERIAL..."
fastboot -s "$SERIAL" wait-for-device

echo "[2/5] Device connected! Reading device info..."
fastboot -s "$SERIAL" getvar product
fastboot -s "$SERIAL" getvar lk2nd:version 2>/dev/null || true

echo "[3/5] Flashing vendor.img (500 MB) to vendor partition..."
fastboot -s "$SERIAL" flash vendor "$WORKDIR/vendor.img"

echo "[4/5] Flashing system.img (2.1 GB) to system partition..."
fastboot -s "$SERIAL" flash system "$WORKDIR/gsi/system.img"

echo "[5/5] Erasing cache for clean first boot..."
fastboot -s "$SERIAL" erase cache

echo "=== Flashing Complete! ==="
echo "Booting Android 17 via lk2nd RAM boot (preserving eMMC lk2nd)..."
fastboot -s "$SERIAL" boot "$WORKDIR/boot.img"

echo "=== Boot command sent! Monitor screen for LineageOS/Android 17 boot animation. ==="
