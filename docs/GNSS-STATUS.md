# GNSS / GPS bring-up status

Date: 20 Dec 2026
Hardware: General Mobile GM 5 Plus (`shamrock`), MSM8952 (Snapdragon 617)
Software: LineageOS 24.0 / Android 17 GSI, mainline Linux 7.1.3

## Result

A userspace AIDL V7 GNSS HAL (`android.hardware.gnss.IGnss/default`) is now
implemented in `device/shamrock_vendor/gnss/` and integrated by
`scripts/build_vendor.sh`.

What is verified on the phone:

- The modem exposes QMI LOC (service `0x10`, version 2) on QRTR node 0 port 53.
  No SIM, modem data connection or PD-mapper userspace daemon is required for
  the LOC service to start.
- The HAL speaks QMI LOC directly over an `AF_QIPCRTR` socket. It selects
  standalone operation mode, enables NMEA GGA/RMC/GSV/GSA/VTG, registers for
  position / GNSS SV info / NMEA / engine state / fix session state events and
  starts a periodic session (default 1000 ms, configurable with
  `setPositionMode`).
- Direct binder test (`IGnss::setCallback/start/startSvStatus/startNmea`)
  received `SESSION_BEGIN`, `ENGINE_ON`, `SESSION_END` and NMEA callbacks
  (`$GPVTG`, `$GPGSA`, `$GPGGA`, `$GPRMC`). Position / SV indications are parsed
  when the modem reports them; only `sessionStatus == SUCCESS` reports are
  forwarded as `GnssLocation` (intermediate IN_PROGRESS reports with coarse
  fallback coordinates are ignored).
- Android 17 framework integration works: with the VINTF manifest declared,
  `servicemanager` logs `Found android.hardware.gnss.IGnss/default in device
  VINTF manifest`, `GnssJni` gets AIDL version 7, `GnssManager` initializes the
  HAL, and LocationManager lists the `gps provider` as enabled.
- The framework calls `getExtensionPsds()` unconditionally even though AIDL
  marks it nullable; a minimal non-null `IGnssPsds` stub (and non-null stubs for
  batching / geofence / nav-message / measurement corrections) is provided to
  avoid a crash in `GnssPsdsAidl::setCallback`.
- `gps provider` shows the HAL capabilities
  `[SCHEDULING SATELLITE_BLOCKLIST TOTAL_POWER]` and the five declared signal
  types (GPS, GLONASS, BeiDou, Galileo, SBAS).

## Satellite fix test

Indoor runs so far produced valid NMEA/status traffic and occasionally one
weak BeiDou SV, but no 3D fix (no satellites visible reliably from the desk).
Standalone satellite acquisition needs open sky / a window; no SIM or internet
is required. Test with a location app (e.g. Google Maps) with Location enabled
and wait 1-3 minutes near a window or outdoors.

## Files

- `device/shamrock_vendor/gnss/Gnss.cpp` - QMI LOC client + AIDL V7 HAL
- `device/shamrock_vendor/gnss/gen/` - generated AIDL V7 NDK headers/sources
- `device/shamrock_vendor/gnss/include/` - binder NDK headers (build dependency)
- `device/shamrock_vendor/gnss/build.sh` - standalone NDK r27c build script
- `device/shamrock_vendor/gnss/android.hardware.gnss-service.shamrock.{rc,xml}`
- `scripts/build_vendor.sh` - installs binary/rc/VINTF manifest and SELinux
  `qipcrtr_socket` / binder allows for `hal_gnss_default`

## Known limits / next steps

- Open-sky fix and multi-constellation lock need to be confirmed on the phone.
- No AGPS/SUPL, measurements, navigation messages, geofencing, batching or
  PSDS injection yet (stubs return OK). Standalone GNSS works without them.
- SIM2 data switch and VoLTE/VoWiFi remain separate open items (see
  `docs/CELLULAR-DSDS-STATUS.md`, `docs/IMS-STATUS.md`).

## Test notes - 20 Dec 2026 (end of session)

Committed and pushed to fork `last`:

- `65cfe98` - `gnss: add AIDL V7 QMI LOC HAL for standalone satellite fixes`
  (HAL source, generated AIDL V7 NDK headers, binder NDK headers, rc/xml,
  build script, `scripts/build_vendor.sh` integration, docs).

Device state (`b77b9089`) at end of session:

