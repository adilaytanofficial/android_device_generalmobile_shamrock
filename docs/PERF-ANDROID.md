# Android 17 on shamrock: performance findings (2026-11-12)

Everything here was measured on the phone (serial 7bedada) unless marked "not measured".
Scripts: `scripts/perf_scroll.sh` (Settings scroll + gfxinfo), `scripts/framestats.py` (per-phase breakdown).

## Setup that was measured
- Kernel 7.1.3-shamrock+ #31 (21 Oct 17:30), RAM boot of `build/boot-android-shamrock.img`.
- system = eyzner LineageOS 24.0 GSI `arm64_bvN` 2026-10-29 (unofficial, vanilla, ext4), flashed to p18.
- vendor = `build/vendor_shamrock.img` (22 Oct), flashed to p21. userdata (p48) re-made as ext4.
- Not an official LineageOS GSI: LineageOS publishes none. Community builds only (eyzner has 24.0, MisterZtr stops at 23.2).

## Boot problems found and fixed
| Symptom | Cause (from ramoops/logcat) | Fix |
|---|---|---|
| back to lk2nd at 3 s: `Unable to move mount at '/dev' to '/system/dev'` | p18 held an image that was not an Android system image (UUID matched none of our images) | flashed the Lineage GSI to p18 |
| back to lk2nd: `Failed to read /vendor/etc/selinux/plat_sepolicy_vers.txt` | p21 held a vendor image without sepolicy files | flashed `build/vendor_shamrock.img` |
| back to lk2nd at 28 s: `bpfloader ... reboot,netbpfload-missing` | userdata had an invalid ext4 superblock, `/data` stayed read-only, so the tethering `.capex` could not be activated and `bpfloader` fell back to `/system/bin/false` | `fastboot format:ext4 userdata` (erased p48, owner agreed) |

## First boot takes about 5 minutes (measured, `ro.boottime.*`)
- 23 to ~113 s: apexd decompresses 28 `.capex` files into /data/apex/decompressed.
- 115 to 204 s: ART first compile (`dex2oat64`, about 21 s per run).
- zygote at 205 s, `boot_completed` at ~310 s. Second boot not measured yet.

## Scroll smoothness (Settings list, framestats)
Result: about 27 fps (median frame interval 36-38 ms). 60 fps is not reached. Runs repeat within 1 fps.

Tried, no effect (each A/B measured):
| Change | Median interval |
|---|---|
| baseline | 36.7-37.1 ms (27.0-27.2 fps) |
| CPU min freq 499/403 MHz to ~1094/806 MHz | 37.1 ms (27.0 fps) |
| GPU pinned at 550 MHz (default already sits at 549 MHz during scroll, 19 of 24 samples) | 37.8-38.1 ms (26.2-26.5 fps) |
| CPU passive trip 75 C to 85 C (temps were 63-72 C, no throttling in either run) | p50 40 ms both, unchanged |

So CPU clock floor, GPU clock and thermal trips are not what limits this test. (Right after boot the CPU was
throttled, 81-89 C, caps 1094/806 MHz, but that did not decide the steady-state result.)

Frame time per phase (mean of 120 frames, latency not throughput): input+anim 20, draw to sync 30,
issue GL commands (CPU) 33, swap to done 37 ms. No single dominant phase.

## Composition: the MDP is only used for scanout (measured)
- `dumpsys SurfaceFlinger`: every layer is `composition=CLIENT`, `usesClientComposition=true`,
  `usesDeviceComposition=false`.
- DRM has 5 planes. During scroll only `plane-0` (full screen 1080x1920, AB24, hwpipe DMA0) has a framebuffer;
  planes 1-4 have `fb=0`.
- drm_hwcomposer counters: `OverlayProperties{combinations: []}`, 948 failed test commits of 17950 frames,
  "Composition efficiency 0.20", pixel operations 31.6G of 39.5G done by the GPU, `HWC missed frame count: 538`.
- Not yet known: why drm_hwcomposer puts every layer on the client. The HWC is a prebuilt (db845c vendor base,
  `android.hardware.graphics.composer@2.3-service`), no source in this tree.

