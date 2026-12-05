# Yeni sohbet için başlangıç prompt'u (GM 5 Plus "shamrock", Android 17 akıcılık)

Aşağıdaki bloğu yeni sohbetin ilk mesajı olarak yapıştır.

---

Merhaba. Cihaz: General Mobile GM 5 Plus (`shamrock`, MSM8952/Snapdragon 617, Adreno 405, 3 GB RAM, lk2nd ikincil
bootloader). Dosyalarım `/mnt/storage` altında. Dil: Türkçe konuş, kısa ve net ol. **Tahmin değil kanıt**: bir şeyi
ölçmeden "şu yüzden" deme, bilmediğini söyle. Bir değişiklikten sonra cihazda ölç.

## Hedef
Cihazda Android 17'yi **akıcı** (hedef: kaydırmada 60 fps'e yakın) çalıştırmak. Şu an açılıyor ve bazı yerlerde rahat
60 fps basıyor ama genel olarak kasıyor. İki yol var, ikisini de değerlendir:
1. Mevcut GSI + kendi vendor imajımı ince ayarla (derleme gerektirmeden).
2. Genel bir GSI yerine **LineageOS'un kendi derlemesinden çıkan sistem imajını** kullan (sık sık farklı GSI denemek
   istemiyorum, "içinde her şeyi olan" Lineage tabanlı bir imaj istiyorum). **Bunun gerçekten var olup olmadığını
   ve cihazda kullanılabilir olup olmadığını önce araştır** (LineageOS 24.0 / Android 17 için GSI/treble target'ı var
   mı, kim yayınlıyor, vendor uyumu nasıl). Bilmiyorsan bilmediğini söyle.
   Benim PC'm AOSP derlemeye uygun değil. Derleme gerekirse bulut seçenekleri: Crave.io (davetle ücretsiz,
   self-signup kapalı), HAM (Hetzner Android Make, derleme başına ~1 EUR). Önce derlemenin gerçekten gerekli olup
   olmadığına karar ver.

