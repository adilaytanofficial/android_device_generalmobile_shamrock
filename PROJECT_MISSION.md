# GM 5 Plus (shamrock) Android 17 (LineageOS 24.0) Mainline Port Rehberi

## 1. Amaç ve Temel Strateji
General Mobile GM 5 Plus (shamrock - Qualcomm MSM8952, Adreno 405) cihazında Linux 7.1.3 mainline çekirdeği üzerinde Android 17 (LineageOS 24.0 / AOSP GSI) ayağa kaldırmak.
- Tam ROM (m bacon) derlemek yerine, disk ve RAM tüketmeyen **GSI (system.img) + Minimal Mainline Vendor (vendor.img) + 7.1.3 Mainline Boot (boot.img)** stratejisi uygulanır.
- Eski kapalı kaynaklı Qualcomm Android 7/8 blob'ları (libGLES_adreno, ion, mm-qcamera-daemon) KULLANILMAZ. %100 açık kaynaklı Mesa Freedreno, drm_hwcomposer ve mainline HAL'leri kullanılır.

## 2. Kesin Çalışma Kuralları
1. **/mnt/storage altındaki mevcut projelere (kernel-port, pmos-build vb.) dokunulmaz.** İhtiyaç duyulan dosyalar sadece kopyalanır.
2. **eMMC `boot` bölümüne (`/dev/mmcblk0p16`) ASLA kernel flaşlanmaz.** Bu bölümde `lk2nd` ikincil bootloader'ı bulunur. Testler DAİMA RAM üzerinden `fastboot boot <boot.img>` ile çalıştırılır.
3. Ramoops loglarının silinmemesi için cmdline'da `lk2nd.pass-ramoops` kullanılır (`zap` parametresi kaldırılmıştır).

## 3. Canlı Cihaz eMMC GPT Bölüm Tablosu (Doğrulandı)
- `p16 boot`: 64 MB (lk2nd)
- `p18 system`: 3221453312 B (~3.22 GB) - GSI system.img (2.1 GB) rahatça sığar.
- `p21 vendor`: 524083200 B (524 MB) - Fiziksel vendor bölümü mevcuttur.
- `p33 cache`: 256 MB
- `p34 persist`: 32 MB (WLAN NV, sensör kalibrasyonu)
- `p47 metadata`: 16 MB
- `p48 userdata`: ~24.8 GB
- `p1 modem`: ~88 MB (/vendor/firmware_mnt)

## 4. Donanım ve Yapılandırma Notları
- **GPU:** Adreno 405 (Mesa Freedreno). Vulkan desteği yoktur. `skiaglthreaded` renderengine zorlanır, blur efektleri kapatılır (`persist.sys.sf.disable_blurs=1`, `ro.surface_flinger.supports_background_blur=0`).
- **Dokunmatik:** Goodix (`1-005d` adresi, `Goodix Capacitive TouchScreen`, 186-byte cfg: `goodix_gt970_cfg.bin`).
- **Ekran:** DSI OTM1901A 1080x1920 @ 60Hz. DCS 0x51 PWM parlaklık kontrolü (`vendor.hwc.drm.enable_backlight_control=0`).
- **Ses:** ALSA `gm-shamrock` (WCD9326 / Q6AFE / MSM8916-QDSP6 ses kartı). UCM profili `gm-shamrock`.
- **GSI:** TrebleDroid AOSP `system-td-arm64-vanilla.img` (2.1 GB açılmış ext4 imajı `/mnt/storage/android17_shamrock/gsi/system.img`).
