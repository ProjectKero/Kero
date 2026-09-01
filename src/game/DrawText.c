#include <dolphin/types.h>
#include <dolphin/gx/GXVert.h>
#include <dolphin/gx/GXGeometry.h>
#include "game/Message.h"

extern s32 LayoutTextLine(u8 *text, GlyphMetric *glyphs, DrawGlyphParams *params, s32 *widthOut);
extern f32 lbl_8029EAF0; /* real Z-depth constant for this quad type, per disasm */

/* Real single-line text renderer, confirmed via full disasm: measures
 * `text` via LayoutTextLine (game/LayoutTextLine.c), centers it
 * horizontally around `centerX` (matching the same round-toward-zero
 * `width/2` idiom used throughout this project for "s32 >> 31 then shift"
 * halving), then emits one GX_QUADS textured+colored quad per glyph
 * (TL/TR/BR/BL vertex order, POS3f32 + COLOR3u8 (only 3 color bytes are
 * read from `colorArg` - the low byte is dead, never read by retail) +
 * TEXCOORD2s16, matching DrawColoredQuad's own established vertex order).
 * `unused` is a real argument at the retail call site (game/
 * HubTransition.c passes `&g_languagePreviewStrings` there) but is never read anywhere
 * in this function's own body - a harmless extra argument, not a bug (the
 * dangerous direction, a callee reading MORE than the caller supplies, is
 * what's actually unsafe - see the [[kero_no_kr_functions]] standing
 * rule). `scale` widens each glyph's right-edge U texture coordinate by
 * `advance * scale` - real retail branches on `scale == lbl_8029EAF0` to
 * pick a paired-single-optimized fast path vs a general one; both are
 * mathematically the same formula, so this NonMatching port always uses
 * the general one via plain `f32` arithmetic rather than reproducing the
 * exact -O4 paired-single instruction selection (`ps_madds0`) by hand. */
s32 DrawText(u8 *text, s32 colorArg, void *unused, f32 scale, f32 centerX, f32 y) {
    GlyphMetric glyphs[256];
    DrawGlyphParams params;
    s32 count;
    s32 width;
    u8 r = (u8) (colorArg >> 24);
    u8 g = (u8) (colorArg >> 16);
    u8 b = (u8) (colorArg >> 8);
    f32 yBottom;
    s32 x;
    s32 i;

    count = LayoutTextLine(text, glyphs, &params, &width);
    if (count <= 0) {
        return count;
    }

    yBottom = y + params.unk4;
    x = (s32) (centerX - (f32) (width / 2));

    GXBegin(GX_QUADS, GX_VTXFMT0, (count * 4) & 0xFFFC);
    for (i = 0; i < count; i++) {
        s32 nextX = x + glyphs[i].advance;
        s16 uRight = (s16) (glyphs[i].unk0 + (s32) (glyphs[i].advance * scale));

        GXPosition3f32((f32) x, y, lbl_8029EAF0);
        GXColor3u8(r, g, b);
        GXTexCoord2s16(glyphs[i].unk0, glyphs[i].unk2);

        GXPosition3f32((f32) nextX, y, lbl_8029EAF0);
        GXColor3u8(r, g, b);
        GXTexCoord2s16(uRight, glyphs[i].unk2);

        GXPosition3f32((f32) nextX, yBottom, lbl_8029EAF0);
        GXColor3u8(r, g, b);
        GXTexCoord2s16(uRight, (s16) (glyphs[i].unk2 + params.unkA));

        GXPosition3f32((f32) x, yBottom, lbl_8029EAF0);
        GXColor3u8(r, g, b);
        GXTexCoord2s16(glyphs[i].unk0, (s16) (glyphs[i].unk2 + params.unkA));

        x = nextX;
    }
    return count;
}
