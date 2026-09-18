#include <dolphin/types.h>
#include <dolphin/gx/GXVert.h>
#include <dolphin/gx/GXGeometry.h>
#include "game/DrawColoredQuadAtCorners.h"

/**
 * @note Address: 0x800A4CAC
 * @note Size: 0x130
 * @note Match: 95.07% (fuzzy)
 *
 * The colored counterpart of game/DrawQuadAtCorners.c's own
 * `DrawQuadAtCorners` - same "explicit corner box, atlas texture coords
 * from `uvRect`" idea, plus a per-vertex packed 0xRRGGBBAA `color`. The
 * `u8 *colorBytes` pointer-cast extraction (not a shift/mask) is
 * required to reproduce retail's real stack-spill-then-lbz codegen
 * shape - same packed-color convention as game/DrawOffsetQuad.c's own
 * DrawColoredQuadOffset/game/DrawQuad.c's own DrawColoredQuad. Its one
 * class of real callers (game/fn_80065680.c) always passes a color
 * built from a per-item highlight-glow byte (see that file's own
 * `ShopHighlightGlowColor` helper) plus 4 literal corner constants and
 * a fixed `depth`=1.
 *
 * NonMatching. Remaining gap is 2 whole-block register-rotation
 * residuals (the r27-r30 color-byte assignment, and the GXBegin
 * vertex-write block), same class as game/DrawGradientQuad.c/
 * game/DrawQuadAtCorners.c - tried reversing the byte-variable
 * declaration order, no effect; not chased further.
 */
void DrawColoredQuadAtCorners(TexturedRect *uvRect, s16 depth, u32 color, s32 x0, s32 y0, s32 x1, s32 y1) {
    TexturedRect r = *uvRect;
    u8 *colorBytes = (u8 *) &color;
    u8 red = colorBytes[0];
    u8 green = colorBytes[1];
    u8 blue = colorBytes[2];
    u8 alpha = colorBytes[3];

    r.x0 = (s16) x0;
    r.x1 = (s16) x1;
    r.y0 = (s16) y0;
    r.y1 = (s16) y1;

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(r.x0, r.y0, depth);
    GXColor4u8(red, green, blue, alpha);
    GXTexCoord2s16(r.u0, r.v0);

    GXPosition3s16(r.x1, r.y0, depth);
    GXColor4u8(red, green, blue, alpha);
    GXTexCoord2s16(r.u1, r.v0);

    GXPosition3s16(r.x1, r.y1, depth);
    GXColor4u8(red, green, blue, alpha);
    GXTexCoord2s16(r.u1, r.v1);

    GXPosition3s16(r.x0, r.y1, depth);
    GXColor4u8(red, green, blue, alpha);
    GXTexCoord2s16(r.u0, r.v1);
    GXEnd();
}
