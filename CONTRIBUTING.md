# Katkı rehberi — GM 5 Plus (shamrock) Android 17 / mainline 7.1.3

Bu dosya projeye katkı vermek isteyen biri için her şeyi tek yerde toplar: kurulum, derleme,
telefona atma, test, ölçüm, bilinen tuzaklar, açık işler ve PR kuralları.
Genel tanıtım için `README.md`'ye bak.

## 1. Proje ne

General Mobile GM 5 Plus'ta (Qualcomm MSM8952, Adreno 405, 3 GB RAM) **mainline Linux 7.1.3**
kernel ile Android 17 çalıştırıyoruz. Açılışı **lk2nd** yapıyor. Grafik tamamen açık kaynak:
Mesa freedreno ve drm_hwcomposer (HWC3). System bölümünde herhangi bir arm64 GSI çalışıyor;
şu an LineageOS 24.0 GSI kullanıyoruz.

Temel kurallar:
- **Düzeltmeyi kernel, sürücü ya da vendor tarafında yap.** Android'e özel hile (belirli bir GSI'a
  yama, uygulama bazlı ayar) yapma. Her şey her GSI'da çalışmalı.
- **Çözünürlük asla düşürülmez.** Hedef 1080p'de akıcı 60 fps. 720p'ye inmek çözüm sayılmaz.
- **Tahmin değil kanıt.** Bir şeyi "düzeldi" demeden önce ölç (bkz. bölüm 6). Belirtiyi
  gizleme, kök nedeni bul.

## 2. Repolar

| Repo | Dal | İçerik |
|---|---|---|
| `bukkitcraft/android_device_generalmobile_shamrock` | `lineage-24.0` | vendor imajı, rc/fstab/prop, HAL'ler, derleme betikleri, TWRP kurucusu |
| `bukkitcraft/android_kernel_generalmobile_shamrock` | `lineage-24.0-dec` | Linux 7.1.3 kernel |
| Device reposunun release'i `build-inputs-20261219` | — | git'e girmeyen derleme girdileri (db845c vendor tabanı, HWC3, firmware...) |

## 3. Kurulum (yeni bilgisayar)

Gerekenler (Arch/Debian paket adları farklı olabilir): `git`, `gh` (giriş yapılmış: `gh auth login`), `zstd`,
`aarch64-linux-gnu-gcc`, `make bc flex bison`, libssl ve libelf başlıkları, `kmod`, `python3`,
`mkbootimg`, `mke2fs.android`, `e2fsdroid`, `e2fsprogs`, `adb`, `fastboot`.

```bash
gh repo clone bukkitcraft/android_device_generalmobile_shamrock -- -b lineage-24.0
cd android_device_generalmobile_shamrock
scripts/setup_workspace.sh
```

`setup_workspace.sh` kernel'i `kernel/android_kernel_generalmobile_shamrock` altına klonlar,
release'teki arşivi indirip sha256'sını kontrol eder ve açar. Betikler yolu kendileri bulur,
repo istediğin yerde durabilir.

## 4. Derleme

```bash
scripts/build_kernel.sh      # kernel + dtb + modüller (kernel/vendor_modules'a hazırlanır)
scripts/build_boot.sh        # build/boot-android-shamrock.img
scripts/build_vendor.sh      # build/vendor_shamrock.img
```

