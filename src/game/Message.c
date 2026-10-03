#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/Message.h"
#include "game/MessageChannelParams.h"
#include "game/DrawEngineFlush.h"
#include "game/FlushMessageTextureCacheEntry.h"
#include "game/LayoutText.h"
#include "game/ResetFontAtlas.h"


extern FontAtlasContext* g_activeFontAtlas;
extern FontAtlasContext g_fontAtlas1; /* real storage in game/DolphinRuntimeState.c */
extern FontAtlasContext g_fontAtlas0; /* real storage in game/DolphinRuntimeState.c */


/**
 * @note Address: 0x800CE25C
 * @note Size: 0x1C4
 * @note Match: 100% (fuzzy)
 *
 * Emits one GX_QUADS textured, colored quad per glyph, starting at
 * (fx, fy) and advancing fx by each glyph's `advance`. Called from
 * DrawTextLine/DrawTextLineById below (which bind the texture and set up
 * the TEV state first) and from game/InitTextRenderState.c. `fc` is
 * unused. See game/PadTriggerPopup.c's DrawGlyphQuadsForAtlas for the
 * sibling that does its own GX setup.
 */
void DrawGlyphQuads(s32 count, GlyphMetric* glyphs, DrawGlyphParams* params, s32 colorInt, f32 fx, f32 fy, f32 fc) {
    u8 *colorBytes = (u8 *) &colorInt;
    s32 i;

    FlushChannelState();
    GXBegin(GX_QUADS, GX_VTXFMT0, count * 4);

    for (i = 0; i < count; i++) {
        s16 u = glyphs[i].u;
        s16 v = glyphs[i].v;
        s16 advance = glyphs[i].advance;

        GXPosition3f32(fx, fy, 1.0f);
        GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
        GXTexCoord2s16(u, v);

        GXPosition3f32(fx + advance, fy, 1.0f);
        GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
        GXTexCoord2s16(u + advance * params->atlasCellWidth, v);

        GXPosition3f32(fx + advance, fy + params->cellHeight, 1.0f);
        GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
        GXTexCoord2s16(u + advance * params->atlasCellWidth, v + params->unkA);

        GXPosition3f32(fx, fy + params->cellHeight, 1.0f);
        GXColor4u8(colorBytes[0], colorBytes[1], colorBytes[2], colorBytes[3]);
        GXTexCoord2s16(u, v + params->unkA);

        fx += advance;
    }
    GXEnd();
}

/**
 * @note Address: 0x800CE420
 * @note Size: 0x134
 * @note Match: 100.00% (fuzzy)
 *
 * Lays out `line` via LayoutText into up to 256 glyphs, then - if any
 * glyphs resulted - binds the active font atlas's texture, sets up the
 * shared 2-channel/TEV glyph-rendering state (same setup as
 * DrawTextLineById below), and emits the glyph quads via
 * DrawGlyphQuads at (x,y) with `colorInt`. `size` (0x12 at every
 * call site) is converted to
 * float and forwarded as DrawGlyphQuads's `fc` argument, which that
 * function's own body never reads - real purpose (if any) unconfirmed.
 *
 * NonMatching by 1 real relocation: the s32->f32 casts on x/y/size all
 * share MWCC's standard int-to-double bias constant, which retail
 * references as a named .sdata2 symbol (`lbl_8029F3E8`) but this compile
 * instead pools as its own local anonymous literal (`@75`) - same bit
 * pattern, different symbol/address, so the raw bytes at that one `lfd`
 * differ even though every instruction and every other operand is
 * identical (76/77). report.json's `fuzzy_match_percent` reads 100% for
 * this function - a known false positive for this exact SDA-relocation-
 * placeholder class (see kero_matching_audit_blind_spot memory); do not
 * trust that field alone for functions with int/float casts like this
 * one.
 */
