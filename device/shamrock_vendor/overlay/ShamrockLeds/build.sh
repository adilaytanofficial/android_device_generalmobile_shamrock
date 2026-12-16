#!/bin/bash
# Build the static RRO that tells LineageOS the phone has an RGB battery/notification LED.
# Needs aapt2 (AAPT2=...), framework-res.apk from the device (FRAMEWORK_RES=...) and a JDK (jarsigner).
# Signed v1-only with a local throwaway key (targetSdk 29, so v1 is accepted).
set -e
D=$(cd "$(dirname "$0")" && pwd)
: "${AAPT2:?set AAPT2}"; : "${FRAMEWORK_RES:?set FRAMEWORK_RES}"
OUT=$D/out; mkdir -p "$OUT"
rm -rf "$OUT/compiled" && mkdir "$OUT/compiled"
"$AAPT2" compile --dir "$D/res" -o "$OUT/compiled"
"$AAPT2" link -o "$OUT/unsigned.apk" -I "$FRAMEWORK_RES" --manifest "$D/AndroidManifest.xml" "$OUT"/compiled/*.flat
KS=$OUT/overlay.keystore
[ -f "$KS" ] || keytool -genkeypair -keystore "$KS" -storepass android -keypass android -alias overlay \
    -keyalg RSA -keysize 2048 -validity 10000 -dname "CN=shamrock overlay" >/dev/null 2>&1
cp "$OUT/unsigned.apk" "$OUT/ShamrockLeds.apk"
jarsigner -keystore "$KS" -storepass android -sigalg SHA256withRSA -digestalg SHA-256 "$OUT/ShamrockLeds.apk" overlay >/dev/null
echo "built $OUT/ShamrockLeds.apk"
