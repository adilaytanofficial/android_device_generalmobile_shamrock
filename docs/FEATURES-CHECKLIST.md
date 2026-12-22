# GM 5 Plus (shamrock) Android 17 özellik listesi

Kaynak: 7bedada üzerinde 2026-12-16 yapılan kontroller (adb). Kernel 7.1.3 #32, LineageOS 24.0 GSI, `build/vendor_shamrock.img` (16 Ara).
İşaretler: [x] çalışıyor (ölçüldü), [~] kısmen, [ ] çalışmıyor, [?] test edilmedi, [-] donanımda yok.

## Açılış ve sistem
- [x] Bilgisayarsız açılış (lk2nd -> boot bölümündeki Android imajı)
- [x] Açılışta şarj LED'i ~10 sn'de yanıyor; lk2nd splash'ı ekstra splash/boşluk olmadan boot animasyonuna kadar ekranda kalıyor (20 Ara: kernel cont-splash handoff + HWC ilk modeset erteleme, `drm_kms_helper.fbdev_emulation=0`, `on fs` LED/ışık HAL başlatma)
- [x] Kapalıyken kablo takınca şarj ekranı (20 Ara): `charger` servisi minui/DRM'de 16-bit RGB565 seçip 32-bit çizimle tampon taşması yapıp SIGSEGV oluyordu; `ro.minui.pixel_format=BGRA_8888`, DRM/MSM modül yükleme, health HAL ve şarj modu ışık HAL'i eklendi. Şarj modunda `charger` çalışıyor, ekran çiziliyor ve LED yanıyor (PON1 ile `androidboot.mode=charger` testi)
- [x] /data, /metadata ext4; system_server kararlı
- [x] adb (USB ve Wi-Fi, `adb tcpip`)
- [x] Uzak işlemciler (modem, ADSP, WCNSS) ada göre başlatılıyor (remoteprocN numarası açılıştan açılışa değişiyor)
- [?] MTP (USB dosya aktarımı): USB yapılandırması yalnızca `adb`; denenmedi
- [?] Uyku (suspend): `suspend_stats` success 0 / fail 0, mem_sleep yalnızca `s2idle`; ekran kapalı uzun süre ölçülmedi
- [~] Termal: `thermal-example` HAL çalışıyor (örnek HAL, gerçek kısıtlama kernel trip'lerinde)

## Ekran ve grafik
- [x] Ekran 1080x1920, dokunmatik (Goodix gt970)
- [x] GPU (Adreno 405, Mesa freedreno), GEM sızıntısı düzeltildi
- [~] Akıcılık (19 Ara, 1080p, soğuk): çekmece 37-40, bildirim paneli 37-42, Ayarlar 36-46 fps (hedef 60); kare başına CPU ~15-20 ms + GPU ~14 ms
- [x] HWC overlay (19 Ara): drm_hwcomposer HWC3 + kernel mdp5 pipe düzeltmesi; katmanlar MDP düzlemlerine gidiyor (Boosted renk modunda hâlâ GPU)
- [x] Parlaklık slider'ı (yeni ışık HAL'i, `1a98000.dsi.0`)
- [x] Otomatik parlaklık: çalışıyor (aşağıda "Otomatik parlaklık" ve "Işık sensörü")

## Güç
- [x] Pil yüzdesi, voltaj, sıcaklık Android'de gerçek (sağlık HAL patch'i)
- [x] USB şarj: 500 mA (SDP) ve 1500 mA port; ekran açıkken +0,6-1 A ölçüldü
- [?] Duvar adaptörü (DCP) akım sınırı ölçülmedi
- [ ] Charge counter / çevrim sayısı: kernel sağlamıyor (0)

## Kablosuz
- [x] Wi-Fi (wcnss): 2,4 ve 5 GHz (16 Ara). Büyük paketler gidemiyordu (>= 800 B ping ~%100 kayıp, tarayıcı
      TLS'te ERR_CONNECTION_ABORTED). Kernel'de iki düzeltme: wcnss_ctrl NV'yi 4 bayt kaymış gönderiyordu
      (stok gibi geçerlilik bit haritası atlanıyor -> firmware kalibrasyon/güç tablolarını okuyor) ve RF PA
      stoktaki gibi l9 3,3 V'tan besleniyor (l17 2,85 V'tu). Sonra: 1472 B'ye kadar %0 kayıp, ilk ölçümde
      2,4 GHz ~13-19 Mbit/s indirme, 5 GHz ~10 Mbit/s (eski ölçüm; 20 Ara sonuçları aşağıda)
