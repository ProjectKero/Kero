#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/DrawQuadrupledTriStream2.h"
#include "game/DrawQuintupledTriStream2.h"
#include "game/DrawUnrolledDoubledTriStream.h"
#include "game/DrawUnrolledTripledSmallTriStream2.h"

/**
 * @note Address: 0x800B94C8
 * @note Size: 0xDC
 * @note Match: 100% (fuzzy)
 *
 * Byte-identical shape to DrawQuintupledTriStream
 * (game/QuintupledTriStream.c) at a different address - same
 * 3-field/6-byte record, each field written 5 times. Field/attribute
 * order (POS/NRM/CLR0/TEX0-TEX4, all GX_INDEX16) confirmed via
 * game/DrawTripledQuadStream.c's vtxfmt trace.
 */
void *DrawQuintupledTriStream2(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    s32 i;

    GXBegin(GX_TRIANGLES, vtxfmt, count * 3);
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
        data += 6;
    }
    GXEnd();
    return data;
}

/**
 * @note Address: 0x800B95A4
 * @note Size: 0xC4
 * @note Match: 100% (fuzzy)
 *
 * Byte-identical shape to DrawQuadrupledTriStream
 * (game/QuadrupledTriStream.c) at a different address - same
 * 3-field/6-byte record, each field written 4 times. Field/attribute
 * order (POS/NRM/CLR0/TEX0-TEX4, all GX_INDEX16) confirmed via
 * game/DrawTripledQuadStream.c's vtxfmt trace.
 */
void *DrawQuadrupledTriStream2(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    s32 i;

    GXBegin(GX_TRIANGLES, vtxfmt, count * 3);
    for (i = 0; i < count; i++) {
        GXPosition1x16(*(u16 *) (data + 0));
        GXPosition1x16(*(u16 *) (data + 0));
        GXPosition1x16(*(u16 *) (data + 0));
        GXPosition1x16(*(u16 *) (data + 0));
        GXNormal1x16(*(u16 *) (data + 2));
        GXNormal1x16(*(u16 *) (data + 2));
        GXNormal1x16(*(u16 *) (data + 2));
        GXNormal1x16(*(u16 *) (data + 2));
        GXColor1x16(*(u16 *) (data + 4));
        GXColor1x16(*(u16 *) (data + 4));
        GXColor1x16(*(u16 *) (data + 4));
        GXColor1x16(*(u16 *) (data + 4));
        data += 6;
    }
    GXEnd();
    return data;
}

/**
 * @note Address: 0x800B9668
 * @note Size: 0x15C
 * @note Match: 100% (fuzzy)
 *
 * Draws a GX_TRIANGLES stream from packed 6-byte records (POS/NRM/
 * CLR0, all GX_INDEX16), each field written 3 times per record.
 * Despite the "Unrolled" name, this is a plain per-record `for` loop -
 * MWCC's own -O4 auto-unroller doubles the body into retail's
 * mtctr/bdnz main+remainder pair.
 */
void *DrawUnrolledTripledSmallTriStream2(GXVtxFmt vtxfmt, s32 count, u8 *data) {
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

/**
 * @note Address: 0x800B97C4
 * @note Size: 0x114
 * @note Match: 100% (fuzzy)
 *
 * Draws a GX_TRIANGLES stream from packed 6-byte records (POS/NRM/
 * CLR0, all GX_INDEX16), each field written twice per record. Despite
 * the "Unrolled" name, this is a plain per-record `for` loop - MWCC's
 * own -O4 auto-unroller doubles the body into retail's mtctr/bdnz
 * main+remainder pair.
 */
void *DrawUnrolledDoubledTriStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    s32 i;

    GXBegin(GX_TRIANGLES, vtxfmt, count * 3);
    for (i = 0; i < count; i++) {
        GXPosition1x16(*(u16 *) (data + 0));
        GXPosition1x16(*(u16 *) (data + 0));
        GXNormal1x16(*(u16 *) (data + 2));
        GXNormal1x16(*(u16 *) (data + 2));
        GXColor1x16(*(u16 *) (data + 4));
        GXColor1x16(*(u16 *) (data + 4));
        data += 6;
    }
    GXEnd();
    return data;
}
