# GM 5 Plus (shamrock): Android 17 on a mainline kernel (VERY EXPERIMENTAL)

**Mainline kernel port, vendor and device bring-up by bukkitcraft:** https://github.com/bukkitcraft
Device tree / vendor: https://github.com/bukkitcraft/android_device_generalmobile_shamrock

**Türkçe aşağıda.**

This zip installs Android 17 on the General Mobile GM 5 Plus (shamrock, MSM8952, Adreno 405), running on a **mainline Linux 7.1** kernel:

- **lk2nd** (second-stage bootloader) at the start of the `boot` partition
- **Mainline Linux 7.1** kernel (Android boot image) right after lk2nd, at boot +512 KiB
- **vendor** image:
  - Mesa (freedreno) for the GPU
  - upstream drm_hwcomposer (HWC3)
  - the HALs, firmware and kernel modules the phone needs

- **system**: **LineageOS 24.0 GSI (Android 17) by eyzner**, build 2026-12-10, EXT4 universal (`lineage-24.0-20261210-UNOFFICIAL-EXT4-arm64_buN4`)
  - Source: https://github.com/eyzner/LineageOS-GSI (release `lineage-24.0-20261210`). All credit for the system image goes to eyzner and the LineageOS, TrebleDroid and RestlessOS projects.
  - The only changes are a resize to the partition size and commented-out `reboot_on_failure` lines in 5 init rc files (`scripts/prepare_gsi.sh`).
  - GApps, microG or Vanilla is chosen in the setup wizard.

You can also flash another Android 17 arm64 GSI over system afterwards.

## This is very experimental

It boots and the UI works, but it is not a daily driver.

**Works (tested on our units):**
- display and touch
- GPU (Mesa freedreno)
- Wi-Fi 2.4 / 5 GHz
- Bluetooth
- speaker, earpiece, mic
- sensors, auto brightness, rotation
- charging, including off-mode charging screen and RGB charging LED
- notification LED
- SD card
- modem services come up

**Known problems:**
- **SIM is not read, so no calls or mobile data.**
- **No camera** (no camera HAL), **no GPS**, no FM radio (hardware and stock `radio-iris` support exist, but mainline has no `radio-iris` driver/DT yet).
- **The UI is not a smooth 60 fps yet.** The app drawer runs at about 35-40 fps. **Set Settings > Display > Colors to Natural:** the default Boosted mode sends every frame through the GPU and costs ~7 fps.
- **The first boot after a wipe stutters and gets very hot** while apps compile. With GApps, Play Store updates make it worse. This settles after a while.
- **SELinux is permissive.**
- **Device name in vendor:** The vendor reports `ro.product.vendor.device=GM5Plus`, while `ro.product.device` stays `shamrock`. TrebleDroid's Poco M5 overlay matches any vendor device name containing "rock" and would add rounded corners, a cutout and wrong brightness curves.
- **If you flash another GSI, it may reboot to the bootloader on first boot.** Commenting out `reboot_on_failure` in the GSI's `init.rc` and its `apexd`, `vold`, `netd` and `netbpfload` rc files helps. `scripts/prepare_gsi.sh` in the project does this on a PC.

## Install (TWRP)

1. Back up everything. **This replaces boot (your stock boot / lk2nd), vendor, system and metadata.**
2. Flash this zip in TWRP. Verification and writing take a few minutes.
3. Wipe > **Format Data**.
4. Reboot. The first boot takes about 5 minutes. In the setup wizard choose processor **Other**, not Qualcomm. Then pick GApps, microG or Vanilla.

To go back to stock, flash your stock boot and vendor backups.

---

# GM 5 Plus (shamrock): Mainline kernel ile Android 17 (ÇOK DENEYSEL)

**Mainline kernel portu, vendor ve cihaz uyarlaması: bukkitcraft** - https://github.com/bukkitcraft

Bu zip, GM 5 Plus'a **mainline Linux 7.1** kernel ile Android 17 kurar:

- **lk2nd**: `boot` bölümünün başına
- **Mainline Linux 7.1 kernel**: lk2nd'nin arkasına (boot +512 KB)
- **vendor**:
  - GPU için Mesa (freedreno)
  - upstream drm_hwcomposer (HWC3)
  - telefonun ihtiyaç duyduğu HAL'ler, firmware ve kernel modülleri

- **system**: **eyzner'in LineageOS 24.0 GSI'ı (Android 17)**, 10 Aralık 2026 sürümü, EXT4
  - Kaynak: https://github.com/eyzner/LineageOS-GSI (`lineage-24.0-20261210`). Sistem imajının bütün emeği eyzner'e ve LineageOS, TrebleDroid, RestlessOS projelerine ait.
  - Tek değişiklik: bölüme göre büyütüldü ve 5 init dosyasında `reboot_on_failure` satırları kapatıldı.
  - GApps / microG / Vanilla seçimi kurulum sihirbazında yapılır.

**Çalışanlar:**
- ekran
- GPU
- Wi-Fi 2,4 / 5 GHz
- Bluetooth
- ses (hoparlör, ahize, mikrofon)
- sensörler
- şarj (kapalıyken şarj ekranı ve RGB şarj LED'i dahil)
- modem servisleri

**Bilinen sorunlar:**
- **SIM okunmuyor, bu yüzden arama ve mobil veri yok.**
- **Kamera yok, GPS yok.**
- **Arayüz henüz 60 fps akıcı değil.** Uygulama çekmecesi ~35-40 fps. **Ayarlar > Ekran > Renkler > Doğal seçin:** varsayılan Canlı (Boosted) mod her kareyi GPU'dan geçiriyor, ~7 fps kaybettiriyor.
- **Sıfırlamadan sonraki ilk açılış çok kasar ve ısınır.** Uygulamalar derlenirken olur; GApps varsa Play Store güncellemeleri de eklenir. Bir süre sonra düzelir.
- **SELinux permissive.**
- **Vendor'daki cihaz adı:** Vendor `GM5Plus` diyor, `ro.product.device` ise `shamrock` kalıyor. TrebleDroid'in Poco M5 paketi adında "rock" geçen her cihazda açılıp yanlış ayarlar uyguladığı için bu gerekli.
- **Başka bir GSI yazarsan ilk açılışta lk2nd.ye geri dönebilir.** GSI'daki `reboot_on_failure` satırlarını kapatmak gerekir (`scripts/prepare_gsi.sh`).

**Kurulum:**
1. Her şeyi yedekle. **Bu zip boot, vendor, system ve metadata bölümlerinin üzerine yazar.**
2. TWRP'de bu zip'i yükle. Doğrulama ve yazma birkaç dakika sürer.
3. Wipe > **Format Data**.
4. Yeniden başlat. İlk açılış yaklaşık 5 dakika sürer. Kurulumda işlemci olarak **Other** seç (Qualcomm değil), sonra GApps / microG / Vanilla seç.

Kullanmak riskli; sorumluluk sende.

## Credits / Emeği geçenler

- **bukkitcraft** (https://github.com/bukkitcraft): mainline Linux 7.1 port for MSM8952 / GM 5 Plus, kernel patches, vendor, HALs, Mesa and HWC integration
- **eyzner**: LineageOS 24.0 GSI (https://github.com/eyzner/LineageOS-GSI)
- LineageOS, TrebleDroid (phhusson), RestlessOS
- lk2nd (msm8916-mainline), Mesa freedreno, drm_hwcomposer, postmarketOS / msm8953-mainline communities

