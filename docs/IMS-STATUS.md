# IMS / VoLTE / VoWiFi durum notu (20 Ara 2026)

Bu iş burada bırakıldı; ayrıntılar aşağıda, tek SIM ile devam edilecek.

## Cihazdaki mevcut durum
- Tek SIM (slot 2 / subId 2) aktif; `defaultDataSubId=2`.
- FlossIMS APK'sı (`com.langsdorff.flossims`) cihaza kuruldu:
  - GSI payload: `/system/product/etc/gsi_payloads/ims/unisoc.apk`
  - Platform testkey ile yeniden imzalanmış kopya: `/tmp/opencode/ims/FlossIMS-platform.apk`
  - `/data/app/.../com.langsdorff.flossims-.../base.apk` olarak kurulu (shared uid
    `android.uid.system`; platform imzası sayesinde kabul edildi).
- Overlay açık: `com.langsdorff.overlay.ims_telephony`
  (`config_ims_mmtel_package = com.langsdorff.flossims`).
- FlossIMS izinleri verildi; `cmd phone ims get-ims-service -d -s 1` artık
  `com.langsdorff.flossims` döndürüyor ve FlossIMS prosesi çalışıyor.
- VoLTE/VoWiFi'yi zorlayan geçici debug prop'ları, IMS APN deneme döngüsünü
  durdurmak için şu an kapalı:
  - `persist.dbg.volte_avail_ovr=0`
  - `persist.dbg.vt_avail_ovr=0`
  - `persist.dbg.wfc_avail_ovr=0`
  - `persist.dbg.allow_ims_off=0`
  - `persist.dbg.ims_volte_enable=0`
  - `settings global enhanced_4g_mode_enabled=0`
  - `persist.sys.phh.ims.floss=true` bırakıldı.

## Ana engel
Android VoLTE açıkken `apn 'ims'` (`supportedApnTypesBitmap=64`, IMS) için WWAN
`setupDataCall` çağırıyor. Mevcut `qrild` (`qrild_android_data.cc`) yalnızca
`internet` / default APN profilini kabul ediyor; IMS profilini
`ERROR_UNSPECIFIED` ile reddediyor. Bu da hızlı bir IMS APN bağlantı denemesi
döngüsü ve `NetworkAgentInfo{extra: ims}` spam'i oluşturuyordu.

## Sıradaki adımlar
1. `qrild` tarafında IMS APN/PDN desteği ekle:
   - `RadioData::setupDataCall` içinde `ims` APN / IMS capability profilini kabul et.
   - IMS PDN ile internet PDN'ini birlikte yönetebilmek için ayrı WDS çağrısı/mux
     ve `rmnet_dataX` arayüzü veya çağrı bazlı handle/state ayrımı tasarla.
   - Mevcut tek `mDataState`/`mLastResult` modeli aynı slotta iki eşzamanlı PDN'i
     (internet + ims) desteklemiyor; gerekirse yeniden düzenle.
2. IMS APN çağrısı başarıyla kurulduktan sonra FlossIMS'in IMS registrasyon
   loglarını (`SipHandler`, `SipRegister`, `ImsResolver`) incele; P-CSCF, AKA/IPsec
   ve Vodafone TR (28602) için gerekli carrier config/APN ayarlarını doğrula.
3. VoLTE çalıştıktan sonra VoWiFi için `com.google.android.iwlan` / QNS ve
   `carrier_wfc_ims_available_bool` / `wfc_ims_enabled` ayarlarını test et.
4. Carrier config override kalıcılığı: `cmd phone cc set-value -s 1 -p ...` ile
   verilen `carrier_volte_available_bool` / `carrier_wfc_ims_available_bool`
   değerleri phone restart sonrasında tekrar `false` görünüyor; kalıcı yol
   (vendor/overlay veya init script) bulunmalı. Şu an geçici override'lar yok.
5. Test sırasında dikkat: VoLTE debug prop'ları açıkken qrild IMS APN'yi reddettiği
   için hızlı retry döngüsü oluşuyor; qrild düzeltilmeden tekrar açma.
