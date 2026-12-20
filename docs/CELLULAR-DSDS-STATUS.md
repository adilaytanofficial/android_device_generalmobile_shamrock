# Hücresel / DSDS durum notu (20 Ara 2026)

Bu iş burada bilerek bırakıldı; cihazdaki mevcut durum korunuyor. qrild kaynak değişiklikleri
`patches/qrild/0001-shamrock-single-sim-dsds.patch` altında repoya eklendi.

## Cihazdaki mevcut durum
- İki SIM aynı anda takılı; DSDS abonelikleri görünüyor:
  - logical slot 0 = subId 2 (SIM1)
  - logical slot 1 = subId 3 (SIM2)
  - `defaultDataSubId=3` (SIM2)
- Mobil veri SIM2 için açık; test sonunda:
  - `Active default network: 5267`
  - `MOBILE[LTE] CONNECTED`, validation passed
  - `rmnet_data0` = `10.234.57.43/29`, gateway `10.234.57.44`
  - `curl http://1.1.1.1` -> `301`
- Cihazda `vendor.radio-hal` olarak çalışan qrild yeni derlenmiş sürüm (PID test sırasında 9533).
- SystemUI, iki ayrı sinyal ikonu için yamalı APK ile çalışıyor; bu değişiklik cihazda manuel, repodan tekrar üretilebilir değil.
- Reboot atılmadı.

## Yapılan qrild değişiklikleri (`/tmp/opencode/qrild_dev`)
- `libqril/qrild_qmi.c/.h`: QMI WDS `stop_network_interface` (msg 0x21, TLV 0x01 handle) eklendi.
- `qrild/qrild_android_data.cc`:
  - `deactivateDataCall` artık WDS stop gönderiyor.
  - `_handleQmiIndications` yalnızca `QDSTATE_CONNECTING` durumundaki slotu `ARRIVE4` yapıyor.
  - `setDataAllowedResponse` çift çağrısı temizlendi.
  - Slot 1 için veri başlatmada bind subscription hâlâ `(uint8_t)mSlot` = `1`; mux her iki slot için `1` (`rmnet_data0`).
- `qrild/qrild_android_network.cc`: slot 0 otomatik veri başlatma zamanlamaları kaldırıldı; veri yalnızca framework `setupDataCall` ile geliyor.
- `libqril/qrild_link.cc`: `rmnet_data0` flag'leri yalnızca `RMNET_FLAGS_INGRESS_DEAGGREGATION` (0x1).
- Derleme: `/tmp/opencode/build_qrild18.sh /tmp/opencode/qrild_dev /tmp/opencode/qbuild`

## Açık kalan şüphe / sıradaki iş
1. SIM2 verisi çalışıyor görünse de IP, SIM1'deki eski IP ile aynı (`10.234.57.43/29`).
   QMI WDS `bind_subscription` için slot 1'e `1` gidiyor; libqmi enum'unda `1=primary`, `2=secondary`.
   Bu nedenle modelin gerçekten SIM2 aboneliğini mi kullandığı doğrulanmalı.
   Muhtemel düzeltme: `qrild_qmi_wds_bind_subscription_for(mState, qrild_sim_slot_provisioning_session(mSlot))`
   (slot 1 çift SIM'de `2`, tek SIM slot 2 fallback'inde `0`).
2. Bind subscription düzeltildikten sonra SIM1 <-> SIM2 veri geçişi iki yönlü test edilmeli:
   eski slotun `deactivateDataCall` ile durdurulduğu, yeni slotun yeni IP/doğrulama/curl aldığı kontrol edilmeli.
3. `cid` alanı bazı çağrılarda `-1960674176` gibi negatif/çöp görünüyor; ancak çalışan bağlantı ve validation
   alındığı için şu an blocker değil. Yine de handle'ın `deactivateDataCall`/WDS stop ve `getDataCallList` için
   doğru saklanması sağlamlaştırılmalı.
4. DSDS kaynak değişiklikleri `patches/qrild/0001-shamrock-single-sim-dsds.patch` olarak repoya eklendi;
   ayrıntılar `patches/qrild/README.md` içinde. Repodaki `scripts/patch_qrild_sim.py` hâlâ eski tek-SIM
   ikili yamasını kapsıyor. Derlenmiş `android.hardware.radio-service` repoya konmadı (`ril/` gitignored).
5. SystemUI yamaları (GSI'ya ait SystemUI APK'sı repoya eklenmedi; cihazda manuel uygulandı):
   - İki ayrı sinyal ikonu: decompile edilmiş
     `com/android/systemui/statusbar/pipeline/mobile/ui/viewmodel/MobileIconsViewModel$isStackable$1.smali`
     içindeki `invokeSuspend` fonksiyonunda `const/4 p0, 0x1` -> `const/4 p0, 0x0` (stacking kapalı).
   - Mobil veri/internet kapalıyken sinyalin yanındaki ünlem işaretini kaldırma: decompile edilmiş
     `com/android/systemui/statusbar/pipeline/mobile/domain/interactor/MobileIconInteractorImpl$showExclamationMarkForCellular$1.smali`
     içindeki `invokeSuspend` fonksiyonunda `:cond_18` / `:goto_18` sonucundaki `const/4 p0, 0x1` -> `const/4 p0, 0x0`
     (hücresel `showExclamationMark` her zaman false). APK AOSP platform testkey ile imzalandı; cihazda
     yalnızca SystemUI süreci yeniden başlatılarak denendi, internet kapalıyken sinyal ikonunda ünlem yok.
   Yedekler:
   - orijinal APK: `/tmp/opencode/SystemUI.apk` (cihaz yedeği `/data/local/tmp/sysui_bak`)
   - eski yamalı APK (yalnız stacking kapalı): `/tmp/opencode/SystemUI_patched.apk`
   - güncel yamalı APK (stacking + ünlem kapalı): `/tmp/opencode/SystemUI_patched2.apk`
   - Tekrar uygulanabilir smali yamaları: `patches/systemui/0001-disable-stacked-mobile-icon.patch`,
     `patches/systemui/0002-hide-cellular-exclamation-mark.patch`; kullanım adımları `patches/systemui/README.md`
6. Repoya eklenen ilgili değişiklikler:
   - `device/shamrock_vendor/overlay/ShamrockFrameworks/res/values/config.xml` (`config_num_physical_slots=2`)
   - `device/shamrock_vendor/overlay/ShamrockFrameworks.apk` (yeniden derlenmiş RRO)
   - `device/shamrock_vendor/vendor.prop` (`persist.radio.multisim.config=dsds`)
   - `patches/qrild/0001-shamrock-single-sim-dsds.patch` ve `patches/qrild/README.md`
   - `ril/` yerel/gitignored.
