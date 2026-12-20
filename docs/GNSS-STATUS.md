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
