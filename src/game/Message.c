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

void DrawTextLine(s32 x, s32 y, s32 c, s8* line, s32 colorInt) {
    GlyphMetric glyphs[256];
    DrawGlyphParams params;
    s32 count;

    count = LayoutText(line, glyphs, &params);
    if (count > 0) {
        BindTextTexture((s32) g_activeFontAtlas->textureId);
        MaybeSetChannelParams(0, 8, 1);
        MaybeSetChannelParams(2, 8, 1);
        MaybeResetTevStage(0);
        MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
        MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
        MaybeSetTevStageParam(0, 0xB, 1, 1, 5, 0);
        MaybeDrawGlyphQuads(count, glyphs, &params, colorInt, (f32) x, (f32) y, (f32) c);
    }
}

void DrawTextLineById(s32 x, s32 y, void* textId, s32 colorInt) {
    GlyphMetric glyphs[256];
    DrawGlyphParams params;
    s32 count;

    count = LayoutText(textId, glyphs, &params);
    if (count > 0) {
        BindTextTexture((s32) g_activeFontAtlas->textureId);
        MaybeSetChannelParams(0, 8, 1);
        MaybeSetChannelParams(2, 8, 1);
        MaybeResetTevStage(0);
        MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
        MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
        MaybeSetTevStageParam(0, 0xB, 1, 1, 5, 0);
        MaybeDrawGlyphQuads(count, glyphs, &params, colorInt, (f32) x, (f32) y, params.unk0);
    }
}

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

void* SetFontAtlas(s32 a) {
    switch (a) {
    case 0:
        return g_activeFontAtlas = &g_fontAtlas0;
    case 1:
        return g_activeFontAtlas = &g_fontAtlas1;
    }
    return 0;
}

void ResetFontAtlases(void) {
    ResetFontAtlas(&g_fontAtlas0);
    ResetFontAtlas(&g_fontAtlas1);
}

/* Both 96.4%, 6/14 raw words differ - a plain register-number-shift-by-one
 * tie-break (retail keeps buf/start/0-const one register higher than this
 * compile throughout). Tried inlining the `start` local away - zero byte
 * change. UPDATED 2026-09-04: the earlier "permuter unusable, multi-function
 * noise" note was a setup bug, not a real limitation - re-ran properly with
 * a genuine single-function base.c + single-function target.o
 * (tools/permuter_work/FlushTextRingSegment1, base score 50, correctly
 * matching the 6-word gap this time). ~3750 iterations / 3 minutes
 * (`-j 16 --best-only --stop-on-zero`) found only one better-scoring
 * candidate (30 vs 50) and it was invalid - reads the local `start` before
 * ever assigning it, exploiting undefined-behavior byte luck rather than a
 * real fix (same false-positive-candidate class documented in
 * kero_permuter_setup memory). Genuine register-allocator plateau, not
 * chased further. */
void FlushTextRingSegment2(void *unused) {
    RingBuffer* buf = (RingBuffer*) lbl_8029C1BC;
    s32 start = buf->unk8;
    MaybeFlushMessageTextureCacheEntry((u8*) buf + start, buf->unkC - start, 0);
}

void FlushTextRingSegment1(void *unused) {
    RingBuffer* buf = (RingBuffer*) lbl_8029C1BC;
    s32 start = buf->unk4;
    MaybeFlushMessageTextureCacheEntry((u8*) buf + start, buf->unk8 - start, 0);
}
