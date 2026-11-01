#include <dolphin/types.h>

#include "game/DrawPrimitiveStreams.h"
#include "dolphin/gx/GXEnum.h"
#include "dolphin/gx/GXGeometry.h"
#include "dolphin/gx/GXVert.h"

PrimitiveDrawFn g_triangleDrawFns[36] = {
    (PrimitiveDrawFn) DrawUnrolledDoubledTriStream,
    (PrimitiveDrawFn) DrawUnrolledTripledSmallTriStream2,
    (PrimitiveDrawFn) DrawQuadrupledTriStream2,
    (PrimitiveDrawFn) DrawQuintupledTriStream2,
    (PrimitiveDrawFn) DrawNothing40,
    (PrimitiveDrawFn) DrawNothing39,
    (PrimitiveDrawFn) DrawNothing38,
    (PrimitiveDrawFn) DrawNothing37,
    (PrimitiveDrawFn) DrawNothing36,
    (PrimitiveDrawFn) DrawUnrolledTripledSmallTriStream,
    (PrimitiveDrawFn) DrawQuadrupledTriStream,
    (PrimitiveDrawFn) DrawQuintupledTriStream,
    (PrimitiveDrawFn) DrawSextupledTriStream,
    (PrimitiveDrawFn) DrawNothing30,
    (PrimitiveDrawFn) DrawNothing29,
    (PrimitiveDrawFn) DrawNothing28,
    (PrimitiveDrawFn) DrawNothing27,
    (PrimitiveDrawFn) DrawNothing26,
    (PrimitiveDrawFn) DrawUnrolledDoubledTriStream,
    (PrimitiveDrawFn) DrawUnrolledDescendingTriStream,
    (PrimitiveDrawFn) DrawDoubledTriStream,
    (PrimitiveDrawFn) DrawAscendingTriStream,
    (PrimitiveDrawFn) DrawNothing20,
    (PrimitiveDrawFn) DrawNothing19,
    (PrimitiveDrawFn) DrawNothing18,
    (PrimitiveDrawFn) DrawNothing17,
    (PrimitiveDrawFn) DrawNothing16,
    (PrimitiveDrawFn) DrawUnrolledTripledSmallTriStream,
    (PrimitiveDrawFn) DrawSparseTriStream,
    (PrimitiveDrawFn) DrawAlternatingTriStream,
    (PrimitiveDrawFn) DrawTripledTriStream,
    (PrimitiveDrawFn) DrawNothing10,
    (PrimitiveDrawFn) DrawNothing9,
    (PrimitiveDrawFn) DrawNothing8,
    (PrimitiveDrawFn) DrawNothing7,
    (PrimitiveDrawFn) DrawNothing6
};

PrimitiveDrawFn g_quadDrawFns[36] = {
    (PrimitiveDrawFn) DrawUnrolledDoubledQuadStream,
    (PrimitiveDrawFn) DrawTripledSmallQuadStream2,
    (PrimitiveDrawFn) DrawQuadrupledQuadStream2,
    (PrimitiveDrawFn) DrawQuintupledQuadStream2,
    (PrimitiveDrawFn) DrawNothing35,
    (PrimitiveDrawFn) DrawNothing34,
    (PrimitiveDrawFn) DrawNothing33,
    (PrimitiveDrawFn) DrawNothing32,
    (PrimitiveDrawFn) DrawNothing31,
    (PrimitiveDrawFn) DrawTripledSmallQuadStream,
    (PrimitiveDrawFn) DrawQuadrupledQuadStream,
    (PrimitiveDrawFn) DrawQuintupledQuadStream,
    (PrimitiveDrawFn) DrawSextupledQuadStream,
    (PrimitiveDrawFn) DrawNothing25,
    (PrimitiveDrawFn) DrawNothing24,
    (PrimitiveDrawFn) DrawNothing23,
    (PrimitiveDrawFn) DrawNothing22,
    (PrimitiveDrawFn) DrawNothing21,
    (PrimitiveDrawFn) DrawUnrolledDoubledQuadStream,
    (PrimitiveDrawFn) DrawDescendingQuadStream,
    (PrimitiveDrawFn) DrawDoubledQuadStream,
    (PrimitiveDrawFn) DrawAscendingQuadStream,
    (PrimitiveDrawFn) DrawNothing15,
    (PrimitiveDrawFn) DrawNothing14,
    (PrimitiveDrawFn) DrawNothing13,
    (PrimitiveDrawFn) DrawNothing12,
    (PrimitiveDrawFn) DrawNothing11,
    (PrimitiveDrawFn) DrawTripledSmallQuadStream,
    (PrimitiveDrawFn) DrawSparseQuadStream,
    (PrimitiveDrawFn) DrawAlternatingQuadStream,
    (PrimitiveDrawFn) DrawTripledQuadStream,
    (PrimitiveDrawFn) DrawNothing5,
    (PrimitiveDrawFn) DrawNothing4,
    (PrimitiveDrawFn) DrawNothing3,
    (PrimitiveDrawFn) DrawNothing2,
    (PrimitiveDrawFn) DrawNothing
};

