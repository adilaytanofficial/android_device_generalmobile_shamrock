# GM 5 Plus (shamrock): Android 17 on a mainline kernel (VERY EXPERIMENTAL)

**Türkçe aşağıda.**

This zip installs the kernel side for any Android 17 arm64 GSI on the General Mobile GM 5 Plus (shamrock, MSM8952, Adreno 405):

- **lk2nd** (second-stage bootloader) at the start of the `boot` partition
- **Mainline Linux 7.1** kernel (Android boot image) right after lk2nd, at boot +512 KiB
- **vendor** image:
  - Mesa (freedreno) for the GPU
  - upstream drm_hwcomposer (HWC3)
  - the HALs, firmware and kernel modules the phone needs

There is no system image in the zip. You flash the GSI you want yourself.

## This is very experimental

It boots and the UI works, but it is not a daily driver.

**Works (tested on our units):**
- display and touch
- GPU (Mesa freedreno)
- Wi-Fi 2.4 / 5 GHz
- Bluetooth
- speaker, earpiece, mic
- sensors, auto brightness, rotation
- charging
- notification LED
- SD card
- modem services come up

**Known problems:**
- **SIM is not read, so no calls or mobile data.**
- **No camera** (no camera HAL), **no GPS**, no FM radio.
- **Off-mode charging does not work:** plugging in a powered-off phone gives a black screen.
- **The UI is not a smooth 60 fps yet.** The app drawer runs at about 35 fps.
- **The first boot after a wipe stutters and gets very hot** while apps compile. With GApps, Play Store updates make it worse. This settles after a while.
- **SELinux is permissive.**
- **Unwanted Poco M5 overlay:** Some GSIs ship a TrebleDroid overlay for the Xiaomi Poco M5 (`treble-overlay-xiaomi-pocom5`). It matches any device name containing "rock", so it also turns on for shamrock. It adds rounded corners and a cutout that the phone does not have, which costs performance.
- **Some GSIs reboot to the bootloader on first boot.** Commenting out `reboot_on_failure` in the GSI's `init.rc` and its `apexd`, `vold`, `netd` and `netbpfload` rc files helps. `tools/prepare_gsi.sh` in the project does this on a PC.

## Install (TWRP)

1. Back up everything. **This replaces boot (your stock boot / lk2nd), vendor and metadata.**
2. Flash this zip in TWRP.
3. Install > Install Image > pick an **Android 17 arm64 A/B GSI** (ext4) > **System Image**. Tested with LineageOS 24.0 GSI by eyzner, 2026-12-10, EXT4.
4. Wipe > **Format Data**.
5. Reboot. The first boot takes about 5 minutes.

To go back to stock, flash your stock boot and vendor backups.

---

# GM 5 Plus (shamrock): Mainline kernel ile Android 17 (ÇOK DENEYSEL)

Bu zip, GM 5 Plus'a herhangi bir Android 17 arm64 GSI ile kullanılmak üzere kernel tarafını kurar:

- **lk2nd**: `boot` bölümünün başına
- **Mainline Linux 7.1 kernel**: lk2nd'nin arkasına (boot +512 KB)
- **vendor**:
  - GPU için Mesa (freedreno)
  - upstream drm_hwcomposer (HWC3)
  - telefonun ihtiyaç duyduğu HAL'ler, firmware ve kernel modülleri

Zip'te sistem imajı yok. İstediğin GSI'ı kendin yazarsın.

**Çalışanlar:**
- ekran
- GPU
- Wi-Fi 2,4 / 5 GHz
- Bluetooth
- ses (hoparlör, ahize, mikrofon)
- sensörler
- şarj
- modem servisleri

**Bilinen sorunlar:**
- **SIM okunmuyor, bu yüzden arama ve mobil veri yok.**
- **Kamera yok, GPS yok.**
- **Kapalıyken şarj modu çalışmıyor** (siyah ekran).
- **Arayüz henüz 60 fps akıcı değil.** Uygulama çekmecesi ~35 fps.
- **Sıfırlamadan sonraki ilk açılış çok kasar ve ısınır.** Uygulamalar derlenirken olur; GApps varsa Play Store güncellemeleri de eklenir. Bir süre sonra düzelir.
- **SELinux permissive.**
- **İstenmeyen Poco M5 overlay'i:** Bazı GSI'lardaki Poco M5 overlay'i, adında "rock" geçen her cihazda açıldığı için shamrock'ta da açılıyor. Telefonda olmayan yuvarlak köşe ve çentik ekliyor, bu da performansı düşürüyor.
- **Bazı GSI'lar ilk açılışta lk2nd'ye geri döner.** GSI'daki `reboot_on_failure` satırlarını kapatmak gerekir (`tools/prepare_gsi.sh`).

**Kurulum:**
1. Her şeyi yedekle. **Bu zip boot, vendor ve metadata bölümlerinin üzerine yazar.**
2. TWRP'de bu zip'i yükle.
3. Install > Install Image > Android 17 arm64 GSI > System Image.
4. Wipe > **Format Data**.
5. Yeniden başlat. İlk açılış yaklaşık 5 dakika sürer.

Kullanmak riskli; sorumluluk sende.
