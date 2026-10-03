#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/DrawQuintupledQuadStream.h"

/**
 * @note Address: 0x800B89C4
 * @note Size: 0x104
 * @note Match: 100% (fuzzy)
 *
 * Draws a GX_QUADS stream from packed 8-byte records: only 4 u16
 * fields per record (POS/NRM/CLR0/TEX0, all GX_INDEX16), each written
 * 5 times.
 */
void *DrawQuintupledQuadStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    s32 i;

    GXBegin(GX_QUADS, vtxfmt, count * 4);
    for (i = 0; i < count; i++) {
        GXPosition1x16(*(u16 *) (data + 0));
        GXPosition1x16(*(u16 *) (data + 0));
        GXPosition1x16(*(u16 *) (data + 0));
        GXPosition1x16(*(u16 *) (data + 0));
        GXPosition1x16(*(u16 *) (data + 0));
        GXNormal1x16(*(u16 *) (data + 2));
        GXNormal1x16(*(u16 *) (data + 2));
        GXNormal1x16(*(u16 *) (data + 2));
        GXNormal1x16(*(u16 *) (data + 2));
        GXNormal1x16(*(u16 *) (data + 2));
        GXColor1x16(*(u16 *) (data + 4));
        GXColor1x16(*(u16 *) (data + 4));
        GXColor1x16(*(u16 *) (data + 4));
        GXColor1x16(*(u16 *) (data + 4));
        GXColor1x16(*(u16 *) (data + 4));
        GXTexCoord1x16(*(u16 *) (data + 6));
        GXTexCoord1x16(*(u16 *) (data + 6));
        GXTexCoord1x16(*(u16 *) (data + 6));
        GXTexCoord1x16(*(u16 *) (data + 6));
        GXTexCoord1x16(*(u16 *) (data + 6));
        data += 8;
    }
    GXEnd();
    return data;
}
