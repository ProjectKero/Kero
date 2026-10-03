#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/DrawAlternatingTriStream.h"
#include "game/DrawSparseTriStream.h"
#include "game/DrawTripledTriStream.h"

/**
 * @note Address: 0x800B7FEC
 * @note Size: 0xF4
 * @note Match: 100% (fuzzy)
 *
 * Same family as DrawTripledQuadStream (game/DrawTripledQuadStream.c) but
 * draws GX_TRIANGLES over a stream of 0xC-byte records (3 u16 fields), vertex
 * count `count * 3`, writing each field 3 times. Real purpose and
 * Field/attribute order (POS/NRM/CLR0/TEX0-TEX4, all GX_INDEX16) confirmed
 * via game/DrawTripledQuadStream.c's vtxfmt trace.
 */
void *DrawTripledTriStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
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
        GXTexCoord1x16(*(u16 *) (data + 6));
        GXTexCoord1x16(*(u16 *) (data + 6));
        GXTexCoord1x16(*(u16 *) (data + 6));
        GXTexCoord1x16(*(u16 *) (data + 8));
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
 * @note Address: 0x800B80E0
 * @note Size: 0xDC
 * @note Match: 100% (fuzzy)
 *
 * Same family as DrawTripledQuadStream and siblings
 * (game/DrawTripledQuadStream.c), but draws GX_TRIANGLES over a stream of
 * 0xC-byte records (3 u16 fields), vertex count `count * 3`, writing each
 * field an alternating 3/2/3/2/3/2 number of times. Real purpose and
 * Field/attribute order (POS/NRM/CLR0/TEX0-TEX4, all GX_INDEX16) confirmed
 * via game/DrawTripledQuadStream.c's vtxfmt trace.
 */
void *DrawAlternatingTriStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    s32 i;

    GXBegin(GX_TRIANGLES, vtxfmt, count * 3);
    for (i = 0; i < count; i++) {
        GXPosition1x16(*(u16 *) (data + 0));
        GXPosition1x16(*(u16 *) (data + 0));
        GXPosition1x16(*(u16 *) (data + 0));
        GXNormal1x16(*(u16 *) (data + 2));
        GXNormal1x16(*(u16 *) (data + 2));
        GXColor1x16(*(u16 *) (data + 4));
        GXColor1x16(*(u16 *) (data + 4));
        GXColor1x16(*(u16 *) (data + 4));
        GXTexCoord1x16(*(u16 *) (data + 6));
        GXTexCoord1x16(*(u16 *) (data + 6));
        GXTexCoord1x16(*(u16 *) (data + 8));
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
 * @note Address: 0x800B81BC
 * @note Size: 0xC4
 * @note Match: 100% (fuzzy)
 *
 * Same shape as DrawTripledTriStream/DrawAlternatingTriStream
 * (game/DrawTripledTriStream.c/DrawAlternatingTriStream.c), but writes each
 * of the 6 u16 fields an alternating 3/1/3/1/3/1 number of times. Real
 * purpose and Field/attribute order (POS/NRM/CLR0/TEX0-TEX4, all GX_INDEX16)
 * confirmed via game/DrawTripledQuadStream.c's vtxfmt trace.
 */
void *DrawSparseTriStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    s32 i;

    GXBegin(GX_TRIANGLES, vtxfmt, count * 3);
    for (i = 0; i < count; i++) {
        GXPosition1x16(*(u16 *) (data + 0));
        GXPosition1x16(*(u16 *) (data + 0));
        GXPosition1x16(*(u16 *) (data + 0));
        GXNormal1x16(*(u16 *) (data + 2));
        GXColor1x16(*(u16 *) (data + 4));
        GXColor1x16(*(u16 *) (data + 4));
        GXColor1x16(*(u16 *) (data + 4));
        GXTexCoord1x16(*(u16 *) (data + 6));
        GXTexCoord1x16(*(u16 *) (data + 8));
        GXTexCoord1x16(*(u16 *) (data + 8));
        GXTexCoord1x16(*(u16 *) (data + 8));
        GXTexCoord1x16(*(u16 *) (data + 0xA));
        data += 0xC;
    }
    GXEnd();
    return data;
}
