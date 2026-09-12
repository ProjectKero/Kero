#include <dolphin/types.h>
#include <dolphin/gx/GXVert.h>
#include <dolphin/gx/GXGeometry.h>
#include "game/Message.h"
#include "game/MessageChannelParams.h"
#include "game/DrawEngineFlush.h"
#include "game/TevStageSetters.h"
#include "game/game.h"
#include "game/MaybeSetSlotOption.h"
#include "game/LayoutText.h"

extern FontAtlasContext *g_activeFontAtlas;

/**
 * @note Address: 0x800BBF04
 * @note Size: 0x208
 *
 * A real, explicit-atlas sibling of game/Message.c's own
 * MaybeDrawGlyphQuads (not static - also called cross-TU from game/
 * MaybeInitTextRenderState.c) - same per-glyph POS3f32+COLOR4u8+TEXCOORD2s16
 * TL/TR/BR/BL vertex-emission loop (advancing `x` by each glyph's own
 * `advance` field, confirmed field-for-field identical against
 * MaybeDrawGlyphQuads's own glyphs->unk0/unk2/advance and
 * params->unk8/unk4/unkA usage), but binds its own texture via the
 * explicit `atlas` argument (BindTextTexture(atlas->textureId), matching
 * FontAtlasContext's own confirmed +0x1C field) and sets up a different,
 * simpler GX channel/slot-option state block itself (MaybeSetSlotOption/
 * SetTevOrderChannel/MaybeSetChannelParams) instead of relying on the
 * caller to have done so - unlike MaybeDrawGlyphQuads, whose caller
 * (DrawTextLine) does its own BindTextTexture+TevStageParam setup first.
 * `colorInt`'s 4 packed bytes are extracted the same way as
 * MaybeDrawGlyphQuads's own `union { s32 i; u8 b[4]; } color` idiom.
 *
 * NonMatching (121 raw word diffs, 528 vs retail's 520 bytes): retail
 * re-reads each of r/g/b/a from `color`'s own stack memory at every
 * GXColor4u8() call instead of keeping them live in 3 saved registers
 * across the whole loop (retail's real prologue: 3 individual `stw`,
 * ours: one 4-register `stmw`) - tried inlining `color.b[N]` directly
 * at each call site instead of hoisting r/g/b/a locals, which regressed
 * further (528 -> 544 bytes); not chased further.
 */
void DrawGlyphQuadsForAtlas(FontAtlasContext *atlas, DrawGlyphParams *params, s32 colorInt, GlyphMetric *glyphs, s32 count, f32 x, f32 y, f32 depth) {
    union {
        s32 i;
        u8 b[4];
    } color;
    u8 r, g, b, a;
    f32 curX;
    s32 i;

    color.i = colorInt;
    r = color.b[0];
    g = color.b[1];
    b = color.b[2];
    a = color.b[3];

    BindTextTexture((s32) atlas->textureId);
    MaybeSetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
    MaybeSetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);
    MaybeSetChannelParams(0, 8, 1);
    SetTevOrderChannel(0, 4);
    MaybeFlushChannelState();

    GXBegin(GX_QUADS, GX_VTXFMT0, (count * 4) & 0xFFFC);

    curX = x;
    for (i = 0; i < count; i++, glyphs++) {
        f32 nextX = curX + (f32) glyphs->advance;

        GXPosition3f32(curX, y, depth);
        GXColor4u8(r, g, b, a);
        GXTexCoord2s16(glyphs->unk0, glyphs->unk2);

        GXPosition3f32(nextX, y, depth);
        GXColor4u8(r, g, b, a);
        GXTexCoord2s16(glyphs->unk0 + glyphs->advance * params->unk8, glyphs->unk2);

        GXPosition3f32(nextX, y + params->unk4, depth);
        GXColor4u8(r, g, b, a);
        GXTexCoord2s16(glyphs->unk0 + glyphs->advance * params->unk8, glyphs->unk2 + params->unkA);

        GXPosition3f32(curX, y + params->unk4, depth);
        GXColor4u8(r, g, b, a);
        GXTexCoord2s16(glyphs->unk0, glyphs->unk2 + params->unkA);

        curX = nextX;
    }
    GXEnd();
}

/**
 * @note Address: 0x800BBE74
 * @note Size: 0x90
 *
 * A float-coordinate sibling of the already-landed DrawTextLine (game/
 * Message.c): same LayoutText-then-draw-glyphs shape, but skips
 * DrawTextLine's own BindTextTexture/MaybeSetChannelParams/
 * MaybeSetTevStageParam setup (this function's only confirmed caller,
 * game/SoundOptionsMenuDraw.c, does that itself before calling this) and
 * takes x/y/scale as real f32 arguments instead of s32.
 *
 * Real 5-argument (color, text, x, y, scale) signature confirmed via
 * direct disasm - a 3rd "styleId" argument both of this function's real
 * call sites pass (always the literal 0x12) is dead: retail clobbers that
 * argument register with a stack-buffer address before ever reading it,
 * the same class of bogus/unused-argument bug this project has hit
 * several times before (see e.g. game/DrawOffsetQuad.c's own
 * DrawQuadOffsetY/DrawQuadOffsetX comments). Delegates the actual glyph
 * emission to DrawGlyphQuadsForAtlas above (real address/size confirmed
 * contiguous, landed alongside it in this same file).
 *
 * TRUE 100% (raw_bytes_match) - caching `g_activeFontAtlas` into `atlas`
 * before the LayoutText() call matches retail's real register save/
 * reload shape.
 */
void DrawTextGlyphs(u32 colorInt, char *text, f32 x, f32 y, f32 scale) {
    GlyphMetric glyphs[256];
    DrawGlyphParams params;
    FontAtlasContext *atlas = g_activeFontAtlas;
    s32 count = LayoutText(text, glyphs, &params);

    if (count != 0) {
        DrawGlyphQuadsForAtlas(atlas, &params, colorInt, glyphs, count, x, y, scale);
    }
}
