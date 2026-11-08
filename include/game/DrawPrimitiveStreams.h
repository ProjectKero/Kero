#ifndef GAME_DRAWPRIMITIVESTREAMS_H
#define GAME_DRAWPRIMITIVESTREAMS_H

#include <dolphin/types.h>
#include <dolphin/gx/GXEnum.h>

/* Emits `count` triangles or quads of a shape primitive to the GX FIFO as
 * indexed vertices and returns the stream advanced past them. The tables
 * pick the routine by vertex format: [hasColor * 9 + uvSetCount], plus 18
 * for the listed (per-face tagged) layout. */
typedef void *(*PrimitiveDrawFn)(s32 fmt, s32 count, void *data);

extern PrimitiveDrawFn g_triangleDrawFns[36];
extern PrimitiveDrawFn g_quadDrawFns[36];

void *DrawNothing(s32 a, s32 b, void *c);
void *DrawNothing2(s32 a, s32 b, void *c);
void *DrawNothing3(s32 a, s32 b, void *c);
void *DrawNothing4(s32 a, s32 b, void *c);
void *DrawNothing5(s32 a, s32 b, void *c);
void *DrawTripledQuadStream(GXVtxFmt vtxfmt, s32 count, u16 *data);
void *DrawAlternatingQuadStream(GXVtxFmt vtxfmt, s32 count, u16 *data);
void *DrawSparseQuadStream(GXVtxFmt vtxfmt, s32 count, u16 *data);
void *DrawNothing6(s32 a, s32 b, void *c);
void *DrawNothing7(s32 a, s32 b, void *c);
void *DrawNothing8(s32 a, s32 b, void *c);
void *DrawNothing9(s32 a, s32 b, void *c);
void *DrawNothing10(s32 a, s32 b, void *c);
void *DrawTripledTriStream(GXVtxFmt vtxfmt, s32 count, u16 *data);
void *DrawAlternatingTriStream(GXVtxFmt vtxfmt, s32 count, u16 *data);
void *DrawSparseTriStream(GXVtxFmt vtxfmt, s32 count, u16 *data);
void *DrawNothing11(s32 a, s32 b, void *c);
void *DrawNothing12(s32 a, s32 b, void *c);
void *DrawNothing13(s32 a, s32 b, void *c);
void *DrawNothing14(s32 a, s32 b, void *c);
void *DrawNothing15(s32 a, s32 b, void *c);
void *DrawAscendingQuadStream(GXVtxFmt vtxfmt, s32 count, u16 *data);
void *DrawDoubledQuadStream(GXVtxFmt vtxfmt, s32 count, u16 *data);
void *DrawDescendingQuadStream(GXVtxFmt vtxfmt, s32 count, u16 *data);
void *DrawNothing16(s32 a, s32 b, void *c);
void *DrawNothing17(s32 a, s32 b, void *c);
void *DrawNothing18(s32 a, s32 b, void *c);
void *DrawNothing19(s32 a, s32 b, void *c);
void *DrawNothing20(s32 a, s32 b, void *c);
void *DrawAscendingTriStream(GXVtxFmt vtxfmt, s32 count, u16 *data);
void *DrawDoubledTriStream(GXVtxFmt vtxfmt, s32 count, u16 *data);
void *DrawUnrolledDescendingTriStream(GXVtxFmt vtxfmt, s32 count, u16 *data);
void *DrawNothing21(s32 a, s32 b, void *c);
void *DrawNothing22(s32 a, s32 b, void *c);
void *DrawNothing23(s32 a, s32 b, void *c);
void *DrawNothing24(s32 a, s32 b, void *c);
void *DrawNothing25(s32 a, s32 b, void *c);
void *DrawSextupledQuadStream(GXVtxFmt vtxfmt, s32 count, u16 *data);
void *DrawQuintupledQuadStream(GXVtxFmt vtxfmt, s32 count, u16 *data);
void *DrawQuadrupledQuadStream(GXVtxFmt vtxfmt, s32 count, u16 *data);
void *DrawTripledSmallQuadStream(GXVtxFmt vtxfmt, s32 count, u16 *data);
void *DrawNothing26(s32 a, s32 b, void *c);
void *DrawNothing27(s32 a, s32 b, void *c);
void *DrawNothing28(s32 a, s32 b, void *c);
void *DrawNothing29(s32 a, s32 b, void *c);
void *DrawNothing30(s32 a, s32 b, void *c);
void *DrawSextupledTriStream(GXVtxFmt vtxfmt, s32 count, u16 *data);
void *DrawQuintupledTriStream(GXVtxFmt vtxfmt, s32 count, u16 *data);
void *DrawQuadrupledTriStream(GXVtxFmt vtxfmt, s32 count, u16 *data);
void *DrawUnrolledTripledSmallTriStream(GXVtxFmt vtxfmt, s32 count, u16 *data);
void *DrawNothing31(s32 a, s32 b, void *c);
void *DrawNothing32(s32 a, s32 b, void *c);
void *DrawNothing33(s32 a, s32 b, void *c);
void *DrawNothing34(s32 a, s32 b, void *c);
void *DrawNothing35(s32 a, s32 b, void *c);
void *DrawQuintupledQuadStream2(GXVtxFmt vtxfmt, s32 count, u16 *data);
void *DrawQuadrupledQuadStream2(GXVtxFmt vtxfmt, s32 count, u16 *data);
void *DrawTripledSmallQuadStream2(GXVtxFmt vtxfmt, s32 count, u16 *data);
void *DrawUnrolledDoubledQuadStream(GXVtxFmt vtxfmt, s32 count, u16 *data);
void *DrawNothing36(s32 a, s32 b, void *c);
void *DrawNothing37(s32 a, s32 b, void *c);
void *DrawNothing38(s32 a, s32 b, void *c);
void *DrawNothing39(s32 a, s32 b, void *c);
void *DrawNothing40(s32 a, s32 b, void *c);
void *DrawQuintupledTriStream2(GXVtxFmt vtxfmt, s32 count, u16 *data);
void *DrawQuadrupledTriStream2(GXVtxFmt vtxfmt, s32 count, u16 *data);
void *DrawUnrolledTripledSmallTriStream2(GXVtxFmt vtxfmt, s32 count, u16 *data);
void *DrawUnrolledDoubledTriStream(GXVtxFmt vtxfmt, s32 count, u16 *data);

/* Draws the triangles and then the quads of `stream` (each count first)
 * with draw function `fn` of g_triangleDrawFns/g_quadDrawFns. */
static inline void DrawPrimitiveStream(u16 *stream, s32 fn) {
    s32 triangleCount;
    s32 quadCount;

    triangleCount = stream[0];
    quadCount = stream[1];
    stream += 2;
    if (triangleCount > 0) {
        stream = g_triangleDrawFns[fn](GX_VTXFMT0, triangleCount, stream);
    }
    if (quadCount > 0) {
        g_quadDrawFns[fn](GX_VTXFMT0, quadCount, stream);
    }
}

#endif
