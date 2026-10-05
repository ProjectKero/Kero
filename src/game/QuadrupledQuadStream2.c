#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/DrawQuadrupledQuadStream2.h"

/**
 * @note Address: 0x800B91B4
 * @note Size: 0xE4
 * @note Match: 100% (fuzzy)
 *
 * Byte-identical shape to DrawQuadrupledQuadStream
 * (game/QuadrupledQuadStream.c) at a different address - same
 * 4-field/8-byte record, each field written 4 times. Field/attribute
 * order (POS/NRM/CLR0/TEX0-TEX4, all GX_INDEX16) confirmed via
 * game/DrawTripledQuadStream.c's vtxfmt trace.
 */
void *DrawQuadrupledQuadStream2(GXVtxFmt vtxfmt, s32 count, u16 *data) {
    s32 i;

    GXBegin(GX_QUADS, vtxfmt, count * 4);
    for (i = 0; i < count; i++) {
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXNormal1x16(data[1]);
        GXNormal1x16(data[1]);
        GXNormal1x16(data[1]);
        GXNormal1x16(data[1]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[3]);
        data += 4;
    }
    GXEnd();
    return data;
}
