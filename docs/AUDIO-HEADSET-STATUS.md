# Wired headset / headphone status

Date: 21 Dec 2026
Device: General Mobile GM 5 Plus (`shamrock`), mainline Linux 7.1.3 + LineageOS 24/Android 17 GSI

## Summary

| Item | Status | Notes |
| --- | --- | --- |
| Headphone playback (`headphones`) | ✅ | 440 Hz test tone heard on JBL Tune 160 |
| Jack insertion detection | ✅ | `SW_HEADPHONE_INSERT` via `gm-shamrock Headset Jack` (input `event5`) |
| Headset microphone detection | ❌ | `SW_MICROPHONE_INSERT` never set; Android sees `type 0x8 headphone`, `Mic Jack: Off` |
| Inline remote button | ❌ | No `KEY_PLAYPAUSE` / other key event on `event5` |
| Headset mic capture (`ADC2/INP2`) | ❌ | Manual route captured silence (RMS ~1.6) while built-in mic captured normally (RMS ~21.8) |

## What was verified

- JBL Tune 160 is a wired 3.5 mm TRRS headset with inline 1-button remote and microphone
  (not Bluetooth). It is the correct type for the 3.5 mm combo jack.
- Plugging it in:
  - kernel input device `gm-shamrock Headset Jack` reports `SW_HEADPHONE_INSERT=1`;
  - Android `dumpsys audio` shows `DeviceInfo: type:0x8 (headphone)`;
  - `tinymix` shows `Headphone Jack: On`, `Headphone Jack Switch: On`, `Mic Jack: Off`.
- Headphone path test:
  - mixer: `RX1 MIX1 INP1=RX1`, `RX2 MIX1 INP1=RX2`, `RDAC2 MUX=RX2`,
    `HPHL=Switch`, `HPHR=Switch`, `Headphone Jack Switch=1`, `Headphone Playback Volume=50`;
  - `tinyplay` 440 Hz WAV on card 0 / pcm 0: user confirmed tone is heard in the headphones.
- Capture path check:
  - built-in mic route (`ADC1 Volume=6`, `DEC1 MUX=ADC1`, `tinycap` pcm 1):
    RMS ~21.8, max ~181;
  - headset mic route (`ADC2 Volume=6`, `ADC2 MUX=INP2`, `DEC1 MUX=ADC2`, `CIC1 MUX=AMIC`,
    `tinycap` pcm 1): RMS ~1.6, max ~70 during speech — no usable microphone signal.
- Inline button test with `getevent -l /dev/input/event5`: only `SW_HEADPHONE_INSERT` 0/1 events;
  no key event at all.
- PC check (Realtek ALC887-VD, separate front HP-out and Mic jacks): only `Front Headphone Jack: on`;
  analog 3.5 mm has no brand/model ID. JBL Tune 160 model was identified from the product label/specs.

## Kernel DTB changes tested (not sufficient)

Mainline `&wcd_codec` node was missing MBHC settings; the driver logs that button detection is disabled
without them. Added to `arch/arm64/boot/dts/qcom/msm8952-generalmobile-shamrock.dts`:

```
qcom,micbias-lvl = <2800>;
qcom,mbhc-vthreshold-low = <75 150 237 450 500>;
qcom,mbhc-vthreshold-high = <75 150 237 450 500>;
```

DTB was rebuilt (preprocess + `dtc`) and a new boot image was flashed via lk2nd fastboot
(`build/boot-android-shamrock-mbhc.img`, backup `build/boot-backup-current.img` in ignored `build/`).
The running DT contains the new properties, but the headset still reports as `headphone` and the mic
does not capture.

Also tried driving the stock `cross-conn-det` / `us_eu_gpio` (TLMM line 63) manually in both states
using a small gpio-v2 chardev helper; no change in jack detection and no button event.

## Remaining hypotheses / next steps

1. Confirm the JBL headset microphone works on another phone/tablet with a 3.5 mm combo jack.
   If it works elsewhere, the headset and its TRRS pinout are fine.
2. If headset mic works elsewhere: debug the mainline PM8950 WCD analog MBHC path at kernel driver level
   (button press/release IRQ handling and `SND_JACK_HEADSET` reporting, micbias/AMIC2 path).
3. If headset mic also fails elsewhere: headset mic/contact or TRRS pinout issue.
4. A full kernel rebuild with debug logging is needed for deeper MBHC work; the DTB-only rebuild works
   with `cpp` + `dtc`, but the current environment has no `aarch64-linux-gnu-gcc` kernel toolchain.