/**
 * @note Address: 0x800B97C4
 * @note Size: 0x114
 * @note Match: 100%
 *
 * Draws `count` triangles from 3-index records (0x6 bytes), writing the indices 2 times each.
 */
void *DrawUnrolledDoubledTriStream(GXVtxFmt vtxfmt, s32 count, u16 *data) {
    s32 i;

    GXBegin(GX_TRIANGLES, vtxfmt, count * 3);
    for (i = 0; i < count; i++) {
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXNormal1x16(data[1]);
        GXNormal1x16(data[1]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        data += 3;
    }
    GXEnd();
    return data;
}

/**
 * @note Address: 0x800B9668
 * @note Size: 0x15C
 * @note Match: 100%
 *
 * Draws `count` triangles from 3-index records (0x6 bytes), writing the indices 3 times each.
 *
 * Identical to DrawUnrolledTripledSmallTriStream; the game keeps the copies as separate functions.
 */
void *DrawUnrolledTripledSmallTriStream2(GXVtxFmt vtxfmt, s32 count, u16 *data) {
    s32 i;

    GXBegin(GX_TRIANGLES, vtxfmt, count * 3);
    for (i = 0; i < count; i++) {
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXNormal1x16(data[1]);
        GXNormal1x16(data[1]);
        GXNormal1x16(data[1]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        data += 3;
    }
    GXEnd();
    return data;
}

/**
 * @note Address: 0x800B95A4
 * @note Size: 0xC4
 * @note Match: 100%
 *
 * Draws `count` triangles from 3-index records (0x6 bytes), writing the indices 4 times each.
 *
 * Identical to DrawQuadrupledTriStream; the game keeps the copies as separate functions.
 */
void *DrawQuadrupledTriStream2(GXVtxFmt vtxfmt, s32 count, u16 *data) {
    s32 i;

    GXBegin(GX_TRIANGLES, vtxfmt, count * 3);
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
        data += 3;
    }
    GXEnd();
    return data;
}

/**
 * @note Address: 0x800B94C8
 * @note Size: 0xDC
 * @note Match: 100%
 *
 * Draws `count` triangles from 3-index records (0x6 bytes), writing the indices 5 times each.
 *
 * Identical to DrawQuintupledTriStream; the game keeps the copies as separate functions.
 */
void *DrawQuintupledTriStream2(GXVtxFmt vtxfmt, s32 count, u16 *data) {
    s32 i;

    GXBegin(GX_TRIANGLES, vtxfmt, count * 3);
    for (i = 0; i < count; i++) {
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

/**
 * @note Address: 0x800B94C0
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing40(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B94B8
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing39(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B94B0
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing38(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B94A8
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing37(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B94A0
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing36(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B935C
 * @note Size: 0x144
 * @note Match: 100%
 *
 * Draws `count` quads from 4-index records (0x8 bytes), writing the indices 2 times each.
 */
void *DrawUnrolledDoubledQuadStream(GXVtxFmt vtxfmt, s32 count, u16 *data) {
    s32 i;

    GXBegin(GX_QUADS, vtxfmt, count * 4);
    for (i = 0; i < count; i++) {
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXNormal1x16(data[1]);
        GXNormal1x16(data[1]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[3]);
        data += 4;
    }
    GXEnd();
    return data;
}

/**
 * @note Address: 0x800B9298
 * @note Size: 0xC4
 * @note Match: 100%
 *
 * Draws `count` quads from 4-index records (0x8 bytes), writing the indices 3 times each.
 *
 * Identical to DrawTripledSmallQuadStream; the game keeps the copies as separate functions.
 */
void *DrawTripledSmallQuadStream2(GXVtxFmt vtxfmt, s32 count, u16 *data) {
    s32 i;

    GXBegin(GX_QUADS, vtxfmt, count * 4);
    for (i = 0; i < count; i++) {
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXNormal1x16(data[1]);
        GXNormal1x16(data[1]);
        GXNormal1x16(data[1]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[3]);
        data += 4;
    }
    GXEnd();
    return data;
}

/**
 * @note Address: 0x800B91B4
 * @note Size: 0xE4
 * @note Match: 100%
 *
 * Draws `count` quads from 4-index records (0x8 bytes), writing the indices 4 times each.
 *
 * Identical to DrawQuadrupledQuadStream; the game keeps the copies as separate functions.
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

/**
 * @note Address: 0x800B90B0
 * @note Size: 0x104
 * @note Match: 100%
 *
 * Draws `count` quads from 4-index records (0x8 bytes), writing the indices 5 times each.
 *
 * Identical to DrawQuintupledQuadStream; the game keeps the copies as separate functions.
 */
void *DrawQuintupledQuadStream2(GXVtxFmt vtxfmt, s32 count, u16 *data) {
    s32 i;

    GXBegin(GX_QUADS, vtxfmt, count * 4);
    for (i = 0; i < count; i++) {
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
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[3]);
        data += 4;
    }
    GXEnd();
    return data;
}

/**
 * @note Address: 0x800B90A8
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing35(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B90A0
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing34(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B9098
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing33(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B9090
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing32(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B9088
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing31(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B8F2C
 * @note Size: 0x15C
 * @note Match: 100%
 *
 * Draws `count` triangles from 3-index records (0x6 bytes), writing the indices 3 times each.
 *
 * Identical to DrawUnrolledTripledSmallTriStream2; the game keeps the copies as separate functions.
 */
void *DrawUnrolledTripledSmallTriStream(GXVtxFmt vtxfmt, s32 count, u16 *data) {
    s32 i;

    GXBegin(GX_TRIANGLES, vtxfmt, count * 3);
    for (i = 0; i < count; i++) {
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXNormal1x16(data[1]);
        GXNormal1x16(data[1]);
        GXNormal1x16(data[1]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        data += 3;
    }
    GXEnd();
    return data;
}

/**
 * @note Address: 0x800B8E68
 * @note Size: 0xC4
 * @note Match: 100%
 *
 * Draws `count` triangles from 3-index records (0x6 bytes), writing the indices 4 times each.
 *
 * Identical to DrawQuadrupledTriStream2; the game keeps the copies as separate functions.
 */
void *DrawQuadrupledTriStream(GXVtxFmt vtxfmt, s32 count, u16 *data) {
    s32 i;

    GXBegin(GX_TRIANGLES, vtxfmt, count * 3);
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
        data += 3;
    }
    GXEnd();
    return data;
}

/**
 * @note Address: 0x800B8D8C
 * @note Size: 0xDC
 * @note Match: 100%
 *
 * Draws `count` triangles from 3-index records (0x6 bytes), writing the indices 5 times each.
 *
 * Identical to DrawQuintupledTriStream2; the game keeps the copies as separate functions.
 */
void *DrawQuintupledTriStream(GXVtxFmt vtxfmt, s32 count, u16 *data) {
    s32 i;

    GXBegin(GX_TRIANGLES, vtxfmt, count * 3);
    for (i = 0; i < count; i++) {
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

/**
 * @note Address: 0x800B8C98
 * @note Size: 0xF4
 * @note Match: 100%
 *
 * Draws `count` triangles from 3-index records (0x6 bytes), writing the indices 6 times each.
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

/**
 * @note Address: 0x800B8C90
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing30(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B8C88
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing29(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B8C80
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing28(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B8C78
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing27(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B8C70
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing26(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B8BAC
 * @note Size: 0xC4
 * @note Match: 100%
 *
 * Draws `count` quads from 4-index records (0x8 bytes), writing the indices 3 times each.
 *
 * Identical to DrawTripledSmallQuadStream2; the game keeps the copies as separate functions.
 */
void *DrawTripledSmallQuadStream(GXVtxFmt vtxfmt, s32 count, u16 *data) {
    s32 i;

    GXBegin(GX_QUADS, vtxfmt, count * 4);
    for (i = 0; i < count; i++) {
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXNormal1x16(data[1]);
        GXNormal1x16(data[1]);
        GXNormal1x16(data[1]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[3]);
        data += 4;
    }
    GXEnd();
    return data;
}

/**
 * @note Address: 0x800B8AC8
 * @note Size: 0xE4
 * @note Match: 100%
 *
 * Draws `count` quads from 4-index records (0x8 bytes), writing the indices 4 times each.
 *
 * Identical to DrawQuadrupledQuadStream2; the game keeps the copies as separate functions.
 */
void *DrawQuadrupledQuadStream(GXVtxFmt vtxfmt, s32 count, u16 *data) {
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

/**
 * @note Address: 0x800B89C4
 * @note Size: 0x104
 * @note Match: 100%
 *
 * Draws `count` quads from 4-index records (0x8 bytes), writing the indices 5 times each.
 *
 * Identical to DrawQuintupledQuadStream2; the game keeps the copies as separate functions.
 */
void *DrawQuintupledQuadStream(GXVtxFmt vtxfmt, s32 count, u16 *data) {
    s32 i;

    GXBegin(GX_QUADS, vtxfmt, count * 4);
    for (i = 0; i < count; i++) {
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
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[3]);
        data += 4;
    }
    GXEnd();
    return data;
}

/**
 * @note Address: 0x800B88A0
 * @note Size: 0x124
 * @note Match: 100%
 *
 * Draws `count` quads from 4-index records (0x8 bytes), writing the indices 6 times each.
 */
void *DrawSextupledQuadStream(GXVtxFmt vtxfmt, s32 count, u16 *data) {
    s32 i;

    GXBegin(GX_QUADS, vtxfmt, count * 4);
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
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[3]);
        data += 4;
    }
    GXEnd();
    return data;
}

/**
 * @note Address: 0x800B8898
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing25(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B8890
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing24(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B8888
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing23(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B8880
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing22(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B8878
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing21(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B871C
 * @note Size: 0x15C
 * @note Match: 100%
 *
 * Draws `count` triangles from 6-index records (0xC bytes), writing the indices 2, 1, 2, 1, 2, 1 times.
 */
void *DrawUnrolledDescendingTriStream(GXVtxFmt vtxfmt, s32 count, u16 *data) {
    s32 i;

    GXBegin(GX_TRIANGLES, vtxfmt, count * 3);
    for (i = 0; i < count; i++) {
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXNormal1x16(data[1]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[4]);
        GXTexCoord1x16(data[4]);
        GXTexCoord1x16(data[5]);
        data += 6;
    }
    GXEnd();
    return data;
}

/**
 * @note Address: 0x800B8658
 * @note Size: 0xC4
 * @note Match: 100%
 *
 * Draws `count` triangles from 6-index records (0xC bytes), writing the indices 2 times each.
 */
void *DrawDoubledTriStream(GXVtxFmt vtxfmt, s32 count, u16 *data) {
    s32 i;

    GXBegin(GX_TRIANGLES, vtxfmt, count * 3);
    for (i = 0; i < count; i++) {
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXNormal1x16(data[1]);
        GXNormal1x16(data[1]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[4]);
        GXTexCoord1x16(data[4]);
        GXTexCoord1x16(data[5]);
        GXTexCoord1x16(data[5]);
        data += 6;
    }
    GXEnd();
    return data;
}

/**
 * @note Address: 0x800B857C
 * @note Size: 0xDC
 * @note Match: 100%
 *
 * Draws `count` triangles from 6-index records (0xC bytes), writing the indices 2, 3, 2, 3, 2, 3 times.
 */
void *DrawAscendingTriStream(GXVtxFmt vtxfmt, s32 count, u16 *data) {
    s32 i;

    GXBegin(GX_TRIANGLES, vtxfmt, count * 3);
    for (i = 0; i < count; i++) {
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXNormal1x16(data[1]);
        GXNormal1x16(data[1]);
        GXNormal1x16(data[1]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[4]);
        GXTexCoord1x16(data[4]);
        GXTexCoord1x16(data[5]);
        GXTexCoord1x16(data[5]);
        GXTexCoord1x16(data[5]);
        data += 6;
    }
    GXEnd();
    return data;
}

/**
 * @note Address: 0x800B8574
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing20(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B856C
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing19(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B8564
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing18(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B855C
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing17(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B8554
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing16(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B8490
 * @note Size: 0xC4
 * @note Match: 100%
 *
 * Draws `count` quads from 8-index records (0x10 bytes), writing the indices 2, 1, 2, 1, 2, 1, 2, 1 times.
 */
void *DrawDescendingQuadStream(GXVtxFmt vtxfmt, s32 count, u16 *data) {
    s32 i;

    GXBegin(GX_QUADS, vtxfmt, count * 4);
    for (i = 0; i < count; i++) {
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXNormal1x16(data[1]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[4]);
        GXTexCoord1x16(data[4]);
        GXTexCoord1x16(data[5]);
        GXTexCoord1x16(data[6]);
        GXTexCoord1x16(data[6]);
        GXTexCoord1x16(data[7]);
        data += 8;
    }
    GXEnd();
    return data;
}

/**
 * @note Address: 0x800B83AC
 * @note Size: 0xE4
 * @note Match: 100%
 *
 * Draws `count` quads from 8-index records (0x10 bytes), writing the indices 2 times each.
 */
void *DrawDoubledQuadStream(GXVtxFmt vtxfmt, s32 count, u16 *data) {
    s32 i;

    GXBegin(GX_QUADS, vtxfmt, count * 4);
    for (i = 0; i < count; i++) {
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXNormal1x16(data[1]);
        GXNormal1x16(data[1]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[4]);
        GXTexCoord1x16(data[4]);
        GXTexCoord1x16(data[5]);
        GXTexCoord1x16(data[5]);
        GXTexCoord1x16(data[6]);
        GXTexCoord1x16(data[6]);
        GXTexCoord1x16(data[7]);
        GXTexCoord1x16(data[7]);
        data += 8;
    }
    GXEnd();
    return data;
}

/**
 * @note Address: 0x800B82A8
 * @note Size: 0x104
 * @note Match: 100%
 *
 * Draws `count` quads from 8-index records (0x10 bytes), writing the indices 2, 3, 2, 3, 2, 3, 2, 3 times.
 */
void *DrawAscendingQuadStream(GXVtxFmt vtxfmt, s32 count, u16 *data) {
    s32 i;

    GXBegin(GX_QUADS, vtxfmt, count * 4);
    for (i = 0; i < count; i++) {
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXNormal1x16(data[1]);
        GXNormal1x16(data[1]);
        GXNormal1x16(data[1]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[4]);
        GXTexCoord1x16(data[4]);
        GXTexCoord1x16(data[5]);
        GXTexCoord1x16(data[5]);
        GXTexCoord1x16(data[5]);
        GXTexCoord1x16(data[6]);
        GXTexCoord1x16(data[6]);
        GXTexCoord1x16(data[7]);
        GXTexCoord1x16(data[7]);
        GXTexCoord1x16(data[7]);
        data += 8;
    }
    GXEnd();
    return data;
}

/**
 * @note Address: 0x800B82A0
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing15(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B8298
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing14(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B8290
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing13(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B8288
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing12(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B8280
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing11(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B81BC
 * @note Size: 0xC4
 * @note Match: 100%
 *
 * Draws `count` triangles from 6-index records (0xC bytes), writing the indices 3, 1, 3, 1, 3, 1 times.
 */
void *DrawSparseTriStream(GXVtxFmt vtxfmt, s32 count, u16 *data) {
    s32 i;

    GXBegin(GX_TRIANGLES, vtxfmt, count * 3);
    for (i = 0; i < count; i++) {
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXNormal1x16(data[1]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[4]);
        GXTexCoord1x16(data[4]);
        GXTexCoord1x16(data[4]);
        GXTexCoord1x16(data[5]);
        data += 6;
    }
    GXEnd();
    return data;
}

/**
 * @note Address: 0x800B80E0
 * @note Size: 0xDC
 * @note Match: 100%
 *
 * Draws `count` triangles from 6-index records (0xC bytes), writing the indices 3, 2, 3, 2, 3, 2 times.
 */
void *DrawAlternatingTriStream(GXVtxFmt vtxfmt, s32 count, u16 *data) {
    s32 i;

    GXBegin(GX_TRIANGLES, vtxfmt, count * 3);
    for (i = 0; i < count; i++) {
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXNormal1x16(data[1]);
        GXNormal1x16(data[1]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[4]);
        GXTexCoord1x16(data[4]);
        GXTexCoord1x16(data[4]);
        GXTexCoord1x16(data[5]);
        GXTexCoord1x16(data[5]);
        data += 6;
    }
    GXEnd();
    return data;
}

/**
 * @note Address: 0x800B7FEC
 * @note Size: 0xF4
 * @note Match: 100%
 *
 * Draws `count` triangles from 6-index records (0xC bytes), writing the indices 3 times each.
 */
void *DrawTripledTriStream(GXVtxFmt vtxfmt, s32 count, u16 *data) {
    s32 i;

    GXBegin(GX_TRIANGLES, vtxfmt, count * 3);
    for (i = 0; i < count; i++) {
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXNormal1x16(data[1]);
        GXNormal1x16(data[1]);
        GXNormal1x16(data[1]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[4]);
        GXTexCoord1x16(data[4]);
        GXTexCoord1x16(data[4]);
        GXTexCoord1x16(data[5]);
        GXTexCoord1x16(data[5]);
        GXTexCoord1x16(data[5]);
        data += 6;
    }
    GXEnd();
    return data;
}

/**
 * @note Address: 0x800B7FE4
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing10(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B7FDC
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing9(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B7FD4
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing8(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B7FCC
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing7(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B7FC4
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing6(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B7EE0
 * @note Size: 0xE4
 * @note Match: 100%
 *
 * Draws `count` quads from 8-index records (0x10 bytes), writing the indices 3, 1, 3, 1, 3, 1, 3, 1 times.
 */
void *DrawSparseQuadStream(GXVtxFmt vtxfmt, s32 count, u16 *data) {
    s32 i;

    GXBegin(GX_QUADS, vtxfmt, count * 4);
    for (i = 0; i < count; i++) {
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXNormal1x16(data[1]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[4]);
        GXTexCoord1x16(data[4]);
        GXTexCoord1x16(data[4]);
        GXTexCoord1x16(data[5]);
        GXTexCoord1x16(data[6]);
        GXTexCoord1x16(data[6]);
        GXTexCoord1x16(data[6]);
        GXTexCoord1x16(data[7]);
        data += 8;
    }
    GXEnd();
    return data;
}

/**
 * @note Address: 0x800B7DDC
 * @note Size: 0x104
 * @note Match: 100%
 *
 * Draws `count` quads from 8-index records (0x10 bytes), writing the indices 3, 2, 3, 2, 3, 2, 3, 2 times.
 */
void *DrawAlternatingQuadStream(GXVtxFmt vtxfmt, s32 count, u16 *data) {
    s32 i;

    GXBegin(GX_QUADS, vtxfmt, count * 4);
    for (i = 0; i < count; i++) {
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXNormal1x16(data[1]);
        GXNormal1x16(data[1]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[4]);
        GXTexCoord1x16(data[4]);
        GXTexCoord1x16(data[4]);
        GXTexCoord1x16(data[5]);
        GXTexCoord1x16(data[5]);
        GXTexCoord1x16(data[6]);
        GXTexCoord1x16(data[6]);
        GXTexCoord1x16(data[6]);
        GXTexCoord1x16(data[7]);
        GXTexCoord1x16(data[7]);
        data += 8;
    }
    GXEnd();
    return data;
}

/**
 * @note Address: 0x800B7CB8
 * @note Size: 0x124
 * @note Match: 100%
 *
 * Draws `count` quads from 8-index records (0x10 bytes), writing the indices 3 times each.
 */
void *DrawTripledQuadStream(GXVtxFmt vtxfmt, s32 count, u16 *data) {
    s32 i;

    GXBegin(GX_QUADS, vtxfmt, count * 4);
    for (i = 0; i < count; i++) {
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXPosition1x16(data[0]);
        GXNormal1x16(data[1]);
        GXNormal1x16(data[1]);
        GXNormal1x16(data[1]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXColor1x16(data[2]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[3]);
        GXTexCoord1x16(data[4]);
        GXTexCoord1x16(data[4]);
        GXTexCoord1x16(data[4]);
        GXTexCoord1x16(data[5]);
        GXTexCoord1x16(data[5]);
        GXTexCoord1x16(data[5]);
        GXTexCoord1x16(data[6]);
        GXTexCoord1x16(data[6]);
        GXTexCoord1x16(data[6]);
        GXTexCoord1x16(data[7]);
        GXTexCoord1x16(data[7]);
        GXTexCoord1x16(data[7]);
        data += 8;
    }
    GXEnd();
    return data;
}

/**
 * @note Address: 0x800B7CB0
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing5(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B7CA8
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing4(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B7CA0
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing3(s32 a, s32 b, void *c) {
    return c;
}

/**
 * @note Address: 0x800B7C98
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing2(s32 a, s32 b, void *c) {
    return c;
}

/* The routines that emit a shape primitive's triangles and quads to the GX
 * FIFO, one per vertex format, and the tables the shape drawers pick them
 * from (see DrawPrimitiveStreams.h). */

/**
 * @note Address: 0x800B7C90
 * @note Size: 0x8
 * @note Match: 100%
 *
 * The slot of a vertex format no shape uses: draws nothing.
 */
void *DrawNothing(s32 a, s32 b, void *c) {
    return c;
}
