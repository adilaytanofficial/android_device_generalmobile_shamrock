# GM 5 Plus (shamrock) — chips on the board

Sources: the stock (Android 7/8) device tree, the stock sensor registry in the phone's `persist`
partition (`sns.reg`), the mainline DTS (`msm8952-generalmobile-shamrock.dts`), live I2C/dmesg dumps in
`hardware/live/`, and the Qualcomm Snapdragon 617 spec page. "Stock only" means the stock DTS
describes the part but we have not confirmed it is fitted on our units.

| Function | Chip | Bus / address | Mainline driver | Android status |
|---|---|---|---|---|
| SoC | Qualcomm Snapdragon 617 (MSM8952): 4x Cortex-A53 up to 1.65 GHz (DTS OPP; Qualcomm says 1.5) + 4x A53 1.2 GHz | — | yes | ✅ |
| GPU | Adreno 405, 550 MHz max (OpenGL ES 3.1 per Qualcomm) | — | `msm` + Mesa freedreno | ✅ |
| Modem / DSPs | Snapdragon X8 LTE (Cat 7), Hexagon ADSP, WCNSS (Pronto) | SMD / QMI | remoteproc | 🟡 modem up, IMSI + LTE data + slot auto-detect fixed; calls/VoLTE not done; DSDS subscriptions active, data switching verification pending (see CELLULAR-DSDS-STATUS.md) |
| Video codec | Venus (H.264 / H.265 1080p) | — | `venus` | ✅ mainline Venus HFI 1xx + V4L2 Codec2 HAL: H.264/H.265 decode, H.264 encode verified via MediaCodec at 320x240, and 1080p H.264 + stereo AAC playback verified in Gallery (HEVC encode blacklisted by hardware/firmware); see `docs/VIDEO-STATUS.md` |
| Camera ISP | CAMSS (dual ISP) + CCI | — | `camss` | ❌ no camera HAL |
| RAM | 3 GB LPDDR3 933 MHz | — | — | ✅ |
| Storage | 32 GB eMMC, model `R21BMB` (maker not identified yet), HS400 | sdhc_1 | `sdhci-msm` | ✅ |
| microSD | SD 3.0 UHS-I (SDR104) | sdhc_2 | `sdhci-msm` | ✅ |
| Main PMIC | PM8950: regulators, power/volume keys, RTC, ADC, analog audio codec (WCD) | SPMI / RPM | yes | ✅ |
| Second PMIC | PMI8950: SMB charger, fuel gauge, WLED backlight, LAB/IBB panel bias, haptics, rear flash LED | SPMI | yes | ✅ (flash needs camera HAL) |
| Extra charger | TI/Qualcomm SMB1351 (parallel / fast charge) | blsp1_i2c2 @0x1d | not enabled | stock only, not probed |
| Battery | 3100 mAh Li-Po, 4.40 V max, stock fast-charge 3 A (Quick Charge 3.0) | — | `simple-battery` | ✅ (no QC) |
| Wi-Fi / BT | Qualcomm WCN3660B (confirmed via IRIS chip ID `0x0400`; 802.11a/b/g/n 1x1 2.4/5 GHz, 150 Mbit/s HT40, no 802.11ac/VHT; BT 4.1 LE; FM radio supported by stock `radio-iris` with wired headset antenna) | WCNSS | `wcn36xx`, `btqcomsmd` | ✅ Wi-Fi (HT40 only), ✅ hotspot (2.4 GHz WPA2 tested), 🟡 BT, ❌ FM (no mainline `radio-iris`) |
| Display | 5.5" 1080x1920 Dijing OTM1901A, MIPI DSI 4-lane video mode (stock DTS also has a Truly variant) | DSI0 | `panel-dijing-otm1901a` | ✅ |
| Touch | Goodix GT970 (GT911 family) | blsp1_i2c3 @0x5d | `goodix` | ✅ |
| Touch (alternates) | Synaptics DSX @0x20, Himax HX852x @0x48 | blsp1_i2c3 | in DTS | stock lists them for other production runs; not present on our units |
| Rear camera | Sony IMX258 13 MP, DW9800W focus actuator, GT24C64 EEPROM | cci_i2c0 @0x1a | `imx258` | ❌ no HAL |
| Front camera | Samsung S5K3L2 13 MP f/2.2 autofocus, BU64297 focus actuator, GT24C16 EEPROM | cci_i2c1 | none upstream | ❌ |
| Front flash | SG Micro SGM3140 | GPIO 33/128 | `leds-sgm3140` | ❌ (needs camera HAL) |
| Speaker amp | Awinic AW8738 (class K) | GPIO 38 | `aw8738` | ✅ |
| Headphone amp | TI TPA6130A2 | blsp2_i2c1 @0x60 | `tpa6130a2` | 🟡 not tested with headphones |
| USB-C controller | TI TUSB320 (stock DTS also lists Fairchild FUSB301 @0x25) | blsp2_i2c1 @0x67 | in DTS, **no driver bound** | 🟡 USB works via a dummy extcon; orientation/role detection not used |
| Notification LED | Si-En SN3193 RGB | blsp2_i2c1 @0x68 | `leds-is31fl319x` | ✅ |
| Accelerometer + gyro | Bosch BMI160 | ADSP sensor I2C (SMGR) | `qcom_smgr` (QMI) | ✅ |
| Magnetometer | MEMSIC MMC3530 | ADSP (SMGR) | `qcom_smgr` | ✅ |
| Light + proximity | Lite-On LTR579 | ADSP (SMGR) | `qcom_smgr`, `qcom_smgr_prox` | ✅ |
| Hall sensor (cover) | OCH175 | GPIO 46 → `SW_LID` | `gpio-keys` | 🟡 not tested with a cover |
| Vibration | PMI8950 haptics | SPMI | `spmi_haptics` | 🟡 |
| NFC, fingerprint, GNSS antenna path | — | — | — | NFC/fingerprint not fitted; GNSS is in the modem, AIDL V7 QMI LOC HAL added (standalone, no SIM); open-sky fix test pending |

The stock DTS also mentions WSA881x smart speaker amps on blsp1_i2c2; the phone uses the AW8738
instead, so they are most likely not fitted.

## Phone-level spec (retail listing)

5.5" IPS LTPS 1080x1920 401 ppi, Gorilla Glass 4 · 3 GB LPDDR3 · 32 GB + microSD up to 128 GB ·
3100 mAh, Quick Charge 3.0 up to 18 W over USB-C (USB 2.0) · rear 13 MP IMX258 f/2.0 dual LED flash,
front 13 MP f/2.2 autofocus with LED flash · dual nano-SIM, LTE Cat 7 (bands 1/2/3/5/7/20), VoLTE/ViLTE ·
Wi-Fi 5 dual band (802.11n 1x1 on this unit; no 802.11ac), BT 4.1 (A2DP), GPS/A-GPS/GLONASS · 2 microphones (noise cancelling), 3.5 mm jack ·
sensors: accelerometer, gyro, proximity, compass, ambient light, hall · notification LED ·
no NFC, no fingerprint reader, no IR · FM radio requires a wired headset as antenna · shipped with Android 6.0.1 (Android One), updated to 8.0.

## Still to check on a running phone

- eMMC maker: `cat /sys/block/mmcblk0/device/manfid /sys/block/mmcblk0/device/name`
- GLES version Mesa exposes: `dumpsys SurfaceFlinger | grep GLES`
- whether SMB1351 answers on blsp1_i2c2 @0x1d (`i2cdetect` from a root shell)
- which USB-C controller is fitted (TUSB320 @0x67 vs FUSB301 @0x25)