- `/vendor/bin/hw/android.hardware.gnss-service.example` was updated live to the
  committed stable build; `/vendor/etc/init/android.hardware.gnss-service.shamrock.rc`
  and `/vendor/etc/vintf/manifest/android.hardware.gnss-service.shamrock.xml`
  are installed on `/vendor`. After the reboot during testing, init started
  `vendor.gnss-shamrock` automatically as `u:r:hal_gnss_default:s0`.
- Android framework sees the HAL:
  - `GnssJni: Successfully got GNSS AIDL handle. Version=7`
  - `GnssManager: gnss hal initialized` / `gnss hal started`
  - LocationManager has `gps provider ... enabled=true allowed=true`
  - GNSS capabilities: `SCHEDULING`, `SATELLITE_BLOCKLIST`, `TOTAL_POWER`,
    signal types for GPS/GLONASS/BDS/Galileo/SBAS.
- The non-null `IGnssPsds` stub fixed the Android 17 crash in
  `libservices.core-gnss.so` (`GnssPsdsAidl::setCallback`). Non-null stubs are
  also returned for batching / geofence / navigation-message / measurement
  corrections.
- Direct HAL test client (`/tmp/opencode/gnss_test`, `/tmp/opencode/gnss_test.cpp`)
  verified `setCallback`, `startSvStatus`, `startNmea`, `setPositionMode`,
  `start`/`stop`: got `SESSION_BEGIN`, `ENGINE_ON`, `SESSION_END` and NMEA
  `$GPVTG` / `$GPGSA` / `$GPGGA` / `$GPRMC`. `locprobe2` confirmed the raw QMI
  LOC indications; `set operation mode standalone` and NMEA GGA/RMC/GSV/GSA/VTG
  are sent by the HAL.
- Indoor/on-desk test result: HAL consistently saw only **1-2 satellites**
  (BeiDou; dumpsys GNSS KPI showed `Used-in-fix constellation types: BEIDOU`)
  and never reached a fix. Google Maps requested `gps provider` at high accuracy
  (`WorkSource{10175 com.google.android.apps.maps}`) and HAL received SV status
  indications, but `last location=null` and `mStarted` toggled as Maps gave up.
  This matches insufficient indoor satellite visibility (4+ SVs needed); not yet
  tested outdoors/open sky.
- Google Maps/GMS test setup on device (not part of repo):
  - Installed `updated_apps_20261215_v2` split APKs for Google Play services
    `26.49.34` and Maps `26.50.01` with `adb install-multiple -r -g`; granted
    fine/coarse/background location permissions; Maps UI loads and requests GPS.
  - Play Services is a data app (not privileged system app) and crashes on
    `android.permission.MANAGE_USERS` / `CREATE_USERS` (`SecurityException` in
    `UsageReportingChimeraService`). Missing GSF also caused GMS to fail first;
    installed a locally patched/re-signed GSF (`/tmp/opencode/gsf_patch/GSF-patched.apk`,
    based on PixelOS `GoogleServicesFramework.apk`, manifest had `sharedUserId`
    and duplicate provider `com.google.android.gsf.gservices` removed). GMS still
    crashes due to missing privileged perms, but Maps still loads and issues GPS
    provider requests. Proper fix if Maps feature gaps matter: install GMS/GSF as
    system/priv-app with GApps permissions or use a lighter location test app.
- `/tmp/opencode`: `gnss_test` + `gnss_test.cpp` (binder client), `locprobe2`
  (QMI probe), `gsf_patch/` (patched GSF), `build_gnss.sh` /
  `build_gnss_nostab.sh` (local clang-18 + NDK17 build helper; committed
  `build.sh` targets NDK r27c like the other shamrock HALs).

## Next session

1. User tests outdoors / balcony with clear sky, screen on, Maps open, blue
   location button, wait 1-5 min (standalone cold start; no SIM/data required).
   If still only 1-2 satellites outdoors, investigate:
   - GNSS RF/LNA/antenna path and modem constellation configuration (why only
     BeiDou seen; check QMI LOC configuration / stock qti HAL behavior).
   - Whether a `QMI_LOC_SET_GNSS_CONSTELL_REPORT_CONFIG` / other QMI config or
     modem NV setting is needed to enable GPS/GLONASS/Galileo.
   - Kernel/memshare GPS memory allocation state if the engine is impaired.
2. If fix works but TTFF is very long, consider implementing time injection
   (`injectTime` / QMI UTC time injection) and/or AGPS/SUPL support; standalone
   first fix may need several minutes without almanac/ephemeris.
3. Re-check framework integration after any HAL change; rebuild vendored image
   with `scripts/build_vendor.sh` and verify `vendor.gnss-shamrock` starts.
