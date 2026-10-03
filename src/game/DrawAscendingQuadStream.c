#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/DrawAscendingQuadStream.h"
#include "game/DrawDescendingQuadStream.h"
#include "game/DrawDoubledQuadStream.h"

/**
 * @note Address: 0x800B82A8
 * @note Size: 0x104
 * @note Match: 100% (fuzzy)
 *
 * Draws a GX_QUADS stream from packed 0x10-byte records (POS/NRM/
 * CLR0/TEX0-TEX4, all GX_INDEX16): each record's 8 u16 fields are
 * emitted an alternating 2/3/2/3/2/3/2/3 number of times.
 */
void *DrawAscendingQuadStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    s32 i;

    GXBegin(GX_QUADS, vtxfmt, count * 4);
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
        GXTexCoord1x16(*(u16 *) (data + 0xC));
        GXTexCoord1x16(*(u16 *) (data + 0xC));
        GXTexCoord1x16(*(u16 *) (data + 0xE));
        GXTexCoord1x16(*(u16 *) (data + 0xE));
        GXTexCoord1x16(*(u16 *) (data + 0xE));
        data += 0x10;
    }
    GXEnd();
    return data;
}

/**
 * @note Address: 0x800B83AC
 * @note Size: 0xE4
 * @note Match: 100% (fuzzy)
 *
 * Same family as game/DrawTripledQuadStream.c, but writes each of
 * the 8 u16 fields exactly 2 times. Field/attribute order
 * (POS/NRM/CLR0/TEX0-TEX4, all GX_INDEX16) confirmed via that file's
 * vtxfmt trace.
 */
void *DrawDoubledQuadStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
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
        GXTexCoord1x16(*(u16 *) (data + 8));
        GXTexCoord1x16(*(u16 *) (data + 8));
        GXTexCoord1x16(*(u16 *) (data + 0xA));
        GXTexCoord1x16(*(u16 *) (data + 0xA));
        GXTexCoord1x16(*(u16 *) (data + 0xC));
        GXTexCoord1x16(*(u16 *) (data + 0xC));
        GXTexCoord1x16(*(u16 *) (data + 0xE));
        GXTexCoord1x16(*(u16 *) (data + 0xE));
        data += 0x10;
    }
    GXEnd();
    return data;
}

/**
 * @note Address: 0x800B8490
 * @note Size: 0xC4
 * @note Match: 100% (fuzzy)
 *
 * Same family as game/DrawTripledQuadStream.c, but writes each of
 * the 8 u16 fields an alternating 2/1/2/1/2/1/2/1 number of times.
 * Field/attribute order (POS/NRM/CLR0/TEX0-TEX4, all GX_INDEX16)
 * confirmed via that file's vtxfmt trace.
 */
void *DrawDescendingQuadStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    s32 i;

    GXBegin(GX_QUADS, vtxfmt, count * 4);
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
        GXTexCoord1x16(*(u16 *) (data + 0xC));
        GXTexCoord1x16(*(u16 *) (data + 0xC));
        GXTexCoord1x16(*(u16 *) (data + 0xE));
        data += 0x10;
    }
    GXEnd();
    return data;
}