## Other measured facts
- RAM: 2838 MB total, about 76-94 MB free right after boot (1.6 GB cached), swap 142 MB used.
- Little cluster hardware max 1209 MHz, big 1651 MHz; passive trips at 75 C, hot 85 C, critical 110 C.
- adb root needs "Rooted debugging" enabled in Developer options (the owner enabled it).

## Next (ordered by evidence, one change at a time)
1. Find out why drm_hwcomposer rejects overlays (test-commit failures, plane/format constraints on MDP5), since
   all composition currently goes through the GPU.
2. `FD_MESA_DEBUG=inorder`, then `sysmem`/`nobin` for SurfaceFlinger and apps (needs `setenv` in the vendor rc).
3. Count GMEM tile passes per frame; check the GMEM power sequence (not checked yet).
4. Second-boot time, then Lineage vs. TrebleDroid GSI comparison on the same test.
5. Kernel items from kernel-port MEMORY section 17 (GPLL3 fix, ICC sync_state, Venus): not verified in this kernel build.

Never lower the render resolution to gain speed (owner rule).

## Update 2026-11-12 (aa8fc832): why HWC fell back to GPU composition, and the fix

Corrections to earlier sections: with an app in front (3 layers) all layers are DEVICE (MDP overlays work). The
"all CLIENT" dumps were on the home screen (4 layers).

### Root cause (kernel log with `drm.debug=0x16`, strace of the HWC, SurfaceFlinger layer table)
- MDP5 of msm8952 (`msm8x52_config`, same numbers as stock `qcom,mdss-smp-data = <8 8192>`): 4 hw pipes
  (VIG0, RGB0, RGB1, DMA0), 8 SMP blocks, only VIG0 can scale.
- Home screen = 4 layers: wallpaper (source crop 982x1746 or 1006x1788 shown at 1080x1920, so ~1.07-1.10x upscale),
  launcher, status bar, nav bar.
- The scaled layer lands on plane-0, which needs `caps 4` (SCALE) so it moves from DMA0 to VIG0. The old pipe (DMA0)
  cannot be reused in the same atomic commit (`mdp5_pipe_assign`: SMP is not double buffered), so plane-3 gets
  `failed to assign hwpipe(s)!` -> `-ENOMEM`. No SMP error was logged, it is "no free pipe".
- The HWC then puts every layer on the client (GPU). Counters before: 4411 / 19196 failed test commits (23%),
  composition efficiency 0.30, GPU pixel share 70%.
- In a 24 s trace: 16 commits with 1 plane OK, 12 with 3 planes OK, 15 with 4 planes failed (all at plane-3).

