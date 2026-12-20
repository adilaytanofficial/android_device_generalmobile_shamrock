# SystemUI smali patches (Android 17 GSI)

These patches apply to the decompiled `classes2.dex` smali of the GSI's
`/system/system_ext/priv-app/SystemUI/SystemUI.apk` (LineageOS 24.0 GSI on
shamrock). They are GSI-side changes; the SystemUI APK itself is not stored in
this repository.

- `0001-disable-stacked-mobile-icon.patch`: force `MobileIconsViewModel`
  `isStackable` to return `false`, so the status bar renders separate
  `ModernStatusBarMobileView` signal icons instead of one stacked icon.
- `0002-hide-cellular-exclamation-mark.patch`: force
  `MobileIconInteractorImpl.showExclamationMarkForCellular` to return `false`,
  hiding the `!` next to the signal icon when mobile data / internet is off.

## Apply / build

Tested with `baksmali`, `smali` and `apksigner` available on the build host
(`apktool`/`zipalign` are also useful):

```bash
# 1. Extract classes2.dex from the GSI SystemUI APK and disassemble it
unzip SystemUI.apk classes2.dex -d sysui
baksmali disassemble sysui/classes2.dex -o sysui/smali2

# 2. Apply both smali patches
patch -p1 -d sysui/smali2 < patches/systemui/0001-disable-stacked-mobile-icon.patch
patch -p1 -d sysui/smali2 < patches/systemui/0002-hide-cellular-exclamation-mark.patch

# 3. Reassemble classes2.dex
smali assemble -a 35 -o sysui/classes2.dex sysui/smali2

# 4. Replace classes2.dex in a copy of the APK and re-sign
cp SystemUI.apk sysui/SystemUI_work.apk
(cd sysui && zip -u SystemUI_work.apk classes2.dex)
zipalign -f -p 4 sysui/SystemUI_work.apk sysui/SystemUI_aligned.apk
# AOSP platform testkey matching the GSI SystemUI certificate (SHA-256 c8a2e9bc...)
apksigner sign --key platform.pk8 --cert platform.x509.pem \
    --out SystemUI_patched.apk sysui/SystemUI_aligned.apk
```

Install on a rooted device (root/system_ext must be remounted rw), then restart
only SystemUI; no reboot is needed:

```bash
adb push SystemUI_patched.apk /data/local/tmp/SystemUI_patched.apk
adb shell 'mount -o rw,remount /; \
  cp /data/local/tmp/SystemUI_patched.apk /system/system_ext/priv-app/SystemUI/SystemUI.apk; \
  chmod 644 /system/system_ext/priv-app/SystemUI/SystemUI.apk; \
  chown root:root /system/system_ext/priv-app/SystemUI/SystemUI.apk; \
  killall com.android.systemui'
```

Keep the original `SystemUI.apk`, `SystemUI.odex` and `SystemUI.vdex` backed up
before replacing the GSI file (`/data/local/tmp/sysui_bak` on the test device).

Device verification: two separate signal icons work with two SIMs; with mobile
data disabled and no active default network, the status bar signal icon has no
`!` overlay. See `docs/CELLULAR-DSDS-STATUS.md`.
