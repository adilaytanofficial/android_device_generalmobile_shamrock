# Venus hardware video (H.264 / H.265) — status

Verified on the phone with mainline Linux 7.1.3 (`#11`) and LineageOS 24.0
Android 15 GSI, 21 December 2026.

## Kernel

- MSM8952 Venus HFI version is **1xx** (firmware `VIDEO.VE.1.10-00058`), not
  HFI 3xx. It has two vcodec cores (`vcodec0_core`, `vcodec1_core`,
  `VENUS_CORE0_GDSC`/`VENUS_CORE1_GDSC`), HFI 1xx resource layout
  (`reg_preset = 0x05555556`, CP ranges `0x5dc00000/0x1000000/0x24800000`).
- Changes:
  - `drivers/clk/qcom/gcc-msm8952.c`: Venus clocks and GDSCs
    (`HW_CTRL_TRIGGER`, `BRANCH_HALT`).
  - `arch/arm64/boot/dts/qcom/msm8952-generalmobile-shamrock.dts`: Venus node
    at `1d00000` (`qcom,msm8952-venus`), 3 clocks, power domains, IOMMU 0x16,
    `venus_mem` reserved memory `0x90000000` + `0x500000`.
  - `drivers/media/platform/qcom/venus/{core.c,core.h}`: `msm8952_res`,
    HEVC in `to_v4l2_codec_type`, codec blacklists (HEVC encode unsupported on
    this hardware/firmware).
  - `drivers/media/platform/qcom/venus/hfi_parser.c`: apply resource blacklists.
  - `drivers/media/platform/qcom/venus/venc.c`: skip
    `HFI_PROPERTY_PARAM_VENC_H264_TRANSFORM_8X8` on HFI 1xx.
- Raw V4L2 verified: `/dev/video6` H.264 encoder MMAP works; `/dev/video7`
  H.264 and HEVC decoder work.

## Android HAL

- `device/shamrock_vendor/v4l2_codec2/` ships the Android 11 `v4l2_codec2`
  HAL rebuilt with `patches/v4l2_codec2/0001-shamrock-venus-codec2-support.patch`
  and its private Android 11 libraries renamed to `c2p_*.so`.
- Venue/Venus specifics handled in the HAL:
  - Encoder input/output use kernel MMAP buffers and CPU copies; Venus NV12
    buffers need extra padding (`min_length`) and the HAL must not require Venus
    to DMA into Android gralloc buffers. Queue start order is output (raw) then
    capture (bitstream), with capture buffers queued before STREAMON.
  - Decoder input uses MMAP+copy; decoder output uses MMAP capture buffers
    copied into client `C2GraphicBlock`s from a basic GRALLOC pool.
  - Venus HFI 1xx does not progress when SPS/PPS is sent in a separate CSD-only
    input buffer; the HAL accumulates all CSD works (MediaCodec sends SPS and
    PPS as separate CSD works) and prepends them together to the first frame.
  - Decoder output blocks also request `BufferUsage::GPU_TEXTURE`; without it
    SurfaceFlinger logs `buffer is not gpu readable` and blacks out the
    SurfaceView layer when composing the YCbCr buffer.
  - Drain completion waits until all asynchronously copied MMAP outputs have
    been delivered (avoids `reportEOSWork` seeing remaining works).
  - Android 15 client compatibility: decoder exposes the extra interface
    parameters modern clients query (`component.kind/domain`, reorder/delay
    hints) and the HAL advertises standard GRALLOC output allocation.
- Android 15's Codec2 client checks `/dev/ion`: without it, it takes the
  DMA-BUF-heaps mapping path and rejects the A11 HAL's gralloc BLOB handles
  with `C2_BAD_VALUE (22)`. `init.shamrock.rc` creates
  `/dev/ion -> /dev/dma_heap/system`; `vendor.prop` sets
  `debug.stagefright.c2-poolmask=851968` so the client picks the BLOB allocator.

## Test results (MediaCodec NDK, 320x240)

- `c2.v4l2.avc.encoder` (`AMediaCodec` encode, 4 frames): CSD 33 bytes + four
  H.264 frames (9233, 754, 900, 1352 bytes), EOS, device remains alive.
- `c2.v4l2.avc.decoder`: 2 decoded frames (115200 bytes YUV420, output format
  320x240 color-format 19), EOS.
- `c2.v4l2.hevc.decoder`: 5 decoded frames (115200 bytes each), EOS.

## Gallery Surface playback (21 December 2026)

- Generated a 1920x1080, 15 s, 30 fps H.264 High profile 4.2 (~14.6 Mbit/s)
  test video (`/sdcard/Movies/venus_1080p_h264.mp4`, MediaStore id 39).
- Opened it in Lineage Gallery (`org.lineageos.glimpse/.ViewActivity`):
  `c2.v4l2.avc.decoder` allocates 10 output buffers at 1920x1088
  (stride 1920), renders visible frames through the SurfaceView layer and
  completes the full 15 s playback without HAL errors or a reboot.

`media_codecs_c2.xml` advertises only `c2.v4l2.avc.decoder`,
`c2.v4l2.hevc.decoder` and `c2.v4l2.avc.encoder`; VP8/VP9 are not advertised.

## Not done / limitations

- HEVC encode is not supported by this MSM8952 Venus firmware and is blacklisted.
- Audio + video MP4 playback fails in the Android 15 software AAC decoder
  (`c2.android.aac.decoder`) with a CSD / `Invalid rect info in C2GraphicBlock`
  error, unrelated to Venus; the verified Gallery playback file is video-only.
- Secure (DRM) decode is not configured.
