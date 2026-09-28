#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/Message.h"
#include "game/MessageChannelParams.h"
#include "game/DrawEngineFlush.h"
#include "game/TevStageSetters.h"
#include "game/game.h"
#include "game/SetSlotOption.h"
#include "game/LayoutText.h"
#include "game/LayoutTextLine.h"
#include "game/DrawTextGlyphs.h"

extern FontAtlasContext *g_activeFontAtlas;

/**
 * @note Address: 0x800BBD58
 * @note Size: 0x11C
 * @note Match: 100% (fuzzy)
 *
 * Draws `text` as one line centred in a `boxWidth` x `boxHeight` box whose
 * top-left corner is (`x`, `y`): lays it out with LayoutTextLine, then
 * emits it with DrawGlyphQuadsForAtlas. The horizontal offset is the
 * integer half of the spare width. `unused` is never read; the only caller
 * passes -1.
 */
void DrawTextCenteredInBox(u32 colorInt, char *text, s32 boxWidth, s32 boxHeight, s32 unused, f32 x, f32 y, f32 depth) {
    GlyphMetric glyphs[256];
    DrawGlyphParams params;
    s32 width;
    FontAtlasContext *atlas = g_activeFontAtlas;
    s32 count = LayoutTextLine(text, glyphs, &params, &width);

    if (count != 0) {
        y += ((f32) boxHeight - params.cellHeight) / 2;
        x += (boxWidth - width) / 2;
        DrawGlyphQuadsForAtlas(atlas, &params, colorInt, glyphs, count, x, y, depth);
    }
}

/**
 * @note Address: 0x800BBE74
 * @note Size: 0x90
 * @note Match: 100% (fuzzy)
 *
 * A float-coordinate sibling of DrawTextLine (game/Message.c): lays
 * out `text` via LayoutText, then delegates the actual glyph emission
 * to DrawGlyphQuadsForAtlas below. `styleId` is unused; every caller
 * passes 0x12.
 */
void DrawTextGlyphs(u32 colorInt, char *text, s32 styleId, f32 x, f32 y, f32 scale) {
    GlyphMetric glyphs[256];
    DrawGlyphParams params;
    FontAtlasContext *atlas = g_activeFontAtlas;
    s32 count = LayoutText(text, glyphs, &params);

    if (count != 0) {
        DrawGlyphQuadsForAtlas(atlas, &params, colorInt, glyphs, count, x, y, scale);
    }
}

/**
 * @note Address: 0x800BBF04
 * @note Size: 0x208
 * @note Match: 100% (fuzzy)
 *
 * The explicit-atlas sibling of game/Message.c's DrawGlyphQuads (called
 * by DrawTextGlyphs and DrawTextCenteredInBox above): the
 * same per-glyph POS3f32 + COLOR4u8 + TEXCOORD2s16 quad loop, advancing
 * `x` by each glyph's `advance`, but it binds `atlas`'s texture and sets up
 * its own slot/channel/TEV state first instead of relying on the caller.
 * The four color bytes are read straight out of `colorInt`'s stack slot.
 *
 * NonMatching only because its .sdata2 int-to-float constant belongs to a
 * pool this file doesn't own; the code is byte-identical.
 */
void DrawGlyphQuadsForAtlas(FontAtlasContext *atlas, DrawGlyphParams *params, s32 colorInt, GlyphMetric *glyphs, s32 count, f32 x, f32 y, f32 depth) {
    u8 *colorBytes = (u8 *) &colorInt;
    s32 i;

    BindTextTexture(atlas->textureId);
    SetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
    SetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);
    SetChannelParams(0, 8, 1);
    SetTevOrderChannel(0, 4);
    FlushChannelState();

    GXBegin(GX_QUADS, GX_VTXFMT0, count * 4);

    for (i = 0; i < count; i++) {
        s16 u = glyphs[i].u;
        s16 v = glyphs[i].v;
        s16 advance = glyphs[i].advance;
        s16 uWidth = advance * params->atlasCellWidth;

        GXPosition3f32(x, y, depth);
        GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
        GXTexCoord2s16(u, v);

        GXPosition3f32(x + advance, y, depth);
        GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
        GXTexCoord2s16(u + uWidth, v);

        GXPosition3f32(x + advance, y + params->cellHeight, depth);
        GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
        GXTexCoord2s16(u + uWidth, v + params->unkA);

        GXPosition3f32(x, y + params->cellHeight, depth);
        GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
        GXTexCoord2s16(u, v + params->unkA);

        x += advance;
    }
    GXEnd();
}