## Mevcut durum (okuyup doğrula)
- `/mnt/storage/android17_shamrock/README.md` ve `PROJECT_MISSION.md`: mainline **Linux 7.1.3 kernel** + Mesa
  **freedreno** (Qualcomm kapalı blob'u YOK, kgsl YOK) + drm_hwcomposer + minigbm_msm + TrebleDroid vanilla ARM64 GSI
  (`gsi/system.img`) + benim kurduğum `vendor_shamrock.img` (`scripts/build_vendor.sh`, `device/shamrock_vendor/`).
  `fastboot boot lk2nd.img` ile zincirleniyor, RAM'den boot ediliyor.
- Android'de GPU ayarları `/sys/class/devfreq/*` (msm DRM devfreq) ve `/sys/kernel/debug/dri/*` altında.
  `/sys/class/kgsl/...` bu kurulumda yok (bir önceki sohbette yanlışlıkla kgsl önermişti, yok say).
- `PROJECT_MISSION.md` zaten şunları uyguluyor: `skiaglthreaded`, blur kapalı, zram %75. Vulkan yok.
- Kernel ağacı ve geçmiş notlar: `/mnt/storage/kernel-port/` (`MEMORY.md` bölüm 17 "Akıcılık / performans fix listesi",
  `notes/REPORT-freedreno-a4xx-inorder.md`, `docs/`). Stock referans: `stock_google_shamrock/`, `stock_device_shamrock/`.

## Daha önce bulunmuş performans sorunları (kernel-port/MEMORY.md §17, doğrulanması gerek)
1. GPU PLL: `gcc-msm8952.c`'de gpll3 700-1400 MHz, 465/500/550 MHz OPP'leri bölmesiz `P_GPLL3` → 550 istenince GPU
   700 MHz'e çıkıyor (stock: GPLL3 = 1100 MHz, tablo 220/310/400/465/550). Geçici çözüm: devfreq max_freq=400 MHz.
2. GPU için termal kısma yok (cooling-map yok).
3. Interconnect `sync_state` eksik (`drivers/interconnect/qcom/msm8953.c`): oylar etkisiz, CPU→DDR oyu eksik.
4. Venus (donanım video çözücü) DTS'te yok; video yazılımda çözülüyor.
5. MDP underrun (`mdp5_irq_error 0x04000000`) arada görülüyor. CPU numaralandırması karışık (big/little).
6. **freedreno a4xx batch reorder hatası:** `FD_MESA_DEBUG=inorder` tek başına KWin bozulmasını tamamen gideriyor
   (`notes/REPORT-freedreno-a4xx-inorder.md`). Android/SurfaceFlinger tarafında `inorder` etkisini ve hızını ölç.

## iOS portundan (aynı SoC) taşınabilir bulgular
(`/mnt/storage/ios-shamrock/docs/PERF-FINDINGS-2026-11.md` ve `LINUX-NOTES.md`)
- **GMEM güç dizisi:** `GCC_OXILI_GMEM (0x59024) &= ~0xff0`, `GCC+0x7e004 = 1`, GDSC açıldıktan sonra
  `0x59000` ve `0x59024`'e RETAIN_MEM|RETAIN_PERIPH (bit 14/13). Mainline `a4xx_gpu.c`/gcc sürücüsünde bu dizinin
  eksik kalıp kalmadığını kontrol et (eksikse 256 KB GMEM bozuk/donuyor).
- Panel ve MDP 60 Hz'i temiz tarıyor (INTF1 frame counter), kasma panelden değil.
- Adreno 4xx'te her render pass (FBO değişimi) tam GMEM yükle/yaz demek: kare başına pass sayısını ölç.
- GPU kompozisyonu yerine KMS plane/MDP5 pipe kullanımı (drm_hwcomposer overlay) GPU yükünü düşürür.
- DDR/BIMC ve GPU saatleri yükte düşük kalıyor mu kontrol et (devfreq, `clk_summary`).

## Kurallar (README ve MEMORY'den, kesin)
- **`boot` bölümüne (`mmcblk0p16`, lk2nd burada) ASLA yazma.** Sadece `fastboot boot <img>`. Vendor için
  `fastboot flash vendor`. Başka bir cihaza dokunma.
- `/mnt/storage/kernel-port` ve `/mnt/storage/pmos-build` içindeki dosyaları değiştirme (kopyala). Çalışma dizini
  `/mnt/storage/android17_shamrock`.
- Tehlikeli işlerde (flash, kısmen geri alınamaz değişiklikler) önce bana sor. Benim adıma hiçbir yere gönderme/yayınlama.
- Kernel'de çözülmesi gerekeni kernel'de çöz (userspace hack tercih etme), ama vendor/GSI ayarı olan şeyleri
  (init rc, prop, animasyon ölçeği, governor betiği) elbette burada yap.

## İlk işler
1. Dosyaları oku (README, PROJECT_MISSION, kernel-port MEMORY §17, REPORT-freedreno-a4xx-inorder), durumu özetle.
2. Ölçüm planı yaz ve cihazda uygula: kaydırma sırasında GPU saati (devfreq), CPU frekansları/governor, DDR bus
   frekansı, sıcaklıklar, SurfaceFlinger/hwui kare istatistiği (`dumpsys gfxinfo`, `dumpsys SurfaceFlinger --latency`).
   Sınırlayıcı kaynağı bul (GPU mu, CPU mu, bellek mi, termal mi).
3. Ucuz denemeler (her seferinde bir tane): GPU max_freq düzeltmesi / PLL, `FD_MESA_DEBUG=inorder`, animasyon
   ölçekleri, `wm size/density`, governor ve devfreq min frekansları, zram/lmkd, GMEM güç dizisi kontrolü.
4. Lineage'ın kendi derlemesinden bir sistem imajı seçeneğini araştır ve ayrı bir öneri olarak sun.
5. Bulduklarını dosyaya yaz (README veya yeni bir `docs/PERF-ANDROID.md`).

---
Not (2026-11-12, sohbetin sonu): iOS tarafında `FD_MESA_DEBUG=inorder` ile bozulmalar gözle "daha iyi" görünmüştü
(ölçülmedi). Bu, Android/Linux tarafındaki kernel-port/notes/REPORT-freedreno-a4xx-inorder.md bulgusuyla uyumlu.
Model önerisi: Sonnet 5.5 yüksek düşünme ile başla, derin kernel/clock/freedreno işlerinde Opus 5.5'e geç.