### Fix
`vendor.hwc.drm.scale_with_gpu=1` (property read by the HWC binary): only layers that need scaling go to the GPU,
the rest use MDP planes. Image unchanged visually.
- Home screen after: Taskbar, StatusBar, Launcher = DEVICE, wallpaper = CLIENT (`reusedClientComposition=true`).
- Counters after: 1 / 1757 failed test commits, efficiency 0.83, GPU pixel share 17%.
- Added to `device/shamrock_vendor/vendor.prop`; `build/vendor_shamrock.img` rebuilt 06:42 with it (verified in the
  image's /build.prop). Tested live with `setprop` + `ctl.restart vendor.hwcomposer-2-3` (restarts SurfaceFlinger too).

### What it did NOT change (measured, app drawer scroll, gfxinfo framestats)
| scale_with_gpu | median frame interval | fps |
|---|---|---|
| 1 (two runs) | 33.1 / 33.5 ms | 30.2 / 29.8 |
| 0 (one valid run) | 33.2 ms | 30.1 |
The interval sits at exactly 2 vsyncs (60 Hz), with or without the fix. So composition on the GPU was not what
limits fps; the limit is on the app side (earlier phase breakdown: draw/issue GL commands ~30 ms CPU, GPU time per
frame 8-14 ms). Next candidates: Mesa freedreno CPU cost per frame (`FD_MESA_DEBUG=sysmem/nobin/inorder`), render
thread priority, GMEM tile passes.

### 24-bit vs 32-bit vs 16-bit
Buffers are already 32 bpp (`AB24` = ABGR8888, stride 4352 B = 1088 px x 4). Packed 24-bit is not used.
RGB565 would halve bandwidth but lose color depth (visual cut); bandwidth is not shown to be the limit (GPU time
per frame is below 16.7 ms). Not recommended.

## Update 2 2026-11-12 (7bedada, aa8fc832): color matrix, boot-time prop, GEM leak, FG

### Color matrix forces client composition (proven, corrects the earlier "refuted")
- Boosted color mode (Settings > Display > Colors, `Color mode: 1`) installs a saturation matrix in SurfaceFlinger
  (`[[1.079,-0.072,-0.007],[-0.021,1.028,-0.007],[-0.021,-0.072,1.093]]`, rows sum to 1). With it every layer is CLIENT.
- Natural (`Color mode: 0`, identity matrix): Settings (3 layers) = all DEVICE on 7bedada and aa8fc832.
  The earlier test on aa8fc832 only looked at the home screen, where the 4-layer ENOMEM failure hid the effect.
- The Developer options toggle "Picture color mode / sRGB" does NOT change the Colors mode (stays 1).
- Open: keep the Boosted saturation without the GPU, e.g. apply it in the MDP (CTM/PCC) instead of SurfaceFlinger.

### scale_with_gpu is only picked up after an HWC restart
- `vendor.hwc.drm.scale_with_gpu=1` is present at boot (`getprop` = 1, from vendor build.prop) but the home screen stayed
  all CLIENT until `setprop ctl.restart vendor.hwcomposer-2-3` (7bedada and aa8fc832 both). After the restart:
  Launcher/StatusBar/Taskbar DEVICE, wallpaper CLIENT, efficiency 0.82-1.0, failed test commits 0-1.
- Not yet known why the boot-time start does not honor it (property read order or the HWC not re-validating after the
  first frames). Workaround to try: restart the HWC from an init trigger after boot_completed.

### GEM leak fix verified (patched msm.ko, srcversion 720725812F88CC6181F7C7B, 7bedada)
| step | GEM total | 8 MB buffers | Shmem |
|---|---|---|---|
| clean boot | 159 MB | 8 | 143 MB |
| after 10 Settings launches | 212 MB | 11 | 183 MB |
| after 5 force-stop+launch | 224 MB | 14 | 195 MB |
| 4 s after force-stop | 167 MB | 9 | 139 MB |
Before the fix the same test went 15 -> 67 -> 105 buffers and force-stop freed 1.

### Other
- CPU numbering: big = cpu0,5,6,7 (cap 1024), little = cpu1-4 (cap 750). AOSP cpusets assumed the opposite; SurfaceFlinger
  and the HWC sat in `/system-background` = 0-3. Fixed in `init.shamrock.rc` (background 1-4, system-background 0-7).
  Measured effect on scroll fps: none (33.2 -> 33.2 fps).
- Scroll fps on aa8fc832 (Settings list, overlays + scale_with_gpu): 30.1 ms median interval (33.2 fps); 7bedada earlier
  without the fix: 37 ms (27 fps). Different devices, not a clean A/B.
- Mesa experiment switch (needs the new vendor image): `setprop vendor.fd.debug sysmem; setprop vendor.fd.apply 1`
  (re-exports FD_MESA_DEBUG, restarts SurfaceFlinger and zygote). Not run yet.
- Boot into Android "charger mode" happens when lk2nd's reset reason is PON1 (device powered on by plugging the cable):
  lk passes charger mode to `fastboot boot` kernels. To force a normal boot instead, `fastboot reboot-bootloader` first
  (reason becomes Hard Reset), then `fastboot boot`. A `fastboot boot` image whose first cmdline field has
  `androidboot.mode=charger` (the extra cmdline field is ignored by lk2nd) is a convenient way to test charger mode.
- Brightness: no lights HAL in the vendor (`dumpsys lights` NPE, nothing under /vendor/bin/hw). Panel `1a98000.dsi.0`
  stays at 225/225 while Android's setting is 59/255. Needs a light HAL or a sysfs bridge. Not done.

## Brightness fixed 2026-12-16 (7bedada): lights HAL
- Physical backlight = `/sys/class/backlight/1a98000.dsi.0` (0..225). Measured with the screen on: 225 -> 40 cut battery
  drain from ~445 mA to ~123 mA. `/sys/class/backlight/backlight` (2048/4095) is not the one that changes the current.
- New AIDL lights HAL (`device/shamrock_vendor/lights/`, V2 NDK sources from vndk-v33-headers, built with NDK r27c by
  `build.sh`, linked against the phone's libbinder_ndk). Installed as `android.hardware.lights-service.example` so the
  existing `hal_light_default_exec` context applies; VINTF fragment declares ILights/default v2.
- Result: `dumpsys lights` works (`Light id=0 ... color=ff3c3c3c`); setting 255/128/10 -> panel 225/113/9;
  battery current at the same moments -43 / +449 / +807 mA (USB 1.5 A input).
- Fixed the stale `dsi0` path in `init.shamrock.rc`.

## 2026-12-19 (7bedada, 1080p, LineageOS 24.0 GSI 20261210, HWC3): where a drawer frame goes

Raw ftrace (msm_gpu_submit / msm_gpu_submit_retired, sched_switch of RenderThread and surfaceflinger,
dma_fence waits, msm_atomic_flush_commit), drawer open + two flings, `tools/perf`.

### Boosted color mode puts every frame on the GPU (again)
- A fresh install defaults to Settings > Display > Colors = Boosted (`dumpsys color_display`: `Color mode: 1`,
  `display_color_mode` unset). SurfaceFlinger then has a saturation `colorTransformMatrix`
  (`[[1.079,-0.072,-0.007],...]`).
- drm_hwcomposer HWC3 cannot apply a CTM on MDP5 (mainline mdp5 has no CTM property), so every frame is
  flattened (`CtmByGpu` → all layers CLIENT): HWC3 stats showed 61/61 frames flattened while scrolling.
- Cost: SurfaceFlinger RenderEngine submits a GPU job every frame, ~10.5-10.8 ms each, on top of the app.
- Measured, same gesture, two runs each:

| Color mode | drawer fps | SF GPU jobs in the trace |
|---|---|---|
| Boosted (1) | 32-34 | 81-87 |
| Natural (0) | 39-41 | 20-23 |

- Workaround: Natural. Real fix (kernel): expose MDP5 color correction (PCC) as the DRM CTM property so the
  HWC can apply the matrix in hardware. Alternative (vendor): make Natural the default.

### What is left in Natural: GPU bound in the app
- GPU is busy back to back while scrolling. Per drawer frame (in-order ring, start = max(submit, previous retire)):
  main pass (97 BOs) ~18 ms + offscreen layer pass (68 BOs) ~7 ms ≈ 25 ms → ~40 fps ceiling.
- RenderThread CPU per frame is ~15-17 ms, mostly overlapping the previous frame's GPU work, so CPU/GPU
  serialization is NOT the limit; the GPU time is.
- devfreq reads 550 MHz while scrolling. Earlier tests: locking 550 MHz gave no gain, so the GPU time is
  probably not core-clock bound (memory/bus or per-bin overhead) — next thing to measure.

## 2026-12-19 (later): blue flashes = MDP underruns, and a per-frame GMEM restore

- Blue flash on lock/unlock and app switches = INTF1 underrun (mdp5 paints underflow frames 0xff = blue).
  `echo Y > /sys/module/msm/parameters/dumpstate` dumps the KMS state at the underrun: always a single
  1080x1920 plane that had just moved to another hwpipe (DMA0). Cause: mdp5_plane re-picks a hwpipe when
  the SMP block count changes with src width. Fixed in the kernel (`drm/msm/mdp5: msm8952: fix blue-frame
  underruns ...`): SMP sized for 2048px on rev 12 (2 MMBs x 4 pipes = all 8), plus the downstream QoS/panic/
  VBIF settings. App switches: 7 underruns + 6 -ENOMEM HWC commits -> 0.
- Mesa: HWUI clears offscreen layers with a scissor; without clear_scissored that became a quad draw and every
  tile of the layer was restored (mem2gmem) every frame. `patches/mesa/0002-...` handles scissored clears on
  a4xx and skips/limits the restore to the uncovered strip (drawer: 30/30 -> ~0 tiles restored).
- Checked and ruled out: hw binning (`nobin`) and `sysmem` do not change drawer fps; fps right after a
  framework restart is 10-15 fps lower (background work), wait ~1 min before measuring.
- drm_hwcomposer (`patches/drm_hwcomposer/0001-...`): with 5 layers and 4 MDP pipes during the shade pull-down,
  the client range was chosen by pixel count only and took the animating shade, so SurfaceFlinger did a ~7 ms
  GPU composition every frame. Static layers (no buffer/geometry change for 250 ms) now count 1/64, the client
  range moves to static layers and SurfaceFlinger reuses its client target. Shade open 40-42 -> 52 fps.
  `vendor.hwc.drm.activity_aware_client=0` turns it off. `prebuilt-vendor/hwc3` (release asset) still has the
  old binary until the asset is updated.

## 2026-12-20: measuring GPU time correctly, and the shade-open stall (THP for GEM)

- Measurement fix: `msm_gpu_submit` is traced at the start of the submit ioctl, not when the job reaches the
  GPU, and a4xx writes no GPU timestamps (`elapsed=0`). "retire - max(submit, prev retire)" therefore counted
  ioctl CPU time and scheduler waits as GPU time. Use `gpu_scheduler/drm_sched_job_run` as the start
  (k-th run pairs with the k-th `msm_gpu_submit_retired`, single ring). With that, the shade frame is
  15.4-15.8 ms median / ~17 ms p90 on the GPU (the older "p90 21-25 ms" included waits).
- `IR3_SHADER_DEBUG=fullnop` (a nop before every instruction) does not change shade GPU time, so it is not
  shader ALU bound. A GL microbenchmark: a 1080x1920 GMEM pass with a clear and one small draw is ~4.4 ms,
  and each full-screen blended layer adds ~1.2 ms. sysmem is slower (21-22 ms vs 17 ms).
- The stall: the first 3 SystemUI frames after the shade opens spent 17-20 ms inside `msm_ioctl_gem_submit`
  (and SurfaceFlinger once 17.7 ms, waiting on the same buffer's reservation lock). function_graph: pinning a
  new 8 MB window buffer = `drm_gem_get_pages` (~2000 shmem 4K allocations) + `dma_map_sgtable` + 4K IOMMU
  map. Android frees the shade's buffers when it is hidden, so it happens on every open.
  Kernel `drm/msm: back GEM shmem objects with transparent hugepages`: worst submit 17-20 -> 5-9 ms,
  SurfaceFlinger 17.7 -> <0.6 ms. The rest is zeroing + cache clean of 8 MB. `msm.transparent_hugepage=0` turns
  it off. qcom_iommu only advertises SZ_4K, so the IOMMU still maps 4K pages.
- SystemUI framestats during the shade: UI thread 10-16 ms per frame (20-63 ms in the first frames), on the
  1651 MHz cluster, SystemUI is `speed` compiled. RenderThread waits 5-11 ms in dequeueBuffer. GPU busy
  69-78% over the gesture (SurfaceFlinger 6-7%). Shade 44-51 fps, drawer 54-56 fps.
- Not checked yet: the CPU CCI mux (a53mux@b1d1000) stays at 400 MHz, nothing scales it.
- CCI: kernel `arm64: dts: msm8952: run the CPU CCI at its top level` (400 -> 595.2 MHz, the APC rail is fixed at
  1.225 V). A/B at 1080p: no measurable fps/jank change (shade 40-49 vs 42-48, drawer 44-57 vs 53-59).
- 720p (wm size 720x1280) gives the same fps as 1080p (shade 44-53, drawer 45-54): pixels are not the limit.
  simpleperf on the SystemUI main thread: 46% SystemUI code, 20% boot.oat, 15% libart, 6% kernel; no hotspot.
- 2M IOMMU blocks: the first GPU-only try hard-locked the SoC ~73 s after boot (nothing in ramoops). Not the
  hardware: `qcom_iommu_map()` took no runtime PM reference. Mapping a 2M block over an old empty 4K table makes
  io-pgtable free the table and invalidate the walk cache from inside map, so with the GPU idle it wrote TLB
  registers of an unclocked IOMMU and hung the bus. With 4K only, map never touches the TLB, so it stayed hidden.
  Fixed in `iommu/qcom: keep the IOMMU powered while mapping`; 2M is a DT opt-in (`qcom,large-pages`), enabled
  on gpu_iommu only, and msm aligns objects >= 2M to 2M IOVA. Verified: big buffers map as single 2M blocks,
  7 min of app launches and 6 screen-off/on cycles (GPU runtime suspend) with no fault or warning.
  Effect: raw GPU frame cost unchanged (glbench within noise); fewer PTEs and cheaper maps. apps_iommu stays 4K
  (the old IPA breakage was likely this same bug; retest with the modem work).

### 2026-12-20 (later): where the shade frame time goes

- Chain: SystemUI UI thread sleeps 46% of doFrame in `postAndWait` (waiting for RenderThread), RenderThread
  sleeps in `dequeueBuffer`/`waitForBufferRelease`, buffers come back only when the GPU finishes. "Slow UI thread"
  jank is really GPU back-pressure. CPU frequency, uclamp/placement on the fast cluster (99%) and GPU pinned at
  550 MHz all leave fps unchanged.
- GPU per shade frame (scheduler run->retire): SystemUI median 15.3 ms, p90 16.8; SurfaceFlinger RenderEngine
  (client composition of launcher+status bar, region sampling for the nav handle) adds ~1.1 ms/frame on average,
  up to 11 ms spikes. Total ~16.4 ms of a 16.7 ms budget.
- Mesa per pass (trace_marker instrumentation): one 1080x1920 pass per frame, ~23 draws, 35 bins of 224x288
  (colour + Z/S), no mem2gmem restore, colour-only resolve. Nothing wasted.
- glbench true GPU time at 550 MHz: empty 1080x1920 clear+resolve 3.4 ms (~2 ms clock-independent memory, the
  rest scales with clock); each full-screen blended layer ~1.0 ms and scales exactly with clock (~4 px/clk,
  the A405 fill rate). The shade is ~10 full-screen layers of blending: fill-rate bound.
- KMS: 95% of commits land on the next vblank. MDP5 has 4 usable pipes (VIG0, RGB0, RGB1, DMA0); the 5th is the
  cursor pipe (max 128 px downstream), so one client-composition target is unavoidable with 5 layers.
- The GPU TBU clock was never enabled (downstream enables it); now on gpu_iommu ("tbu"). Best-case empty frame
  3.72 -> 3.36 ms, no measurable fps change.
- The stock (downstream) kernel also stutters on this shade.

## 2026-12-20 (night): shader compiler wins, HWC hysteresis, what did not help

GPU kept at stock 550 MHz (GPLL3 1100 MHz). Metric: shade cadence = % of vsyncs with a new frame, from
gfxinfo framestats IntendedVsync gaps. gfxinfo "janky %" misses most of it.

- a405 costs measured with small GLES benches (1080x1920, 550 MHz): each dsx/dsy ~1 ms per screen, the same
  for 1 or 4 components (texture unit); each full-screen layer ~0.96 ms, opaque or blended; a cat3 with two
  consts runs at half rate.
- Mesa `patches/mesa/0006`: vector dsx/dsy on a4xx (NIR scalarized them). The Skia rounded-rect AA shader
  got 2x faster (derivative test 7.19 -> 3.76 ms). SystemUI GPU per frame median 16.3 -> ~15 ms, p90 23.3 ->
  ~19.7 ms. Shade cadence 86-88 % -> 92-93 %, better than a 700 MHz overclock gave (91 %).
- Mesa `0005`: uniform lerp rewrite (Skia gradients) -11 %. `0004`: no double-const cat3 on a4xx.
  `0003`: review fixes for the scissored clear (a real depth restore bug) and FD_TC.
- drm_hwcomposer `patches/drm_hwcomposer/0002`: hysteresis for the client range. The cheapest range flipped
  during the shade animation, and every flip made SF re-render the client target 3x (~8 ms each).
- What is left: at shade start the layers go from 4 (all DEVICE) to 5. SF then starts client composition and
  renders launcher+status bar into each of its 3 client-target buffers, and the status bar redraws too. The late
  fences then make HWC wait ~11 ms for the previous present, so a frame is missed. This is the hitch felt at
  "full cover" on fast flings.
- No gain (measured, reverted): GMEM fast clear, fp16, GPU devfreq pinned at 550, CPU min=max / uclamp 100,
  max_frame_buffer_acquired_buffers 2 or 4 (kept 3), region sampling period 300 ms, debug.sf.latch_unsignaled,
  longer app vsync duration (27 ms). The shader dumps leave little: `bary` is needed (Skia does not mark flat
  inputs), and the remaining const movs cost the same as the half-rate alternative.
