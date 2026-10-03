#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/DrawAscendingTriStream.h"
#include "game/DrawDoubledTriStream.h"
#include "game/DrawUnrolledDescendingTriStream.h"

/**
 * @note Address: 0x800B857C
 * @note Size: 0xDC
 * @note Match: 100% (fuzzy)
 *
 * GX_TRIANGLES sibling of DrawAscendingQuadStream
 * (game/DrawAscendingQuadStream.c): writes each of the 6 u16 fields of a
 * 0xC-byte record an alternating 2/3/2/3/2/3 number of times. Real purpose
 * and Field/attribute order (POS/NRM/CLR0/TEX0-TEX4, all GX_INDEX16)
 * confirmed via game/DrawTripledQuadStream.c's vtxfmt trace.
 */
void *DrawAscendingTriStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    s32 i;

    GXBegin(GX_TRIANGLES, vtxfmt, count * 3);
    for (i = 0; i < count; i++) {
        GXPosition1x16(*(u16 *) (data + 0));
        GXPosition1x16(*(u16 *) (data + 0));
        GXNormal1x16(*(u16 *) (data + 2));
        GXNormal1x16(*(u16 *) (data + 2));
        GXNormal1x16(*(u16 *) (data + 2));
        GXColor1x16(*(u16 *) (data + 4));
        GXColor1x16(*(u16 *) (data + 4));
        GXTexCoord1x16(*(u16 *) (data + 6));
        GXTexCoord1x16(*(u16 *) (data + 6));
        GXTexCoord1x16(*(u16 *) (data + 6));
        GXTexCoord1x16(*(u16 *) (data + 8));
        GXTexCoord1x16(*(u16 *) (data + 8));
        GXTexCoord1x16(*(u16 *) (data + 0xA));
        GXTexCoord1x16(*(u16 *) (data + 0xA));
        GXTexCoord1x16(*(u16 *) (data + 0xA));
        data += 0xC;
    }
    GXEnd();
    return data;
}

/**
 * @note Address: 0x800B8658
 * @note Size: 0xC4
 * @note Match: 100% (fuzzy)
 *
 * GX_TRIANGLES sibling of DrawDoubledQuadStream
 * (game/DrawDoubledQuadStream.c): writes each of the 6 u16 fields of a
 * 0xC-byte record exactly 2 times. Real purpose and Field/attribute order
 * (POS/NRM/CLR0/TEX0-TEX4, all GX_INDEX16) confirmed via
 * game/DrawTripledQuadStream.c's vtxfmt trace.
 */
void *DrawDoubledTriStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    s32 i;

    GXBegin(GX_TRIANGLES, vtxfmt, count * 3);
    for (i = 0; i < count; i++) {
        GXPosition1x16(*(u16 *) (data + 0));
        GXPosition1x16(*(u16 *) (data + 0));
        GXNormal1x16(*(u16 *) (data + 2));
        GXNormal1x16(*(u16 *) (data + 2));
        GXColor1x16(*(u16 *) (data + 4));
        GXColor1x16(*(u16 *) (data + 4));
        GXTexCoord1x16(*(u16 *) (data + 6));
        GXTexCoord1x16(*(u16 *) (data + 6));
        GXTexCoord1x16(*(u16 *) (data + 8));
        GXTexCoord1x16(*(u16 *) (data + 8));
        GXTexCoord1x16(*(u16 *) (data + 0xA));
        GXTexCoord1x16(*(u16 *) (data + 0xA));
        data += 0xC;
    }
    GXEnd();
    return data;
}

/**
 * @note Address: 0x800B871C
 * @note Size: 0x15C
 * @note Match: 100% (fuzzy)
 *
 * Draws a GX_TRIANGLES stream from packed 0xC-byte records, writing
 * each of 6 fields (POS/NRM/CLR0/TEX0/TEX1/TEX2, all GX_INDEX16)
 * either 2 or 1 times per record. Despite the "Unrolled" name, this is
 * a plain per-record `for` loop, not manually unrolled at the source
 * level - MWCC's own -O4 auto-unroller doubles the loop body into
 * retail's mtctr/bdnz main+remainder pair; hand-unrolling the C
 * defeats that auto-unroller and must not be reintroduced.
 */
void *DrawUnrolledDescendingTriStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    s32 i;

    GXBegin(GX_TRIANGLES, vtxfmt, count * 3);
    for (i = 0; i < count; i++) {
        GXPosition1x16(*(u16 *) (data + 0));
        GXPosition1x16(*(u16 *) (data + 0));
        GXNormal1x16(*(u16 *) (data + 2));
        GXColor1x16(*(u16 *) (data + 4));
        GXColor1x16(*(u16 *) (data + 4));
        GXTexCoord1x16(*(u16 *) (data + 6));
        GXTexCoord1x16(*(u16 *) (data + 8));
        GXTexCoord1x16(*(u16 *) (data + 8));
        GXTexCoord1x16(*(u16 *) (data + 0xA));
        data += 0xC;
    }
    GXEnd();
    return data;
}
