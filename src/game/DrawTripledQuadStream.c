#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/DrawAlternatingQuadStream.h"
#include "game/DrawSparseQuadStream.h"
#include "game/DrawTripledQuadStream.h"

/**
 * @note Address: 0x800B7CB8
 * @note Size: 0x124
 * @note Match: 100% (fuzzy)
 *
 * Begins a GX_QUADS draw of `count * 4` vertices in `vtxfmt`, then for
 * each of `count` 0x10-byte source records writes 8 indexed vertex
 * attributes (POS, NRM, CLR0, TEX0-TEX4, all GX_INDEX16) to the GX
 * FIFO 3 times in a row each before advancing to the next record.
 * Returns the advanced source pointer. Only reachable via the shared
 * per-type callback table at g_shapeQuadStreamFns (36 function-pointer slots).
 */
void *DrawTripledQuadStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    s32 i;

    GXBegin(GX_QUADS, vtxfmt, count * 4);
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
        GXTexCoord1x16(*(u16 *) (data + 0xC));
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
 * @note Address: 0x800B7DDC
 * @note Size: 0x104
 * @note Match: 100% (fuzzy)
 *
 * Draws a GX_QUADS stream from packed 0x10-byte records (POS/NRM/
 * CLR0/TEX0-TEX4, all GX_INDEX16): each record's 8 u16 fields are
 * emitted an alternating 3/2/3/2/3/2/3/2 number of times.
 */
void *DrawAlternatingQuadStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    s32 i;

    GXBegin(GX_QUADS, vtxfmt, count * 4);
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
        GXTexCoord1x16(*(u16 *) (data + 0xC));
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
 * @note Address: 0x800B7EE0
 * @note Size: 0xE4
 * @note Match: 100% (fuzzy)
 *
 * Draws a GX_QUADS stream from packed 0x10-byte records (POS/NRM/
 * CLR0/TEX0-TEX4, all GX_INDEX16): each record's 8 u16 fields are
 * emitted an alternating 3/1/3/1/3/1/3/1 number of times.
 */
void *DrawSparseQuadStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    s32 i;

    GXBegin(GX_QUADS, vtxfmt, count * 4);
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
        GXTexCoord1x16(*(u16 *) (data + 0xC));
        GXTexCoord1x16(*(u16 *) (data + 0xC));
        GXTexCoord1x16(*(u16 *) (data + 0xC));
        GXTexCoord1x16(*(u16 *) (data + 0xE));
        data += 0x10;
    }
    GXEnd();
    return data;
}
