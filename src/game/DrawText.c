#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/Message.h"
#include "game/DrawText.h"
#include "game/LayoutTextLine.h"
#include "game/LayoutText.h"
#include "game/DrawEngineFlush.h"
#include "game/PsVec.h"

extern FontAtlasContext *g_activeFontAtlas;

/**
 * @note Address: 0x8009A1F4
 * @note Size: 0x3A8
 * @note Match: 100% (fuzzy)
 *
 * Draws one line of `text` centered horizontally on `centerX`, with its top
 * edge at `y`: lays it out with LayoutTextLine, then emits one textured,
 * colored GX_QUADS quad per glyph (only the top 3 bytes of `colorArg` are
 * used). When `scale` isn't 1.0f, each quad's corners are scaled about the
 * line's center point {centerX, y + measureCellHeight / 2}, so the whole
 * line grows or shrinks in place; the glyphs' UVs are unaffected.
 *
 * Retail has one glyph loop with the `scale` test inside it, which MWCC
 * unswitches into the two loops seen in the disassembly. The color bytes
 * live in s32 locals: as u8 locals MWCC reloads red from the stack after
 * the GX calls instead of keeping all three in saved registers.
 *
 * NonMatching only because its .sdata2 constants (1.0f and the
 * int-to-float magic double) belong to a pool this file doesn't own; the
 * code is byte-identical.
 */
void DrawText(char *text, s32 colorArg, f32 scale, f32 centerX, f32 y) {
    s32 width;
    union {
        s32 i;
        u8 b[4];
    } color;
    f32 pivot[2];
    DrawGlyphParams params;
    struct {
        f32 x0, y0, x1, y1;
    } quad;
    GlyphMetric glyphs[256];
    FontAtlasContext *atlas = g_activeFontAtlas;
    s32 count;
    s32 x;
    s32 r, g, b;
    s32 i;

    color.i = colorArg;

    count = LayoutTextLine(text, glyphs, &params, &width);

    x = centerX - (width / 2);
    pivot[0] = centerX;
    pivot[1] = y + (atlas->measureCellHeight / 2);

    if (count <= 0) {
        return;
    }

    r = color.b[0];
    g = color.b[1];
    b = color.b[2];

    FlushChannelState();
    GXBegin(GX_QUADS, GX_VTXFMT0, count * 4);

    for (i = 0; i < count; i++) {
        s16 u = glyphs[i].u;
        s16 v = glyphs[i].v;
        s16 advance = glyphs[i].advance;

        quad.x0 = x;
        quad.y0 = y;
        quad.x1 = x + advance;
        quad.y1 = y + params.cellHeight;
        x += advance;

        if (scale != 1.0f) {
            ScalePointAboutPivot(&quad.x0, pivot, scale);
            ScalePointAboutPivot(&quad.x1, pivot, scale);
        }

        GXPosition3f32(quad.x0, quad.y0, 1.0f);
        GXColor3u8(r, g, b);
        GXTexCoord2s16(u, v);

        GXPosition3f32(quad.x1, quad.y0, 1.0f);
        GXColor3u8(r, g, b);
        GXTexCoord2s16(u + advance * params.atlasCellWidth, v);

        GXPosition3f32(quad.x1, quad.y1, 1.0f);
        GXColor3u8(r, g, b);
        GXTexCoord2s16(u + advance * params.atlasCellWidth, v + params.unkA);

        GXPosition3f32(quad.x0, quad.y1, 1.0f);
        GXColor3u8(r, g, b);
        GXTexCoord2s16(u, v + params.unkA);
    }
    GXEnd();
}

/**
 * @note Address: 0x8009A59C
 * @note Size: 0x33C
 *
 * DrawText's sibling: draws `text` starting at (`x`, `y`) instead of
 * centred, laid out by LayoutText, and when `scale` isn't 1.0f scales each
 * glyph quad about `pivot` rather than the line's own centre (callers
 * pass the text's centre). `unused` is passed by every caller but never
 * read.
 *
 * NonMatching: the stack layout - retail puts the quad at 0x10 and the
 * glyph params at 0x20, ours has the params first; no declaration order
 * or quad type changes it.
 */
void DrawTextScaledAbout(f32 *pivot, char *text, s32 colorArg, f32 scale, f32 x, f32 y, f32 unused) {
    union {
        s32 i;
        u8 b[4];
    } color;
    struct {
        f32 x0, y0, x1, y1;
    } quad;
    DrawGlyphParams params;
    GlyphMetric glyphs[256];
    s32 count;
    s32 r, g, b;
    s32 i;

    color.i = colorArg;

    count = LayoutText(text, glyphs, &params);
    if (count <= 0) {
        return;
    }

    r = color.b[0];
    g = color.b[1];
    b = color.b[2];

    FlushChannelState();
    GXBegin(GX_QUADS, GX_VTXFMT0, count * 4);

    for (i = 0; i < count; i++) {
        s16 u = glyphs[i].u;
        s16 v = glyphs[i].v;
        s16 advance = glyphs[i].advance;

        quad.x0 = x;
        quad.y0 = y;
        quad.x1 = x + advance;
        quad.y1 = y + params.cellHeight;
        x += advance;

        if (scale != 1.0f) {
            ScalePointAboutPivot(&quad.x0, pivot, scale);
            ScalePointAboutPivot(&quad.x1, pivot, scale);
        }

        GXPosition3f32(quad.x0, quad.y0, 1.0f);
        GXColor3u8(r, g, b);
        GXTexCoord2s16(u, v);

        GXPosition3f32(quad.x1, quad.y0, 1.0f);
        GXColor3u8(r, g, b);
        GXTexCoord2s16(u + advance * params.atlasCellWidth, v);

        GXPosition3f32(quad.x1, quad.y1, 1.0f);
        GXColor3u8(r, g, b);
        GXTexCoord2s16(u + advance * params.atlasCellWidth, v + params.unkA);

        GXPosition3f32(quad.x0, quad.y1, 1.0f);
        GXColor3u8(r, g, b);
        GXTexCoord2s16(u, v + params.unkA);
    }
    GXEnd();
}
