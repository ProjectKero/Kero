#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/DrawUnrolledTripledSmallTriStream.h"

/**
 * @note Address: 0x800B8F2C
 * @note Size: 0x15C
 * @note Match: 100% (fuzzy)
 *
 * Draws a GX_TRIANGLES stream from packed 6-byte records (POS/NRM/
 * CLR0, all GX_INDEX16), each field written 3 times per record.
 * Despite the "Unrolled" name, this is a plain per-record `for` loop -
 * MWCC's own -O4 auto-unroller doubles the body into retail's
 * mtctr/bdnz main+remainder pair.
 */
void *DrawUnrolledTripledSmallTriStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    s32 i;

    GXBegin(GX_TRIANGLES, vtxfmt, count * 3);
    for (i = 0; i < count; i++) {
        GXPosition1x16(*(u16 *) (data + 0));
        GXPosition1x16(*(u16 *) (data + 0));
        GXPosition1x16(*(u16 *) (data + 0));
        GXNormal1x16(*(u16 *) (data + 2));
        GXNormal1x16(*(u16 *) (data + 2));
        GXNormal1x16(*(u16 *) (data + 2));
        GXColor1x16(*(u16 *) (data + 4));
        GXColor1x16(*(u16 *) (data + 4));
        GXColor1x16(*(u16 *) (data + 4));
        data += 6;
    }
    GXEnd();
    return data;
}
