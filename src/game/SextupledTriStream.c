#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/DrawSextupledTriStream.h"

/**
 * @note Address: 0x800B8C98
 * @note Size: 0xF4
 * @note Match: 100% (fuzzy)
 *
 * GX_TRIANGLES sibling of the block E small-record family
 * (game/SextupledQuadStream.c and friends): only 3 u16 fields per 6-byte
 * record, each written 6 times. Real purpose and Field/attribute order
 * (POS/NRM/CLR0/TEX0-TEX4, all GX_INDEX16) confirmed via
 * game/DrawTripledQuadStream.c's vtxfmt trace.
 */
void *DrawSextupledTriStream(GXVtxFmt vtxfmt, s32 count, u16 *data) {
    s32 i;

    GXBegin(GX_TRIANGLES, vtxfmt, count * 3);
    for (i = 0; i < count; i++) {
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXNormal1x16(data[1]);
        GXNormal1x16(data[1]);
        GXNormal1x16(data[1]);
        GXNormal1x16(data[1]);
        GXNormal1x16(data[1]);
        GXNormal1x16(data[1]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        data += 3;
    }
    GXEnd();
    return data;
}
