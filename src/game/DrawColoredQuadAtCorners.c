#include <dolphin/types.h>
#include <dolphin/gx/GXVert.h>
#include <dolphin/gx/GXGeometry.h>
#include "game/DrawColoredQuadAtCorners.h"

/**
 * @note Address: 0x800A4CAC
 * @note Size: 0x130
 *
 * Found while chasing game/fn_80065680.c's own undecompiled callees (was a
 * completely unclaimed function inside the same auto blob as game/
 * DrawQuadAtCorners.c, between game/AllocScaleRecord.c and game/
 * SetTevPresetA.c). The colored counterpart of game/DrawQuadAtCorners.c's
 * own `DrawQuadAtCorners` - same "explicit corner box, atlas texture
 * coords from `uvRect`" idea, plus a per-vertex packed 0xRRGGBBAA `color`
 * (confirmed via direct disasm: stack-spilled once, then read back 4
 * plain `lbz`s in R/G/B/A order - the same packed-color convention as
 * game/DrawOffsetQuad.c's own DrawColoredQuadOffset/game/DrawQuad.c's own
 * DrawColoredQuad). Confirmed real 7-argument signature from its own
 * body; its one class of real callers (game/fn_80065680.c) always passes
 * a color built from a per-item highlight-glow byte (see that file's own
 * `ShopHighlightGlowColor` helper) plus 4 literal corner constants and a
 * fixed `depth`=1.
 *
 * NonMatching, first-cut (not yet raw_bytes_match-diffed) - real vertex
 * order/field usage confirmed via disasm.
 */
void DrawColoredQuadAtCorners(TexturedRect *uvRect, s16 depth, u32 color, s32 x0, s32 y0, s32 x1, s32 y1) {
    TexturedRect r = *uvRect;
    u8 red = (u8) (color >> 24);
    u8 green = (u8) (color >> 16);
    u8 blue = (u8) (color >> 8);
    u8 alpha = (u8) color;

    r.x0 = (s16) x0;
    r.y0 = (s16) y0;
    r.x1 = (s16) x1;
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
