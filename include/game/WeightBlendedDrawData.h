#ifndef _GAME_WEIGHTBLENDEDDRAWDATA
#define _GAME_WEIGHTBLENDEDDRAWDATA

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* The extra data DrawWeightBlendedActor reads from its node. Only the
 * fields that function reads are known; the owning actor type is not. */
typedef struct WeightBlendedDrawData {
    u8 pad00[4];
    u8 texMode;           /* 0x04: 1 = scrolling texture (texMtx on channel 6, textureOverride if not -1) */
    u8 pad05[3];
    s16 textureOverride;  /* 0x08: texture to bind instead of the item's, -1 for none */
    u8 pad0A[0x50 - 0xA];
    Mtx44 texMtx;         /* 0x50: channel 6 texture matrix when texMode == 1 */
} WeightBlendedDrawData;

#endif
