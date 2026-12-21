# V4L2 Codec2 HAL (Venus H.264/H.265)

This directory ships the Android 11 `external/v4l2_codec2` HAL prebuilt for
the MSM8952 Venus block. `build_vendor.sh` installs `hal/` into `/vendor`.

Source changes are in `patches/v4l2_codec2/0001-shamrock-venus-codec2-support.patch`.
`build.sh` rebuilds in an Android 11 tree and refreshes `hal/bin` and
`hal/lib` with `stage_from_pixelos.py` (isolates private A11 libraries as
`c2p_*.so` and rewrites SONAMEs/NEEDED entries).

Runtime notes:
- `init.shamrock.rc` creates `/dev/ion -> /dev/dma_heap/system`; Android 15's
  Codec2 client otherwise takes its DMA-BUF-heaps path and rejects the A11
  HAL's gralloc BLOB handles with `C2_BAD_VALUE (22)`.
- `vendor.prop` sets `debug.stagefright.c2-poolmask=851968` so the A15 client
  selects the BLOB allocator for linear blocks.
- Decoder accumulates all CSD works (MediaCodec delivers SPS and PPS as
  separate CSD works) and prepends them together to the first frame; output
  blocks request `BufferUsage::GPU_TEXTURE` so SurfaceFlinger can compose them.
- `media_codecs_c2.xml` advertises only the tested Venus codecs: H.264/HEVC
  decode and H.264 encode. HEVC encode is blacklisted by the kernel Venus
  resource; H.264/H.265 decode and H.264 encode were verified via MediaCodec,
  and 1080p H.264 playback through a Surface was verified in Gallery.
