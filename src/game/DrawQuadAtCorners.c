#include <dolphin/types.h>
#include <dolphin/gx/GXVert.h>
#include <dolphin/gx/GXGeometry.h>
#include "game/DrawQuadAtCorners.h"

/**
 * @note Address: 0x800A4FA8
 * @note Size: 0xDC
 * @note Match: 96.45% (fuzzy)
 *
 * Sibling of game/DrawOffsetQuad.c's own DrawQuadOffsetXY family (same
 * TexturedRect vertex shape) but REPLACES the rect's x0/y0/x1/y1
 * outright with the 4 explicit corner arguments instead of shifting
 * them, while still drawing with `uvRect`'s own u0/v0/u1/v1 - i.e.
 * "draw an explicit screen-space box using an atlas entry's texture
 * coordinates only". Its one class of real callers (game/fn_80065680.c)
 * always passes 4 literal corner constants forming a rectangle plus a
 * fixed `depth`=1. Same stack-copy-then-mutate idiom as its
 * DrawOffsetQuad.c siblings.
 *
 * NonMatching. Remaining gap is the GXBegin vertex-write block's
 * whole-scale register rotation (retail's r10/r9/r8/r7/r6/r5/r3/r0
 * FIFO-address/value roles vs ours) - same class of residual as
 * game/DrawGradientQuad.c.
 */
void DrawQuadAtCorners(TexturedRect *uvRect, s16 depth, s32 x0, s32 y0, s32 x1, s32 y1) {
    TexturedRect r = *uvRect;

    r.x0 = (s16) x0;
    r.x1 = (s16) x1;
    r.y0 = (s16) y0;
    r.y1 = (s16) y1;

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(r.x0, r.y0, depth);
    GXTexCoord2s16(r.u0, r.v0);

    GXPosition3s16(r.x1, r.y0, depth);
    GXTexCoord2s16(r.u1, r.v0);

    GXPosition3s16(r.x1, r.y1, depth);
    GXTexCoord2s16(r.u1, r.v1);

    GXPosition3s16(r.x0, r.y1, depth);
    GXTexCoord2s16(r.u0, r.v1);
    GXEnd();
}
