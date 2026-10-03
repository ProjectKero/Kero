#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/DrawUnrolledDoubledQuadStream.h"

/**
 * @note Address: 0x800B935C
 * @note Size: 0x144
 * @note Match: 100% (fuzzy)
 *
 * Draws a GX_QUADS stream from packed 8-byte records (POS/NRM/CLR0/
 * TEX0, all GX_INDEX16), each field written twice per record. Despite
 * the "Unrolled" name, this is a plain per-record `for` loop - MWCC's
 * own -O4 auto-unroller doubles the body into retail's mtctr/bdnz
 * main+remainder pair.
 */
void *DrawUnrolledDoubledQuadStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    s32 i;

    GXBegin(GX_QUADS, vtxfmt, count * 4);
    for (i = 0; i < count; i++) {
        GXPosition1x16(*(u16 *) (data + 0));
        GXPosition1x16(*(u16 *) (data + 0));
        GXNormal1x16(*(u16 *) (data + 2));
        GXNormal1x16(*(u16 *) (data + 2));
        GXColor1x16(*(u16 *) (data + 4));
        GXColor1x16(*(u16 *) (data + 4));
        GXTexCoord1x16(*(u16 *) (data + 6));
        GXTexCoord1x16(*(u16 *) (data + 6));
        data += 8;
    }
    GXEnd();
    return data;
}
