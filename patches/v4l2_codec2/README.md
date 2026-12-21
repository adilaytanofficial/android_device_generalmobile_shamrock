# v4l2 Codec2 HAL for shamrock / Venus

There are two patches for the Android 11 tree (tested with PixelOS 11):

- `0001-shamrock-venus-codec2-support.patch` applies to
  `external/v4l2_codec2`.
- `0002-android11-dmabuf-heap-compat.patch` applies from the Android 11 root
  to `frameworks/av/media/codec2/vndk/C2AllocatorIon.cpp` and adds DMA-BUF
  heap import/allocation support (Android 15 uses DMA-BUF heap fds with the
  legacy `C2HandleIon` layout).

`0001-shamrock-venus-codec2-support.patch` adds:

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
  - Android 15 Codec2 client interface parameters, ION/DMA-BUF heap linear
    allocator IDs, and the mainline minigbm lock usage fix.

Apply and build in an Android 11 tree, then stage the prebuilt HAL:

```bash
cd <android-11>
patch -p1 < /path/to/0002-android11-dmabuf-heap-compat.patch
cd external/v4l2_codec2
patch -p1 < /path/to/0001-shamrock-venus-codec2-support.patch
cd /path/to/android_device_generalmobile_shamrock
PIXELOS=<android-11> device/shamrock_vendor/v4l2_codec2/build.sh
```

`hal/` contains the resulting 32-bit HAL binary, its `c2p_*` private
Android 11 libraries, the rc/manifest/media_codecs_c2/seccomp files. The
vendor init rc keeps `/dev/ion -> /dev/dma_heap/system` so the A11
`C2AllocatorIon` compatibility path can open it, while `vendor.prop` sets
`debug.stagefright.c2-poolmask=327680` (ION+BUFFERQUEUE, no BLOB) and
`debug.c2.use_dmabufheaps=1` so both the A11 HAL and Android 15 software codecs
use DMA-BUF heap linear buffers.