- [x] Wi-Fi hız ve WPA3-SAE doğrulaması (20 Ara, iperf3 cihaz ↔ PC, `dahil` AP): 5 GHz 5640 MHz (HT40 MCS7
      150 Mbit/s PHY, -52 dBm) ~100-104 Mbit/s gönderim / ~119-122 Mbit/s indirme; 2,4 GHz 2457 MHz
      (-44 dBm) ~10-12 Mbit/s gönderim / ~38-53 Mbit/s indirme (asimetrik). IRIS chip ID `0x0400` =
      WCN3660B: 802.11n 1x1 HT20/HT40, 802.11ac/VHT yok (`iw phy` yalnız HT20/HT40 listeliyor)
- [x] Wi-Fi açılışta kendiliğinden açılıyor (16 Ara düzeltildi: WCNSS artık post-fs'te başlıyor; önce boot_completed sonrası açılıyordu, wlan0 71 sn'de geliyordu ve Android Wi-Fi'yi "başarısız" sayıp kapalı bırakıyordu)
- [x] Wi-Fi 5 GHz: çalışıyor (HT40, MCS 7, 150 Mbit/s PHY)
- [x] 5 GHz WPA3-SAE (20 Ara): "Xiaomi 17" (RSN-PSK+SAE, MFPC) 5200 MHz'de gerçek SAE ile bağlandı;
      wpa_supplicant `KEY_MGMT SAE` (0x400, PSK'e düşmedi) ve grup 19/20/21 ile PT türetimi gösterdi;
      link 11n HT40 120-135 Mbit/s. SAE kullanıcı alanında/mac80211 üzerinden yürüyor
- [x] Wi-Fi hotspot (20 Ara): 2,4 GHz WPA2 SoftAP (`hostapd`, kanal 2437 MHz, `wlan0` 10.183.5.31/24) başlatıldı;
      POCO X3 NFC bağlandı (10.183.5.25), `1.1.1.1` ping %0 kayıp (~33-50 ms) ve `google.com` DNS/ICMP (~40 ms)
      mobil veri (`rmnet_data0`) üzerinden çalıştı. Test sonunda hotspot kapatıldı, POCO önceki Wi-Fi ağına döndü;
      5 GHz ve bridged mod denenmedi
- [x] Bluetooth açılıyor (16 Ara düzeltildi): açılıştan sonra durum ON, adres atanıyor, tarama başlıyor. İki neden vardı:
      (1) HAL hci0'ı rfkill ile engelleyip user channel açıyordu, 7.1 kernel engelli cihazı açmıyor (`-ERFKILL`) -> `scripts/patch_bt_hal.py`;
      (2) yığın Android'e özgü LE komutu (0xfd57) gönderince WCNSS yanlış opcode'la cevap veriyordu -> `bluetooth.core.le.vendor_capabilities.enabled=false`
- [x] Bluetooth cihaz bulma, eşleşme, kulaklık/ses (20 Ara): POCO X3 NFC (telefon) ve QCY-T13 ile eşleşme doğrulandı; taramada LE cihazları (Xiaomi Smart Band 8, QCY-APP) görüldü; QCY-T13 A2DP (AAC) bağlandı ve ses çalma `bt_a2dp` üzerinden doğrulandı; HFP de bağlanıyor, görüşme/mikrofon sesi denenmedi
- [x] Hücresel (20 Ara): LTE kaydı (VODAFONE TR / 28602), IMSI/ICCID/abonelik ve mobil veri çalışıyor.
      `scripts/patch_qrild_sim.py` (pristine qrild -> `ril/qrild/android.hardware.radio-service`) şunları yapıyor:
      (1) UIM `read_result` TLV'sine 2 baytlık uzunluk öneki için `qmi_tlv_get_array(..., len_size=2)` ve fazladan
      bayt atlama düzeltmesi (önce ICCID başına `00` ekliyor/son baytı düşürüyordu); (2) `getImsiForApp` içinde
      EF_IMSI okuma (USIM yolu 3F00/7FFF, dosya 6F07, primary-GW oturum tipi 0, DF_GSM yolu yedeği) ve TS 24.008
      IMSI BCD çözümü (ilk oktet üst nibble ilk hane + alt nibble OE/parite, sonra nibble-swap BCD, F dolgusu);
      (3) `select_card` ile dolu UIM kartını (`cards[0]` veya `cards[1]`, applications_n > 0) dinamik seçme,
      hesaplanan slotu provision etme ve `getIccCardStatus` alanlarını seçilen karta göre doldurma; (4) EF_ICCID
      okumasında `card-slot-1` yerine primary-GW tip 0. Sonuç: 15 haneli IMSI, `gsm.sim.operator.numeric=28602`,
      `alpha=Vodafone`, `iso-country=tr`, LTE varsayılan veri ağı `CONNECTED` (`rmnet_data0` IP alıyor). SIM
      değişimi sonrası ilk açılışta bir kez geçici WDS `get_current_settings` hatası görüldü; radio-hal restart/temiz
      reboot sonrası tekrarlanmadı. Sesli arama ve SMS qrild'e eklendi (`patches/qrild/0002-qmi-voice-wms-sms.patch`):
      QMI VOICE ile dial/answer/hangup/call list ve çağrı durumu bildirimleri, QMI WMS ile giden/gelen SMS ve
      incoming SMS ack. Giden SMS teslimi (`SEND_SMS`) ve gelen SMS (`newSms`) doğrulandı; giden/gelen arama
      sinyalleşmesi `DIALING -> ALERTING -> ACTIVE -> HANGUP` çalışıyor. Arama sesi için bkz. "Ses / Arama sesi"
- [~] İkinci SIM yuvası / DSDS (20 Ara): `cards[0]`/slot 1 ve `cards[1]`/slot 2 ayrı ayrı takıldığında kart otomatik
      algılanıyor; her iki slotta da IMSI/ICCID/operatör ve LTE veri çalışıyor. Çift SIM aynı anda takılıyken iki
      abonelik ve iki AIDL radyo servisi (`/slot1`, `/slot2`) görünüyor (subId 2/3). SIM1 verisi çalışıyor; SIM2
      verisi bağlanıp doğrulanıyor ancak slot1 WDS bind subscription değeri ve SIM1 <-> SIM2 veri geçişi hâlâ
      doğrulanmalı; ayrıntılar `docs/CELLULAR-DSDS-STATUS.md`, kaynak yaması `patches/qrild/`.
- [ ] VoLTE / VoWiFi (20 Ara): desteklenmiyor. Vendor VINTF manifestinde `android.hardware.radio.ims` yok
      (`Could not find android.hardware.radio.ims.IRadioIms/slot1 in the VINTF manifest`), Android logu
      `registerImsRegistrationCallback: registration failed, no ImsService available. Exception: code: 2` veriyor,
      `persist.sys.phh.ims.caf/floss/sec=false`, Vodafone TR carrier config'inde `carrier_volte_available_bool=false`
      ve `carrier_wfc_ims_available_bool=false`
- [x] Modem (MSS): 50 sn'de bir "Watchdog detects stalled initialization" çökmesi düzeldi (16 Ara). Neden: vendor'a
      glibc `libqrtr.so` kopyalanıyordu -> rmtfs/tqftpserv başlayamıyordu -> modem EFS'ini okuyamıyordu. db845c'nin
      bionic libqrtr'ı geri; kullanıcı alanı pd-mapper kapalı (kernel qcom_pd_mapper var). 190 sn'de 0 çökme, modem
      NAS/WDS/UIM/voice/WMS/LOC/IMS servislerini yayınlıyor
- [x] SIM (20 Ara): UIM slot 2 (`cards[1]`) ve slot 1 (`cards[0]`) tek tek takılarak doğrulandı; dinamik kart seçimi
      ile kart `CARDSTATE_PRESENT`/uygulama `READY`, ICCID (`899002930…` / `899002922…`), 15 haneli IMSI
      (`286020343…` / `286027349…`), `gsm.sim.state=LOADED`, operatör `Vodafone`/`28602`, ülke `tr`,
      SubscriptionManager aboneliği ve varsayılan data/voice/SMS subscription'ı oluşuyor. Çift SIM (DSDS)
      kısmen çalışıyor; ayrıntılar için yukarıdaki Hücresel/İkinci SIM yuvası maddelerine ve
      `docs/CELLULAR-DSDS-STATUS.md` dosyasına bakın.
- [~] GPS / GLONASS / BeiDou / Galileo (20 Ara): kendi AIDL V7 GNSS HAL'imiz (`device/shamrock_vendor/gnss`, `IGnss/default`)
      modemdeki QMI LOC servisine (QRTR servis `0x10`, node 0 port 53) doğrudan bağlanıyor; SIM veya veri gerekmiyor.
      Standalone mod, NMEA (GGA/RMC/GSA/VTG; GSV istendi), oturum/motor durumu callback'leri ve Android 17 `gps provider`
      kaydı doğrulandı (`GnssJni: Successfully got GNSS AIDL handle. Version=7`, `GnssManager: gnss hal initialized`,
      `gps provider enabled=true`). Açık gökyüzü uydu fix testi kullanıcı tarafından Google Maps ile yapılacak
- [-] NFC, parmak izi: stok yapılandırmada yok (donanımda olmadığı varsayılıyor)
- [ ] FM radyo: donanım ve stok desteği var (WCN3660B FM, stok DTS `qcom,iris-fm` / APPS_FM SMD portu,
      `CONFIG_RADIO_IRIS`, `BOARD_HAVE_QCOM_FM`, FMRadio/libfmjni; kulaklık anten gerekli). Mainline 7.1.3
      kernelde `radio-iris` sürücüsü/DT düğümü yok, bu yüzden `/dev/radio0` (eski `/dev/radio`) oluşmuyor

## Ses
- [x] Hoparlör (16 Ara): ses kartı "gm-shamrock" geliyor (kernel q6afe yaması: ADSP 2.6'da codec saati Primary MI2S
      portundan açılıyor, port yoktu -> codec bağlanmıyordu). db845c HAL seçiliyor (`ro.hardware.audio.primary`),
      açılışta kart bekleniyor ve qdsp6 ön uçları bağlanıyor (`shamrock_audio_init.sh`). Kullanıcı tonu duydu;
      Android'den çalma (Twelve) PCM'i RUNNING yaptı
- [x] Mikrofon (16 Ara): Android kaydı çalışıyor (AAudio -> audioserver -> shamrock HAL, `builtin_mic` yolu). db845c HAL yanlış PCM aygıtı (3) ve 32 bit format kullanıyordu; pcm 1 + S16_LE yapıldı. Hoparlör tonu sırasında rms 3 -> 60
- [x] Ahize (16 Ara): `earpiece` yolu (stok "handset": RX1 -> EAR PA); kullanıcı kulakla duydu
- [~] Arama sesi (21 Ara): q6voice/MVM/CVS/CVP yolu tamamlandı; MSM8952 CS araması stok sürücüdeki gibi
      `CS-Voice` ön ucu (pcm 6, `VOC_PATH_PASSIVE`/oturum 0, `"default modem voice"` eşleşmesi) üzerinden açılıyor.
      HAL `IN_CALL` modunda `voice-call` yolu (`PRI_MI2S_RX Voice Mixer CS-Voice` +
      `CS-Voice Capture Mixer TERT_MI2S_TX`) + ahize/hoparlör/kulaklık ve mikrofon yolu uyguluyor; RX dijital
      kazanç (-30..0 dB), mikrofon kapatma TX1 ile. Kernel'de pasif CVS oturumu oluşturuluyor, CVP TX topolojisi
      kalibrasyonsuz firmware'de sessizlik vermemesi için passthrough (`0x10F70`), CVP komut tamponu sıfırlanıyor
      (`patches/0004-q6voice-msm8952-cs-voice-call-audio.patch`). HAL'deki `voice_config` periyodu
      (`period_size=160`) `q6voice-dai` sınırının (`>=1024` kare / `2048` bayt) altında olduğu için
      `1024 kare x 4 periyot` yapıldı; bu olmadan arama anında PCM open `EINVAL` alıyordu. Yerel olarak
      pcm 6 capture+playback aynı anda açılıp ADSP yol başlatma doğrulandı (MVM/CVS/CVP oturumları
      "default modem voice" adıyla oluştu, hata yok). Gerçek aramada eski `VoiceMMode1`/`11C05000` yolu iki
      yönde sessizdi; yeni `CS-Voice` yolu ve düzeltilmiş HAL cihaza kalıcı kuruldu, gerçek arama sesi testi
      kullanıcı tarafından yapılacak. Ayrıntılar: `docs/VOICE-CALL-STATUS.md`
- [~] Kulaklık (21 Ara): `headphones` yolu ve jak algılama çalışıyor: JBL Tune 160 (kablolu 3.5 mm TRRS)
      takılınca `SW_HEADPHONE_INSERT` geliyor, `Headphone Jack: On` oluyor, 440 Hz test tonu kulaklıkta duyuldu.
      **Headset mikrofonu çalışmıyor:** `SW_MICROPHONE_INSERT` hiç gelmiyor, Android `headphone (type 0x8)` /
      `Mic Jack: Off` görüyor, kumanda tuşu giriş olayı üretmiyor; manuel `headset_mic` (ADC2/INP2) kaydı sessiz
      (RMS ~1.6), dahili mikrofon aynı yolla normal (RMS ~21.8). DTB'ye MBHC threshold'ları + micbias 2800 mV
      eklendi ve yeni DTB flash'landı, cross-conn GPIO 63 elle denendi; sonuç değişmedi. Kulaklık mikrofonu başka
      bir combo-jaklı cihazda doğrulanıp kernel PM8950 MBHC sürücüsüne bakılacak. Ayrıntılar:
      `docs/AUDIO-HEADSET-STATUS.md`
- [~] Bluetooth ses (20 Ara): QCY-T13 A2DP (AAC) üzerinden kayıt/müzik çalma doğrulandı (aktif çıkış `bt_a2dp`); HFP bağlı ama SCO/görüşme sesi denenmedi

## Kamera ve medya
- [ ] Arka kamera: kernel'de CAMSS + imx258 var, Android kamera HAL'i yok (0 kamera)
- [ ] Ön kamera: sensör kernel'de algılanmamış
- [ ] Fener (flash LED): `white:flash` LED'leri kernel'de var; Android feneri kamera HAL'i ister
- [x] Video donanım hızlandırma (21 Ara): MSM8952 Venus (HFI 1xx, firmware VIDEO.VE.1.10-00058) mainline kernel'e eklendi (`venus` DTS düğümü, `gcc-msm8952` saat/GDSC düzeltmeleri, `msm8952` Venus kaynağı, 2 vcodec core, HFI 1xx H.264 transform 8x8 atlama, HEVC decode kaydı, H.264+HEVC decoder / H.264 encoder). Android tarafında Android 11 `external/v4l2_codec2` HAL'i (kaynak yaması `patches/v4l2_codec2/0001-shamrock-venus-codec2-support.patch`, derleme/staging `device/shamrock_vendor/v4l2_codec2/`) kullanılıyor: encoder/decoder MMAP+CPU copy (Venus NV12 padding'i ve gralloc DMABUF uyumsuzluğu nedeniyle), CSD'nin ilk kareye eklenmesi, A15 uyumlu decoder blok havuzu/parametreleri ve drain düzeltmesi. Android 15 istemcisi için `/dev/ion -> /dev/dma_heap/system` symlink'i ve `debug.stagefright.c2-poolmask=851968` ayarı eklendi. MediaCodec NDK testleri (21 Ara, 320x240): `c2.v4l2.avc.encoder` 4 kare + 33 bayt CSD, `c2.v4l2.avc.decoder` 2 kare + EOS, `c2.v4l2.hevc.decoder` 5 kare + EOS; cihaz testler boyunca canlı kaldı. Ayrıca 1080p H.264 video Gallery'de SurfaceView üzerinde tam olarak oynatıldı (CSD parçaları birleştirildi, çıkış bloklarına `GPU_TEXTURE` eklendi) ve 1080p H.264 + AAC stereo sesli videolar (Big Buck Bunny/Sintel fragmanları) ses track'i aktif şekilde doğrulandı. Lineer tamponlar için A11 `C2AllocatorIon`'a DMA-BUF heap uyumluluğu eklendi (`patches/v4l2_codec2/0002-android11-dmabuf-heap-compat.patch`), `debug.stagefright.c2-poolmask=327680` ve `debug.c2.use_dmabufheaps=1` kullanılıyor. Donanım H.265 encode desteklemiyor; VP8/VP9 reklam edilmiyor. Ayrıntılar: `docs/VIDEO-STATUS.md`

## Sensörler
- [x] İvmeölçer, jiroskop, manyetometre, yakınlık: Android'de görünüyor (16 Ara). Sensörler ADSP'de (SMGR, QMI 256);
      SMGR önce sensör kayıt defterini (QMI 271) bekliyor -> `qcom_sns_reg`, firmware `qcom/sensors/sns.reg` ->
      `/mnt/vendor/persist/sensors/sns.reg`. ADSP artık post-fs'te başlıyor (sensorservice listeyi bir kez okuyor).
      Kendi AIDL sensör HAL'imiz (`device/shamrock_vendor/sensors`, V2, FMQ elle) IIO buffer'larını okuyor.
      Doğrulandı: masada yüzü yukarı ivmeölçer z=+9,71; yakınlık yakın/uzak olayları; AOSP füzyon sensörleri geldi.
      Ekran döndürme kullanıcı tarafından denenmedi
- [x] Işık sensörü (LTR579 ALSPS, LiteOn): SMGR prox/light sensörünün ikincil veri türü; kernel'de `qcom-smgr-light`,
      HAL'de LIGHT (on-change, lux = ham/65536). Doğrulandı (16 Ara): ışık/el ile 0-174 lux anlık değişiyor
- [x] Otomatik parlaklık: GSI'da lux->parlaklık eğrisi yoktu (`mAutoBrightnessAvailable=false`), açılsa da manuelde
      kalıyordu. Vendor overlay `ShamrockFrameworks.apk` eğriyi ekliyor; panel ışıkla 8-225 arasında değişti (16 Ara).
      Hızlı ayarlardaki yuvarlak A/M düğmesi aç/kapa; çubuktaki güneş simgesi sadece gösterge
- [x] Kernel düzeltmesi: `qcom_smgr` probe hata yolunda QMI soketini kapatmıyordu; geç gelen cevap kernel panic yapıyordu
- [x] Otomatik ekran döndürme (16 Ara): db845c tabanı `persist.demo.rotationlock=1` koyuyordu (HDMI için sabit yatay), WindowManager sensörü ve kullanıcı kilidini yok sayıyordu. vendor.prop'ta 0 yapıldı; 0/90/180/270 doğrulandı. Ana ekran (launcher) bilerek dönmez

## Diğer donanım
- [x] Güç ve ses tuşları (pm8941_pwrkey, resin, gpio-keys) kernel'de var
- [x] Titreşim (20 Ara): kendi AIDL vibrator HAL'imiz (V2, `device/shamrock_vendor/vibrator`), `spmi_haptics` force-feedback
      cihazına FF_RUMBLE yazıyor; genlik, TICK/CLICK/HEAVY_CLICK/DOUBLE_CLICK. Android 1 sn / 1,5 sn titreşim
      komutları "finished" kaydetti ve kullanıcı titreşimi hissetti
- [x] Bildirim/şarj LED'i (RGB, red/green/blue:status): ışık HAL'i ATTENTION > NOTIFICATIONS > BATTERY lambalarını
      sunuyor, yanıp sönme HAL içinde (kernel'de timer trigger yok). Android 17, system paketlerini hedefleyen vendor
      RRO'ları yok saydığı için `ShamrockLeds.apk`/`config_deviceLightCapabilities` etkisiz; HAL artık framework ışığı
      yokken `qcom-battery/status` + `capacity` okuyor: ≤%15 kırmızı, şarj olurken sarı, ≥%90 veya Full yeşil; mavi
      bildirim kanalı. Normal Android'de %70 şarjda sarı (255/255/0) ve şarj modunda aynı davranış doğrulandı (20 Ara);
      bildirim ışığı sadece ışık isteyen bildirim kanallarında yanar, gerçek mesajla test edilmedi
- [x] SD kart (16 Ara): başka cihazda "dahili depolama" olarak şifrelenmişti; kullanıcı onayıyla taşınabilir (FAT32) biçimlendi, 58 GB, yazma 24 MB/s, okuma 79 MB/s. exFAT kernel'de yok
- [?] USB OTG: denenmedi

## Açılış uyarısı
- [x] "Cihazınızla ilgili dahili bir sorun oluştu" (16 Ara): VINTF uyumsuzluğu. db845c cihaz matrisi system-sdk "VanillaIceCream" (kod adı) istiyordu, GSI sayı listeliyor (29..37); build_vendor.sh 35 yazıyor. Kalan kernel 7.1 uyumsuzluğu (`vintf` aracında görünür) açılış kontrolünü etkilemiyor