- Kernel config: `arch/arm64/configs/shamrock_a17_defconfig`. Telefondaki kernel GCC 16 ile derlendi.
- Sadece `msm.ko` değiştiyse bütün vendor'ı derlemen gerekmez: modülü derle, telefonda
  `/vendor/lib/modules/` altına at (bölüm 5'teki remount ile).
- Başka bir GSI denemek için: `scripts/prepare_gsi.sh <gsi system.img> <çıktı.img>`. GSI'ı
  3 GB'lık system bölümüne büyütür, rc dosyalarındaki `reboot_on_failure`'ı kapatır ve SELinux
  etiketlerini korur.
- Mesa'yı yeniden derlemek istersen: `NDK=/yol/android-ndk-r27c scripts/build_mesa.sh`,
  yamalar `patches/mesa/` altında.

## 5. Telefona atma

### lk2nd fastboot

- Açılırken **Ses Kısma** basılı tutulursa lk2nd fastboot moduna girer (ya da `adb reboot bootloader`).
- **İlk komut hep düşer.** Önce iki kere `fastboot getvar version` gönder.
- `fastboot getvar all` takılır, kullanma.
- Birden fazla cihaz bağlıysa hep seri numarası ver: `fastboot -s <seri>`, `ANDROID_SERIAL=<seri> adb ...`.

```bash
fastboot flash boot   build/boot-android-shamrock.img   # lk2nd bunu kendinden sonrasına yazar (boot+512K)
fastboot flash vendor build/vendor_shamrock.img
fastboot flash system <hazırlanmış GSI>.img
fastboot reboot
```

**lk2nd `boot` bölümünün başında durur.** `dd` ile boot bölümünün ilk 512 KB'ına yazarsan
telefon açılmaz ve geri getirmek zahmetlidir.
`fastboot flash boot` güvenli, çünkü lk2nd bunu kendisinden sonrasına yazıyor.

### TWRP zip

`release/zip/` altında TWRP kurucusu var. lk2nd, kernel, vendor ve GSI'ı tek seferde yazar.
TWRP 3.4.0'ı lk2nd'den RAM'de aç (`fastboot boot twrp-3.4.0-0-shamrock.img`), zip'i SD karta
koy ve oradan kur. `adb sideload` USB'yi düşürüyor, kullanma.

### Telefonda hızlı deneme

```bash
adb root                         # Geliştirici seçenekleri > "Rooted debugging" açık olmalı
adb remount                      # ya da: adb shell mount -o rw,remount /vendor
adb push msm.ko /vendor/lib/modules/
adb reboot
```

## 6. Test ve ölçüm

### Kontrol edilecekler

- Kernel logu (root olmadan): `adb logcat -b kernel`
- HWC: `adb shell dumpsys android.hardware.graphics.composer3.IComposer/default`.
  Boşta kalan kareleri CLIENT'a "düzleştirmesi" normal; kaydırma sırasında DEVICE katman görmelisin.
- SurfaceFlinger katmanları: `adb shell dumpsys SurfaceFlinger`
- Modem: logda `Watchdog detects stalled initialization` olmamalı.
- Sıcaklık: `adb shell cat /sys/class/thermal/thermal_zone*/temp`. Ölçümü telefon soğukken yap.
  İlk açılışta Play Store güncellemeleri ve dex2oat telefonu 90 °C'ye çıkarıp CPU'yu 400-500 MHz'e
  kısabiliyor; o sırada alınan ölçümler geçersizdir.

### FPS ölçümü

`tools/perf/measure.sh`, ftrace ile ekrana gerçekten giden kareleri sayar: her vsync'te yeni bir
MDP commit'i var mı diye bakar. atrace kullanmaz, ölçümü bozmaz. `adb root` gerekir.

```bash
tools/perf/measure.sh drawer 540 1750 540 500 300   # uygulama çekmecesi
tools/perf/measure.sh shade  540 10 540 1300 300    # bildirim paneli
```

Her hareketi en az 3 kere ölç, telefon soğukken ve 1080p'de. PR'a önce/sonra sayıları yaz.

Şu anki değerler (1080p, telefon soğuk, 19 Aralık 2026):

| Hareket | fps |
|---|---|
| Çekmece açma | 37-40 |
| Çekmece listesi | 36-37 |
| Bildirim paneli | 37-42 |
| Ayarlar kaydırma | 36-46 |

Kare başına ölçülenler: RenderThread CPU ~15-20 ms (HWUI/Skia + Mesa), GPU ~14 ms (çekmece).
İkisi tek tek 16,7 ms'ye yakın; toplamları ~30 ms, yani ölçülen ~33 fps'e denk geliyor.
CPU ve GPU üst üste binmeden sırayla çalışıyor olabilir; ilk bakılacak yer bu (bölüm 8).

## 7. Bilinen tuzaklar (bunlara bir kere düştük)

- **2M GPU sayfaları modemi bozuyor.** `qcom_iommu`'ya 2M sayfa boyutu eklemek, aynı iommu'nun
  arkasındaki IPA'yı da etkiliyor. Sonuç: modem ~60 sn sonra "stalled initialization" ile
  çöküyor ve telefon bazen kendini resetliyor. Geri alındı (`patches/kernel-2m-gpu-pages-REVERTED.patch`).
  IOMMU'ya dokunan her değişiklikten sonra modemi en az 5 dakika izle.
- **Poco M5 overlay'i.** TrebleDroid GSI'larındaki `treble-overlay-xiaomi-pocom5`,
  `ro.product.vendor.device`'ı `(stone|rock)` regex'iyle eşleştiriyor ve "shamrock"u yakalıyor.
  Yuvarlak köşe, çentik ve ekran dekor katmanları ekliyor; katmanlar MDP'nin 4 düzlemini aşınca
  her şey GPU'ya düşüyor. Bu yüzden `ro.product.vendor.device=GM5Plus`.
  `ro.product.device` ise odm prop'larıyla `shamrock` kalıyor (`device/shamrock_vendor/vendor.prop`).
- **HWC'yi tek başına yeniden başlatma.** `stop`/`start` ile yalnızca HWC'yi yeniden başlatınca
  SurfaceFlinger ölü HWC'ye bağlı kalıyor ve ekran donuyor. Bütün framework'ü yeniden başlat:
  `adb shell stop; adb shell start`.
- **`prepare_gsi.sh` ve SELinux etiketleri.** Yeni `debugfs` sürümlerinde etiket okunamayınca
  rc dosyaları etiketsiz kalıyordu. Betikte bunun için yedek bir yol var; başka bir GSI
  hazırladıktan sonra etiketleri kontrol et.
- **`fastboot boot` ile Android RAM'den açılmıyor.** TWRP RAM'den açılıyor, bizim boot imajımız açılmıyor.
  Kernel denemek için `fastboot flash boot` kullan.
- **TWRP'deki busybox `dd`'de `conv=` seçeneği yok.** Kurucu betikleri buna göre yazıldı.
- **"Canlı" (Boosted) renk modu her kareyi GPU'ya atıyor.** Temiz kurulumda varsayılan bu. Renk matrisini MDP5
  donanımda uygulayamadığımız için HWC her kareyi düzleştiriyor; çekmece 32-34 fps'e düşüyor (Doğal: 39-41).
  Ölçüm yapmadan önce Ayarlar > Ekran > Renkler > Doğal seç. Ayrıntı: `docs/PERF-ANDROID.md`.

## 8. Açık işler

Kabaca öncelik sırasıyla:

1. **60 fps (1080p).** Önce CPU ile GPU'nun aynı anda mı yoksa sırayla mı çalıştığını trace ile ölçmek;
   sırayla çalışıyorsa bekleten yeri bulmak (Mesa fence beklemesi, msm submit, buffer kuyruğu). Sonra HWUI/Mesa CPU
   yükü ve çekmecedeki offscreen katmanın her karede GMEM'e geri yüklenmesi.
   Bildirim paneli daha önce 51-58 fps'ti, şimdi 37-42; bu gerilemenin sebebi bilinmiyor.
2. **SIM / arama / mobil veri.** `CARD_IO_ERROR` görülüyor. RIL (qrild) bu repoda değil.
3. **Kamera HAL**, GPS, FM (mainline'da `radio-iris` sürücüsü/DT yok).
4. **Kapalıyken şarj ekranı** siyah kalıyor.
5. SELinux şu an permissive.

## 9. PR kuralları

- Fork'la; device için `lineage-24.0`, kernel için `lineage-24.0-dec` dalından yeni bir dal aç.
- **Her PR'da tek bir değişiklik.** İlgisiz düzeltmeleri karıştırma.
- Commit mesajı İngilizce olsun, kernel için alt sistem öneki kullan:
  `drm/msm/mdp5: ...`, `arm64: dts: msm8952-shamrock: ...`. Device repo için: `shamrock: ...`,
  `scripts: ...`, `release: ...`.
- PR açıklamasına yaz: hangi telefonda ve hangi GSI ile denedin, ne değişti, önce/sonra ölçümler
  (performans değişikliklerinde zorunlu) ve modemin, Wi-Fi'ın, dokunmatiğin hâlâ çalışıp çalışmadığı.
- **Repoya koyma:** imaj dosyaları (`*.img`), derleme çıktıları, Wi-Fi şifresi, IMSI, telefon
  numarası ya da kişisel bilgi içeren log. Logları paylaşmadan önce temizle.
- Büyük ikili dosya gerekiyorsa PR'da söyle; release asset'i olarak eklenir.
