# shamrock donanım dökümü (canlı cihazdan, 2026-10-20)

Cihaz: GM 5 Plus (aa8fc832), pmOS + mainline 7.1.3. Her şey salt okunur çekildi, cihaza yazılan bir şey yok.

## partitions/
eMMC GPT tablosu (ham + okunabilir). Ayrıntı için `partitions/README.md`.

## firmware/  (stock bölümlerden)
| Klasör | Kaynak bölüm | İçerik |
|---|---|---|
| `modem/image/` | p1 `modem` (vfat) | mba, modem, adsp, wcnss, cmnlib, keymaster, widevine... (195 dosya, md5 doğrulandı: `modem-md5.txt`) |
| `dsp/` | p30 `dsp` | aDSP paylaşımlı kütüphaneleri (fastrpc_shell_0 dahil) |
| `persist/` | p34 `persist` | WCNSS_qcom_wlan_nv.bin, sensör kalibrasyonları, bluetooth, bms |
| `vendor/firmware/` | p21 `vendor` | a420 GPU (pfp/pm4), venus (video), cpp, goodix, wlan |
| `vendor/etc/` | p21 `vendor` | mixer_paths_mtp.xml, acdbdata, audio_policy, media_codecs, thermal-engine.conf, sensors, perf |
| `vendor/{build.prop,default.prop,ueventd.rc,radio,rfs,odm,overlay,usr}` | p21 | stock vendor yapılandırması |
| `vendor-partition-listing.txt` | p21 | tüm vendor bölümünün dosya listesi (lib/lib64/bin blob'ları çekilmedi, ≈290 MB) |
| `target-symlink-map.txt` | msm-firmware-loader | Linux'un hangi firmware adını hangi dosyaya bağladığı |
| `pmos-lib-firmware/` | rootfs | pmOS'un ek firmware'i (a420 pfp/pm4, goodix cfg, regulatory.db) |

## live/  (çalışan mainline sistemden)
- `live-mainline.dtb/.dts`: lk2nd'nin düzenlediği, kernel'e gerçekten verilen DT.
- `kernel-7.1.3-shamrock.config`: kullanılan kernel yapılandırması.
- Donanım: `cpuinfo`, `meminfo` (iomem), `i2c`, `spmi`, `input`, `sound` (amixer contents), `power_supply`, `iio`, `backlight-leds`, `thermal`, `drm`, `devfreq-icc`, `clk_summary`, `regulators`, `gpio` (pinmux), `remoteproc-rpmsg`, `usb`, `wifi-bt`, `video`, `block`, `drivers-bound`, `interrupts`, `lsmod`, `dmesg`.
- `modem.txt`: modem firmware sürümü MD-MSM8952-14.60, ModemManager kayıtları.

## device tree ile ilgili notlar
- `fstab.shamrock` içinde `/vendor` için `cache` bölümü kullanılıyor ve `/metadata` olarak `oem` bölümü var. Gerçek tabloda ayrıca `vendor` (p21, ≈500 MB, stock vendor) ve `metadata` (p47, 16 MB) bölümleri de mevcut.
- `BOARD_VENDORIMAGE_PARTITION_SIZE` (256 MB) cache (p33, 256 MB) ile eşleşiyor. `BOARD_SYSTEMIMAGE_PARTITION_SIZE` 3 GiB, p18 system ise 6291901 sektör (≈3.0 GiB). p18 şu an pmOS içeriyor.
- cmdline'daki `lk2nd.pass-ramoops=zap` her açılışta ramoops'u siliyor. Çökme kaydı görmek için `zap` kaldırılmalı.
