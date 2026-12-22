# Sesli arama / SMS durumu (21 Aralık 2026)

## qrild (QMI VOICE + QMI WMS)

GSM sesli arama ve SMS desteği qrild'e eklendi; değişiklikler
`patches/qrild/0002-qmi-voice-wms-sms.patch` içinde (0001 üzerine artımlı).
Cihazdaki `/vendor/bin/hw/android.hardware.radio-service` bu kaynaktan derlenmiş
sürümdür.

Doğrulananlar:
- Giden SMS teslimi (`SEND_SMS`, mesaj referansı alındı).
- Gelen SMS (`newSms`, transfer-route PDU başına eksik SMSC uzunluk baytı
  eklendi; `acknowledgeLastIncomingGsmSms` QMI WMS Send Ack gönderiyor).
- Giden arama sinyalleşmesi: `DIALING -> ALERTING -> ACTIVE -> HANGUP`;
  framework `callStateChanged` bildirimleri geliyor.
- Gelen arama bildirimi (`callRing`) framework'e ulaşıyor.
- `setSimCardPower`: QMI UIM Power Off (`0x0030`) / Power On (`0x0031`);
  UIM Card Status / Slot Status indication'ları provisioning'i sıfırlıyor.

## Arama sesi (q6voice / ADSP)

Kernel tarafı: `patches/0004-q6voice-msm8952-cs-voice-call-audio.patch`.

Önceki deneme sesi iki yönde de sessiz bırakıyordu. Testlerde görülenler:
- MSM8952 stok makine sürücüsü CS aramasını `CS-VOICE` ön ucu
  (`VOC_PATH_PASSIVE`, oturum/APR portu 0) ve `"default modem voice"` pasif
  MVM/CVS oturum adıyla açıyor. Mainline DTS'teki `VoiceMMode1` ön ucu ise
  oturum/APR portu 6 ve `"11C05000"` adını kullanıyordu; ADSP komutları kabul
  ediyor ama ses köprüsü kurulmuyordu.
- Q6 düğümleri ADSP 2.6 firmware (`ADSP.8976.2.6-00140`) çalıştırıyor; CVP
  V3 (`0x13169`) komutu "unsupported" (hata 3) döndü, yani firmware CVD 2.1
  seviyesinde. V2 oturum oluşturma kullanılıyor.
- Kalibrasyon verisi yüklenmediği için CVP TX topolojisi passthrough
  (`0x10F70`) yapıldı; RX topolojisi varsayılan (`0x10F77`).
- Passive CVS oturumu eklendi, TX mute kaldırılıyor; MVM ve CVP oturum
  komut tamponları sıfırlanıyor.

Yapılan düzeltmeler:
- `msm8952-generalmobile-shamrock.dts`: `voicemode1-dai-link` silinip
  `cs-voice-dai-link` (`CS-VOICE`, pcm 6) eklendi.
- `mixer_paths.xml`: `voice-call` yolu artık
  `PRI_MI2S_RX Voice Mixer CS-Voice` ve
  `CS-Voice Capture Mixer TERT_MI2S_TX` kullanıyor.
- q6voice: CVS oturumu oluşturma/unmute, sıfırlanmış komut tamponları, stok
  akış sırası (enable CVP -> attach -> TX unmute -> start MVM).
- audio HAL (`audio_hw.c`): `voice_config` PCM periyodu
  `period_size=160, period_count=2` idi; `q6voice-dai` kısıtı
  `period_bytes_min=2048` (1024 kare) olduğu için arama anında PCM
  açılamıyordu. `period_size=1024, period_count=4` (8192 bayt tampon,
  sınırlara tam uygun) yapıldı. `audio_hal/build.sh` host clang + NDK 27
  sysroot ile çalışacak şekilde düzeltildi.

Cihaza kalıcı kurulanlar:
- `build/boot-android-shamrock-voice.img` `boot` bölümüne yazıldı (normal
  reboot sonrası pcm 6 kimliği `CS-Voice (*)`).
- `/vendor/etc/mixer_paths.xml` ve
  `/vendor/lib/modules/kernel/sound/soc/qcom/qdsp6/{q6cvp,q6mvm,q6cvs,q6voice-common,q6voice}.ko`
  güncellendi.
- `/vendor/lib/hw/audio.primary.shamrock.so` yeni build ile güncellendi
  (`period_size=1024, period_count=4`).

Yerel doğrulama (arama yapılmadan, pcm 6 capture+playback aynı anda açık):
- dmesg: `qcom-q6mvm ... session type 0 path 0 created (handle 0x..)`,
  `qcom-q6cvs ... session type 2 path 0 created`,
  `q6voice-dai ... starting path 0: name=default modem voice tx=21(a4101)
  rx=16(a4096) topo tx=0x10f70 rx=0x10f77`,
  `qcom-q6cvp ... session type 1 path 0 created`; hata mesajı yok.
- Kapatınca stop/detach/disable komutları da hatasız döndü.
- `period_size=160` ile ALSA `HW_PARAMS` reddediliyordu (tinyplay:
  "Period size is 160 frames, device only supports >= 1024 frames");
  `period_size=1024, period_count=4` ile hw_params/prepare başarılı.

Durum: Yeni `CS-Voice` yapılandırmasıyla gerçek arama sesi henüz test
edilmedi; kullanıcı yarın iki yönü ve hoparlörü test edecek.

## Olası sonraki adımlar / hata ayıklama parametreleri

Çağrı sırasında kullanılabilir runtime parametreleri (modül başına):
- `/sys/module/q6voice_common/parameters/session_name` (varsayılan
  `default modem voice`)
- `/sys/module/q6cvp/parameters/tx_topology` (varsayılan `0x10f70`)
- `/sys/module/q6cvp/parameters/rx_topology` (varsayılan `0x10f77`)
- `/sys/module/q6cvp/parameters/cvd_v22` (varsayılan `N`; bu firmware V3
  desteklemiyor, açık bırakılmamalı)

Yeni kernel modülleri `11C05000`/VoiceMMode1 veya farklı topolojilerle
denenmek istenirse modül yeniden yüklenmeden yalnızca çağrı öncesi parametre
yazılması yeterli (oturumlar her çağrıda yeniden oluşturuluyor).

Hâlâ sessizse bakılacaklar: çağrı sırasında DAPM (`/sys/kernel/debug/asoc`)
`CS-VOICE_DL1/UL1` ve AFE `PRI_MI2S_RX`/`TERT_MI2S_TX` On mu; `tinymix` ile
`CS-Voice` mixer'ları 1 mi; HAL logunda `voice call audio started` var mı;
ADSP tarafında TX/RX volume step veya ACDB kalibrasyonu gerekli mi.
