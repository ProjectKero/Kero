#ifndef _GAME_SWEEP_DATA_SWEEP_DATA_801733B0
#define _GAME_SWEEP_DATA_SWEEP_DATA_801733B0

#include <dolphin/types.h>
#include "game/CurveKey.h"

/* Real "LZ"-tagged compressed DVD-asset payload, embedded directly in
   .data rather than loaded from a separate DVD file (see
   game/LoadDvdAssetEntry.c for the confirmed real accessor format this
   struct's first 6 bytes exactly match: the same "LZ" 2-byte magic +
   little-endian(!) u32 decompressed-size header, then a raw zlib/deflate
   stream). `zlibStream`'s own first 2 bytes (0x78,0xDA) are themselves a
   valid zlib header - confirmed real zlib 1.1.3, not a bespoke codec, per
   game/InflateBuffer.c/game/zlib.h. Decompressed size per the header:
   73824 (0x12060) bytes. `zlibStream`'s CONTENTS remain genuinely opaque
   (recovering them requires an actual inflate pass - out of scope for this
   struct-typing pass, which only recovers the confirmed header shape). */
typedef struct {
    u8 magic[2];         /* "LZ" */
    u8 decompSizeLE[4];  /* little-endian(!) u32 decompressed size, unlike
                             virtually every other multi-byte field in this
                             project - see game/LoadDvdAssetEntry.c */
    u8 zlibStream[0x25BC - 6];
} LzAsset;

extern LzAsset g_textStringIndexBlob;

extern CurveKey g_textBannerCurveBase[7];
extern CurveKey g_textBannerCurves04Keys00[8];
extern CurveKey g_textBannerCurves04Keys01[5];
extern CurveKey g_textBannerCurves04Keys02[5];

#endif /* _GAME_SWEEP_DATA_SWEEP_DATA_801733B0 */
