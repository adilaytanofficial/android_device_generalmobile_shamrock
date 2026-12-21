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
  - Linear input/output allocators use `C2PlatformAllocatorStore::ION`
    (DMA-BUF heap). `0002-android11-dmabuf-heap-compat.patch` teaches the A11
    `C2AllocatorIon` to import DMA-BUF heap fds directly and to allocate from
    `/dev/dma_heap/system` via `DMA_HEAP_IOCTL_ALLOC`.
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
- `init.shamrock.rc` creates `/dev/ion -> /dev/dma_heap/system` for the A11
  `C2AllocatorIon` compatibility path. `vendor.prop` sets
  `debug.stagefright.c2-poolmask=327680` (ION+BUFFERQUEUE, no BLOB) and
  `debug.c2.use_dmabufheaps=1`, so both the A11 HAL and Android 15 software
  codecs (including `c2.android.aac.decoder` in `media.swcodec`) use DMA-BUF
  heap linear blocks. This removes the earlier BLOB-related
  `queueCSDInputBuffer` / `Invalid rect info in C2GraphicBlock` AAC failure.

## Test results (MediaCodec NDK, 320x240)

- `c2.v4l2.avc.encoder` (`AMediaCodec` encode, 4 frames): CSD 33 bytes + four
  H.264 frames (9233, 754, 900, 1352 bytes), EOS, device remains alive.
- `c2.v4l2.avc.decoder`: 2 decoded frames (115200 bytes YUV420, output format
  320x240 color-format 19), EOS.
- `c2.v4l2.hevc.decoder`: 5 decoded frames (115200 bytes each), EOS.

## Gallery Surface + audio playback (21 December 2026)

- Verified 1920x1080 H.264 playback through `c2.v4l2.avc.decoder` in Lineage
  Gallery (`org.lineageos.glimpse/.ViewActivity`): 10 output buffers at
  1920x1088 (stride 1920), visible SurfaceView frames, no HAL errors.
- Verified audio + video playback with Big Buck Bunny 1080p trailer (H.264
  Main 4.0, AAC LC stereo 48 kHz) and Sintel 1080p trailer (H.264 High 5.0,
  AAC LC stereo 48 kHz). `c2.android.aac.decoder` reconfigures to 48 kHz
  stereo and AudioFlinger shows an active 48 kHz stereo track for Gallery.
- Re-verified MediaCodec NDK tests: `c2.v4l2.avc.encoder` 4 frames + 33-byte
  CSD + EOS, `c2.v4l2.avc.decoder` 4 frames (including encoded output fed
  back), `c2.v4l2.hevc.decoder` 5 frames, all EOS, with the ION/DMA-BUF heap
  allocator path.

`media_codecs_c2.xml` advertises only `c2.v4l2.avc.decoder`,
`c2.v4l2.hevc.decoder` and `c2.v4l2.avc.encoder`; VP8/VP9 are not advertised.

## Not done / limitations

- HEVC encode is not supported by this MSM8952 Venus firmware and is blacklisted.
- Secure (DRM) decode is not configured.
