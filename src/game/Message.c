#include <dolphin/types.h>
#include <dolphin/gx/GXVert.h>
#include <dolphin/gx/GXGeometry.h>
#include "game/Message.h"
#include "game/MessageChannelParams.h"
#include "game/DrawEngineFlush.h"
#include "game/FlushMessageTextureCacheEntry.h"
#include "game/LayoutText.h"
#include "game/ResetFontAtlas.h"

extern f32 lbl_8029F3E0;
extern FontAtlasContext* g_activeFontAtlas;
extern FontAtlasContext g_fontAtlas1; /* real storage in game/DolphinRuntimeState.c */
extern FontAtlasContext g_fontAtlas0; /* real storage in game/DolphinRuntimeState.c */
extern void* lbl_8029C1BC;


/**
 * @note Address: 0x800CE25C
 * @note Size: 0x1C4
 * @note Match: 58%
 *
 * NOT static despite the local-looking name - CONFIRMED called cross-TU
 * from game/MaybeInitTextRenderState.c's own real disasm (`bl
 * MaybeDrawGlyphQuads` resolves to this exact address, symbols.txt), a
 * genuine wrong-linkage bug in this file's original port, fixed here.
 * See DrawTextLine/DrawTextLineById below for this cluster's own
 * "measure, set up GX state, then emit quads" callers, and game/
 * DrawTextGlyphs.c's DrawGlyphQuadsForAtlas for the explicit-atlas
 * sibling that does its own GX setup instead of relying on the caller.
 */
void MaybeDrawGlyphQuads(s32 count, GlyphMetric* glyphs, DrawGlyphParams* params, s32 colorInt, f32 fx, f32 fy, f32 fc) {
    union {
        s32 i;
        u8 b[4];
    } color;
    u8 r, g, b, a;
    f32 curX;
    s32 i;

    MaybeFlushChannelState();
    GXBegin(GX_QUADS, GX_VTXFMT0, (count * 4) & 0xFFFC);

    color.i = colorInt;
    r = color.b[0];
    g = color.b[1];
    b = color.b[2];
    a = color.b[3];

    curX = fx;
    for (i = 0; i < count; i++, glyphs++) {
        f32 nextX = curX + (f32) glyphs->advance;

        GXPosition3f32(curX, fy, lbl_8029F3E0);
        GXColor4u8(r, g, b, a);
        GXTexCoord2s16(glyphs->unk0, glyphs->unk2);

        GXPosition3f32(nextX, fy, lbl_8029F3E0);
        GXColor4u8(r, g, b, a);
        GXTexCoord2s16(glyphs->unk0 + glyphs->advance * params->unk8, glyphs->unk2);

        GXPosition3f32(nextX, fy + params->unk4, lbl_8029F3E0);
        GXColor4u8(r, g, b, a);
        GXTexCoord2s16(glyphs->unk0 + glyphs->advance * params->unk8, glyphs->unk2 + params->unkA);

        GXPosition3f32(curX, fy + params->unk4, lbl_8029F3E0);
        GXColor4u8(r, g, b, a);
        GXTexCoord2s16(glyphs->unk0, glyphs->unk2 + params->unkA);

        curX = nextX;
    }
    GXEnd();
}

/**
 * @note Address: 0x800CE420
 * @note Size: 0x134
 * @note Match: 99%
 *
 * Lays out `line` via LayoutText into up to 256 glyphs, then - if any
 * glyphs resulted - binds the active font atlas's texture, sets up the
 * shared 2-channel/TEV glyph-rendering state (same setup as
 * DrawTextLineById below), and emits the glyph quads via
 * MaybeDrawGlyphQuads at (x,y) with `colorInt`. `c` is converted to
 * float and forwarded as MaybeDrawGlyphQuads's `fc` argument, which that
 * function's own body never reads - real purpose (if any) unconfirmed.
 *
 * NonMatching by 1 real relocation: the s32->f32 casts on x/y/c all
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
void DrawTextLine(s32 x, s32 y, s32 c, s8* line, s32 colorInt) {
    GlyphMetric glyphs[256];
    DrawGlyphParams params;
    s32 count;

    count = LayoutText(line, glyphs, &params);
    if (count > 0) {
        BindTextTexture((s32) g_activeFontAtlas->textureId);
        SetChannelParams(0, 8, 1);
        SetChannelParams(2, 8, 1);
        MaybeResetTevStage(0);
        MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
        MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
        MaybeSetTevStageParam(0, 0xB, 1, 1, 5, 0);
        MaybeDrawGlyphQuads(count, glyphs, &params, colorInt, (f32) x, (f32) y, (f32) c);
    }
}

/**
 * @note Address: 0x800CE554
 * @note Size: 0x138
 * @note Match: 99%
 *
 * Same as DrawTextLine above but looks up its text via `textId`
 * (LayoutText's ID-based overload) instead of a raw string, and forwards
 * `params.unk0` (LayoutText's own output) as MaybeDrawGlyphQuads's unused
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
        BindTextTexture((s32) g_activeFontAtlas->textureId);
        SetChannelParams(0, 8, 1);
        SetChannelParams(2, 8, 1);
        MaybeResetTevStage(0);
        MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
        MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
        MaybeSetTevStageParam(0, 0xB, 1, 1, 5, 0);
        MaybeDrawGlyphQuads(count, glyphs, &params, colorInt, (f32) x, (f32) y, params.unk0);
    }
}

/**
 * @note Address: 0x800CE68C
 * @note Size: 0x38
 * @note Match: 100%
 *
 * Returns &g_fontAtlas0 for index 0, &g_fontAtlas1 for index 1, NULL
 * otherwise.
 */
void* GetFontAtlas(s32 a) {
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
 * @note Match: 100%
 *
 * Sets g_activeFontAtlas to &g_fontAtlas0/&g_fontAtlas1 for index 0/1
 * respectively (returning that same pointer); leaves g_activeFontAtlas
 * untouched and returns NULL for any other index.
 */
void* SetFontAtlas(s32 a) {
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
 * @note Match: 100%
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
 *
 * A near-identical pair: each flushes one half of the text ring buffer
 * (lbl_8029C1BC) - FlushTextRingSegment2 the [unk8,unkC) range,
 * FlushTextRingSegment1 the [unk4,unk8) range - via
 * MaybeFlushMessageTextureCacheEntry.
 *
 * REAL SIGNATURE FIX (2026-09-18): the previous 3-arg call dropped
 * this function's own `entry` parameter entirely (it was named
 * `unused` and never referenced in the body, matching the real disasm
 * showing r3 untouched throughout) - it's a real "hidden register
 * forward" (like ArcSinPoly's own float-register case): whatever THIS
 * function's own caller passed in r3 flows straight through as
 * MaybeFlushMessageTextureCacheEntry's real 1st argument, unmodified.
 * The old 3-arg call's own residual (6/14 raw words, blamed on a
 * "register-number-shift-by-one tie-break") was actually caused by
 * this dropped argument shifting every later register - not yet
 * re-verified since the fix, may close further or fully.
 */
void FlushTextRingSegment2(void *entry) {
    RingBuffer* buf = (RingBuffer*) lbl_8029C1BC;
    s32 start = buf->unk8;
    MaybeFlushMessageTextureCacheEntry(entry, (u8*) buf + start, buf->unkC - start, 0);
}

void FlushTextRingSegment1(void *entry) {
    RingBuffer* buf = (RingBuffer*) lbl_8029C1BC;
    s32 start = buf->unk4;
    MaybeFlushMessageTextureCacheEntry(entry, (u8*) buf + start, buf->unk8 - start, 0);
}