void DrawTextLine(s32 x, s32 y, s32 size, const char *line, s32 colorInt) {
    GlyphMetric glyphs[256];
    DrawGlyphParams params;
    s32 count;

    count = LayoutText(line, glyphs, &params);
    if (count > 0) {
        BindTextTexture(g_activeFontAtlas->textureId);
        SetChannelParams(0, 8, 1);
        SetChannelParams(2, 8, 1);
        ClearVtxDesc(0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        DrawGlyphQuads(count, glyphs, &params, colorInt, (f32) x, (f32) y, (f32) size);
    }
}

/**
 * @note Address: 0x800CE554
 * @note Size: 0x138
 * @note Match: 100.00% (fuzzy)
 *
 * Same as DrawTextLine above but looks up its text via `textId`
 * (LayoutText's ID-based overload) instead of a raw string, and forwards
 * `params.cellWidth` (LayoutText's own output) as DrawGlyphQuads's unused
 * `fc` argument instead of a caller-supplied value.
 *
 * NonMatching by the exact same 1-relocation int-to-double-bias-constant
 * residual as DrawTextLine above (see that function's own comment) -
 * report.json's `fuzzy_match_percent` also reads a false-positive 100%
 * here.
 */
void DrawTextLineById(s32 x, s32 y, void* textId, s32 colorInt) {
    GlyphMetric glyphs[256];
    DrawGlyphParams params;
    s32 count;

    count = LayoutText(textId, glyphs, &params);
    if (count > 0) {
        BindTextTexture(g_activeFontAtlas->textureId);
        SetChannelParams(0, 8, 1);
        SetChannelParams(2, 8, 1);
        ClearVtxDesc(0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        DrawGlyphQuads(count, glyphs, &params, colorInt, (f32) x, (f32) y, params.cellWidth);
    }
}

/**
 * @note Address: 0x800CE68C
 * @note Size: 0x38
 * @note Match: 100.00% (fuzzy)
 *
 * Returns &g_fontAtlas0 for index 0, &g_fontAtlas1 for index 1, NULL
 * otherwise.
 */
FontAtlasContext *GetFontAtlas(s32 a) {
    switch (a) {
    case 0:
        return &g_fontAtlas0;
    case 1:
        return &g_fontAtlas1;
    default:
        return NULL;
    }
}

/**
 * @note Address: 0x800CE6C4
 * @note Size: 0x40
 * @note Match: 100.00% (fuzzy)
 *
 * Sets g_activeFontAtlas to &g_fontAtlas0/&g_fontAtlas1 for index 0/1
 * respectively (returning that same pointer); leaves g_activeFontAtlas
 * untouched and returns NULL for any other index.
 */
FontAtlasContext *SetFontAtlas(s32 a) {
    switch (a) {
    case 0:
        return g_activeFontAtlas = &g_fontAtlas0;
    case 1:
        return g_activeFontAtlas = &g_fontAtlas1;
    }
    return 0;
}

/**
 * @note Address: 0x800CE704
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Resets both font atlases (g_fontAtlas0, g_fontAtlas1) via
 * ResetFontAtlas.
 */
void ResetFontAtlases(void) {
    ResetFontAtlas(&g_fontAtlas0);
    ResetFontAtlas(&g_fontAtlas1);
}

/**
 * @note Address: 0x800CE738 (FlushTextRingSegment2), 0x800CE770 (FlushTextRingSegment1)
 * @note Size: 0x38 each
 * @note Match: 100.00% (fuzzy)
 *
 * A near-identical pair: each flushes one half of the text ring buffer
 * (g_textStringData) - FlushTextRingSegment2 the [unk8,unkC) range,
 * FlushTextRingSegment1 the [unk4,unk8) range - via
 * FlushTextureCacheEntry, forwarding their own `entry`
 * parameter through unmodified as its real 1st argument.
 */
void FlushTextRingSegment2(void *entry) {
    RingBuffer* buf = g_textStringData;
    s32 start = buf->unk8;
    FlushTextureCacheEntry(entry, (u8*) buf + start, buf->unkC - start, 0);
}

void FlushTextRingSegment1(void *entry) {
    RingBuffer* buf = g_textStringData;
    s32 start = buf->unk4;
    FlushTextureCacheEntry(entry, (u8*) buf + start, buf->unk8 - start, 0);
}
