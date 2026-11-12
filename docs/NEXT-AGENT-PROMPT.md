# Devir prompt'u: GM 5 Plus (shamrock) Android 17 akıcılık işi (2026-11-12 sonu)

Aşağıdaki bloğu yeni ajanın ilk mesajı olarak yapıştır.

---

Merhaba. Cihaz: General Mobile GM 5 Plus (`shamrock`, MSM8952, Adreno 405, 3 GB RAM, lk2nd). Çalışma dizini
`/mnt/storage/android17_shamrock` (git, dal `lineage-24.0`). Dil: Türkçe, kısa ve net. **Tahmin değil kanıt:** ölçmeden
"şu yüzden" deme, bilmediğini söyle. Her küçük ayarı A/B ölçme, kök nedene git. Önce `docs/PERF-ANDROID.md`,
`docs/CHARGING-ANDROID.md`, `docs/DEVICES.md` dosyalarını oku (tüm bulgular ve ölçümler orada).

## Hedef
Android 17'yi (LineageOS 24.0 GSI, eyzner `arm64_bvN` 2026-10-29, gayriresmî; resmî Lineage GSI yok) bu cihazda akıcı
(60 fps'e yakın) ve eksiksiz çalıştırmak. Görüntüden ödün yok (çözünürlük/renk derinliği düşürme).

## Kesin kurallar
- Her komutta seri sabitle: `ANDROID_SERIAL=<seri>` ve `fastboot -s <seri>`. Sadece **7bedada** ve **aa8fc832** üzerinde
  flash/silme yapabilirsin; başka seri için önce sor. `boot` bölümüne (lk2nd) yazma (izin sadece aa8fc832'ye bir kez verildi,
  yapıldı). Hiçbir yere push/yayın yapma. `/mnt/storage/kernel-port` ve `/mnt/storage/pmos-build` dosyalarını değiştirme.
- Flash/silme gibi riskli işlerde, izin verilmemiş cihazda önce sor. Kullanıcı her adımı bilgilendirmeni istemiyor.
- pmOS tarafındaki kernel şarj yamalarına güvenme (kullanıcı: "pmOS'ta kernel tarafı düzgün çalışmıyordu").

## Cihaz/akış bilgisi
- 7bedada: aktif, Android RAM boot ile çalışıyor, ekranı kapalı (Dozing), pil ~%65, "Rootlu hata ayıklama" açık.
- aa8fc832: Android kurulu (system/vendor/userdata/metadata ext4), pil son görülen %0-11, takılı değildi. Yeni userdata'da
  `adb root` için Ayarlar > Geliştirici seçenekleri > Rootlu hata ayıklama'yı kullanıcı açar.
- Açılış: `fastboot -s <seri> reboot-bootloader` (şarj modunu önler: lk2nd kayıtlı neden PON1 ise `fastboot boot` kernel'i
  charger modunda açılıp siyah ekran/adb yok olur) sonra
  `fastboot -s <seri> boot build/boot-android-shamrock-fgdbg.img`. Ekran ~70 sn'de (ilk açılış ~5 dk) gelir.
- İmajlar: `build/vendor_shamrock.img` (`scripts/build_vendor.sh` ile üretilir; içinde yamalı msm.ko, scale_with_gpu, cpuset,
  Mesa deney anahtarı), `build/boot-android-shamrock-fgdbg.img` (kernel #32), system = `gsi_lineage24/*.img` (ext4).
  `/metadata` ve userdata ext4 olmalı (`fastboot format:ext4 metadata|userdata`), yoksa system_server çöker.
- Kernel: `kernel/android_kernel_generalmobile_shamrock` (7.1.3, dal lineage-24.0). Commit'ler: `d624ea071` (msm GEM
  sızıntısı), `dfed1e4bc` (pmi8994_fg debugfs). Sadece `msm.ko` için: `make ARCH=arm64 CROSS_COMPILE=aarch64-linux-gnu-
  M=drivers/gpu/drm/msm modules` (20 sn), sonra `build_vendor.sh`.
- Ölçüm: `scripts/perf_scroll.sh`, `scripts/framestats.py`. Yöntem: Ayarlar listesinde 12 kaydırma, `dumpsys gfxinfo
  com.android.settings framestats`, kare aralığı medyanı. (Uygulama çekmecesi kaydırılamıyor, 14 uygulama; kullanma.)
- Dikkat: HWC servisini yeniden başlatmak SurfaceFlinger'ı da yeniden başlatır; `drm.debug` uzun açık kalırsa mavi ekran
  yapabilir; debugfs: `mount -t debugfs debugfs /sys/kernel/debug` (aa8fc832'de umount sonrası yeniden bağlanamadı).

## Bitenler (kanıtlı)
1. Bellek tükenmesi (absürt kasma) = msm GEM sızıntısı (upstream 7.1.3 a4xx legacy VM; son handle'ı VM'siz context kapatınca
   VMA kalıyordu). Yamayla doğrulandı: buffer'lar uygulama ölünce serbest kalıyor.
2. HWC'nin her şeyi GPU'ya atması: (a) **Boosted renk matrisi** (Ayarlar > Ekran > Renk) varken hepsi CLIENT, Doğal modda
   Ayarlar'da 3 katman DEVICE; (b) ana ekranda 4 katman + ölçekli duvar kâğıdı (VIG0 tek ölçekleyici, MDP5'te 4 pipe/8 SMP
   bloğu, aynı commit'te pipe devri yasak) -> `-ENOMEM`. `vendor.hwc.drm.scale_with_gpu=1` ile çözülüyor ama **yalnızca HWC
   yeniden başlatılınca** devreye giriyor (açılışta değil; nedeni bilinmiyor).
3. system_server çökme döngüsü = ham `/metadata` bölümü; ext4 yapınca düzeldi.
4. CPU: big = cpu0,5,6,7 (cap 1024), little = cpu1-4 (750). Android cpuset'leri tersti; `init.shamrock.rc`'de düzeltildi
   (fps'e etkisi ölçülmedi/yok).
5. FG sağlıklı (7bedada): profil stock ile eşleşiyor. SDP giriş limiti 500 mA çalışıyor.

## Açık işler (öncelik sırası)
1. **fps ~30 sınırı** (Ayarlar kaydırma medyan 30-37 ms). Overlay ve cpuset düzeltmeleri tek başına artırmadı. CPU tarafı
   GL komut gönderimi ~30 ms, GPU 8-14 ms/kare. Dene (kök neden için, tek tek): `setprop vendor.fd.debug sysmem|nobin|inorder;
   setprop vendor.fd.apply 1` (anahtar vendor rc'de; SF ve zygote'u yeniden başlatır). Sonra HWUI render thread/CPU kümesi,
   GMEM tile geçişleri.
2. **Renk matrisi vs overlay:** Boosted doygunluğu korurken GPU'suz uygulamak (MDP CTM/PCC ya da SF yerine donanım).
   Ayrıca HWC'yi açılışta da `scale_with_gpu` ile çalıştır (örn. boot_completed sonrası HWC restart tetikleyicisi) ve nedenini bul.
3. **Android pil yüzdesi sahte:** framework `level 85 / 3600 mV / 25 C` sabit, kernel ve sağlık HAL'i (cuttlefish servisi)
   gerçek değeri (%65, 4,09 V) veriyor. BatteryService neden ilk değerlerde kalıyor? (`dumpsys batteryproperties`, callback,
   HAL yeniden başlatma). Etki: düşük pil uyarısı/kapanma yok.
4. **Parlaklık:** vendor'da ışık HAL'i yok (`dumpsys lights` NPE). Panel `/sys/class/backlight/1a98000.dsi.0` 225/225 (tam),
   ayrıca `backlight` 4095 max. Hangisi fiziksel kontrol ediyor ölç; light HAL ya da sysfs köprüsü yaz (rc'deki `dsi0` yolu yok).
5. Düşük öncelik: `vendor.radio-hal` çökme döngüsü (kullanıcı alakasız dedi), Venus, GPU PLL/termal, ICC (kernel-port §17).
EOF
