# v4l2 Codec2 HAL for shamrock / Venus

`0001-shamrock-venus-codec2-support.patch` applies to Android 11's
`external/v4l2_codec2` (tested with PixelOS 11). It adds:

- HEVC decoder registration/interface (`c2.v4l2.hevc.decoder`).
- MSM8952 Venus compatibility for the V4L2 Codec2 components:
  - encoder input/output MMAP buffers with CPU copy (Venus requires padded NV12
    buffers and should not DMA into client gralloc buffers);
  - queue start order matching the working raw V4L2 path (output/raw queue
    before capture/bitstream queue);
  - decoder output MMAP buffers copied into client graphic blocks, with an
    Android 15-compatible basic graphic block pool;
  - CSD caching/prepending to the first frame (Venus HFI 1xx does not decode a
    CSD-only input buffer);
  - deferred drain completion until pending MMAP outputs are copied;
  - Android 15 Codec2 client interface parameters and the mainline minigbm lock
    usage fix.

Apply and build in an Android 11 tree, then stage the prebuilt HAL:

```bash
cd <android-11>/external/v4l2_codec2
patch -p1 < /path/to/0001-shamrock-venus-codec2-support.patch
cd /path/to/android_device_generalmobile_shamrock
PIXELOS=<android-11> device/shamrock_vendor/v4l2_codec2/build.sh
```

`hal/` contains the resulting 32-bit HAL binary, its `c2p_*` private
Android 11 libraries, the rc/manifest/media_codecs_c2/seccomp files. The
Android 15 client needs `/dev/ion` to exist (the vendor init rc creates the
symlink to `/dev/dma_heap/system`) and `debug.stagefright.c2-poolmask=851968`
so it uses the BLOB allocator path for the A11 HAL's gralloc BLOB handles.
