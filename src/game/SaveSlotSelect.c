/* The save slot select screen and its memory card UI: one translation unit
 * from 0x80099F2C to 0x8009DB04 (the confirm popup, the text drawers, the
 * slot picker's phase handlers and its init/update/exit) with its own .data
 * and .sdata2. Unlike the world hub it is generated in source order. */
#include <dolphin/types.h>
#include "game/TextureCatalog.h"
#include "game/BindTextRenderState.h"
#include "game/UpdateSaveSlotSelectState.h"
#include "game/InitSaveSlotSelectState.h"
#include "game/ExitSaveSlotSelectState.h"
#include "game/SaveSlotSelectPhases.h"
#include <dolphin/gx.h>
#include "game/MemoryCardConfirmPopup.h"
#include "game/PadTriggerPopup.h"
#include "game/GameSettings.h"
#include "game/TextLinePair.h"
#include "game/ResourceSlotTable.h"
#include "game/TextureCacheEntry.h"
#include "game/Message.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawQuad.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawText.h"
#include "game/LayoutTextLine.h"
#include "game/LayoutText.h"
#include "game/PsVec.h"
#include "game/MessageChannelParams.h"
#include "game/GetTextureCacheSlot.h"
#include "game/RenderPipelineState.h"
#include <dolphin/os.h>
#include <string.h>
#include "game/SaveSlotState.h"
#include "game/InitSoundEngineState.h"
#include <stdio.h>
#include "game/SaveSlotSelectState.h"
#include "game/TevStageSetters.h"
#include "game/game.h"
#include "game/SetSlotOption.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/SaveSlotSelectDraw.h"
#include "game/GetCardWorkerResult.h"
#include "game/PrepareSaveCardFile.h"
#include "game/CardWorkerJobs.h"
#include "main.h"
#include <dolphin/card.h>
#include "game/LanguageStringTables.h"
#include "game/GetLanguage.h"
#include "game/GetConfigFields0x38To0x64.h"
#include "game/WidgetRecord.h"
#include "game/sweep_data/sweep_data_80143640.h"
#include "game/ProbeCardStatus.h"
#include "game/ShowSaveScreenMessage.h"
#include "game/MTRandom.h"
#include "game/GetConfigField0x44.h"
#include "game/Crc32.h"
#include "game/WaitAndFadeSaveSlotSelectTransition.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/ScreenFadeOverlay.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/SetScreenFadeOverlayEasingType.h"
#include "game/StopCardWorkerThread.h"
#include "game/FadeColors.h"
#include "game/Color4f.h"
#include "game/PlayUISound.h"
#include "game/DvdAssetPaths.h"
#include "game/MainLoop.h"
#include "game/Scene.h"
#include "game/DvdReadMode.h"
#include "doom/z_zone.h"
#include "game/AmbientSoundChannel.h"
#include "game/FadeState.h"
#include "game/ResetScene.h"
#include "game/SetupHelpPopupWidget.h"
#include "game/FlushMessageTextureCacheEntry.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/FreeRecordHeapBuffers.h"
#include "game/SetBgmVolume.h"
#include "game/SetSeVolume.h"
#include "game/AllocWidgetRecord.h"
#include "game/SetWidgetRecordCellSize.h"
#include "game/CardWorkerThread.h"
#include "game/FreeAllWidgetRecords.h"
#include "game/DrawActiveWidgetRecords.h"
#include "game/UpdateActiveWidgetRecords.h"
#include "game/Movie.h"
#include "game/StereoMonoModeThunk.h"
#include "game/MathConstants.h"

SaveSlotSelectState *g_saveSlotSelectState;

/* The save picker's fades: in from black (InitSaveSlotSelectState) and out
 * to black (WaitAndFadeSaveSlotSelectTransition). File-scope constants:
 * retail pools them ahead of the unit's strings, in this order. */
const Color4f kSaveSlotSelectFadeInColorStart = {0.0f, 0.0f, 0.0f, 1.0f};
const Color4f kSaveSlotSelectFadeInColorEnd = {0.0f, 0.0f, 0.0f, 0.0f};
const Color4f kSaveSlotSelectFadeOutColorStart = {0.0f, 0.0f, 0.0f, 0.0f};
const Color4f kSaveSlotSelectFadeOutColorEnd = {0.0f, 0.0f, 0.0f, 1.0f};


extern FontAtlasContext *g_activeFontAtlas;


/* The phase handlers, indexed by SaveSlotSelectState.phase
 * (UpdateSaveSlotSelectState). */
static SaveSlotSelectPhaseHandler g_saveSlotSelectPhaseHandlers[18] = {
    SaveSlotPhaseInit,
    ProbeSaveSlotSelectCard,
    WaitAndFadeSaveSlotSelectTransition,
    WaitAndFadeSaveSlotSelectTransition,
    SaveSlotPhaseMountCard,
    SaveSlotPhaseScanCard,
    SaveSlotPhaseReadSaveFile,
    SaveSlotPhasePickSlot,
    SaveSlotPhaseConfirmDeleteFile,
    SaveSlotPhaseConfirmFormat,
    SaveSlotPhaseWaitForButton,
    SaveSlotPhaseHold11,
    SaveSlotPhaseConfirmErase,
    SaveSlotPhaseWriteSaveFile,
    SaveSlotPhaseConfirmSave,
    SaveSlotPhaseConfirmContinue,
    SaveSlotPhaseHold16,
    SaveSlotPhaseHold17,
};

/* The save slot frames and the backdrop drawn behind each. */
static struct {
    FloatUvRect boxes[4][2]; /* each slot's frame, and a rect placed relative to it */
    FloatUvRect backdrop;    /* drawn behind each slot, placed relative to its frame */
} kSaveSlotRects = {
    {
        {{15.0f, 113.0f, 167.0f, 313.0f, {{0, 7680, 4864, 14080}}},
         {55.0f, 17.0f, 95.0f, 65.0f, {{5632, 3072, 6912, 4608}}}},
        {{167.0f, 113.0f, 319.0f, 313.0f, {{0, 7680, 4864, 14080}}},
         {55.0f, 17.0f, 95.0f, 65.0f, {{6912, 3072, 8192, 4608}}}},
        {{319.0f, 113.0f, 471.0f, 313.0f, {{0, 7680, 4864, 14080}}},
         {55.0f, 17.0f, 95.0f, 65.0f, {{8192, 3072, 9472, 4608}}}},
        {{471.0f, 113.0f, 623.0f, 313.0f, {{0, 7680, 4864, 14080}}},
         {55.0f, 17.0f, 95.0f, 65.0f, {{9472, 3072, 10752, 4608}}}},
    },
    {0.0f, 0.0f, 160.0f, 208.0f, {{4864, 7680, 9984, 14336}}},
};

/* The screen's fixed decorations and prompts. */
static TexturedRect kSaveSlotSelectDecor[18] = {
    {92, 43, 548, 91, 0, 0, 14592, 1536},
    {92, 43, 548, 91, 0, 1536, 14592, 3072},
    {442, 345, 482, 385, 14592, 0, 15872, 1280},
    {442, 345, 482, 385, 9984, 12288, 11264, 13568},
    {486, 346, 598, 386, 0, 6400, 3584, 7680},
    {484, 344, 604, 392, 9984, 7680, 13824, 9216},
    {478, 393, 518, 433, 14592, 1280, 15872, 2560},
    {478, 393, 518, 433, 9984, 12288, 11264, 13568},
    {486, 346, 598, 386, 7168, 6400, 10752, 7680},
    {484, 344, 604, 392, 9984, 10752, 13824, 12288},
    {74, 344, 314, 368, 0, 4608, 7680, 5376},
    {46, 340, 346, 444, 16128, 0, 16384, 3328},
    {0, 0, 128, 128, 27648, 1280, 31744, 5376},
    {477, 345, 549, 393, 0, 3072, 2304, 4608},
    {461, 392, 565, 440, 2304, 3072, 5632, 4608},
    {46, 340, 346, 438, 15360, 9216, 15616, 9472},
    {522, 394, 634, 434, 3584, 6400, 7168, 7680},
    {520, 392, 630, 440, 9984, 9216, 13504, 10752},

};

/* Shown under the selected slot for its beaten rivals (nonzero rivalWins). */
static TexturedRect kRivalBadgeIcons[18] = {
    {0, 0, 40, 32, 0, 5376, 1280, 6400},
    {0, 0, 40, 32, 10752, 3072, 12032, 4096},
    {0, 0, 40, 32, 0, 5376, 1280, 6400},
    {0, 0, 40, 32, 0, 5376, 1280, 6400},
    {0, 0, 40, 32, 1280, 5376, 2560, 6400},
    {0, 0, 40, 32, 2560, 5376, 3840, 6400},
    {0, 0, 40, 32, 3840, 5376, 5120, 6400},
    {0, 0, 40, 32, 5120, 5376, 6400, 6400},
    {0, 0, 40, 32, 6400, 5376, 7680, 6400},
    {0, 0, 40, 32, 7680, 5376, 8960, 6400},
    {0, 0, 40, 32, 8960, 5376, 10240, 6400},
    {0, 0, 40, 32, 10240, 5376, 11520, 6400},
    {0, 0, 40, 32, 12032, 3072, 13312, 4096},
    {0, 0, 40, 32, 13312, 3072, 14592, 4096},
    {0, 0, 40, 32, 14592, 3072, 15872, 4096},
    {0, 0, 40, 32, 12032, 4096, 13312, 5120},
    {0, 0, 40, 32, 13312, 4096, 14592, 5120},
    {0, 0, 40, 32, 14592, 4096, 15872, 5120},

};

/* The scrolling background tile. */
static TexturedRect kSaveSlotSelectBgTile = {0, 0, 128, 64, 11776, 5376, 15872, 7424};

/* TexturedRect[6]: disasm at 0x8009A08C-0x8009A1D0 loads this table with a
 * clean 0x10-byte stride (0,0x10,0x20,0x30,0x40,0x50) and passes each entry
 * to DrawQuadOffsetXY.
 */
static TexturedRect kConfirmPopupRowRects[6] = {
    { 0, 0, 64, 48, 0, 0, 4096, 6144 },
    { 64, 0, 136, 48, 4096, 0, 4608, 6144 },
    { 136, 0, 160, 48, 4608, 0, 6144, 6144 },
    { 0, 0, 64, 48, 6144, 0, 10240, 6144 },
    { 64, 0, 136, 48, 10240, 0, 10752, 6144 },
    { 136, 0, 160, 48, 10752, 0, 12288, 6144 },
};


 /* "%3d:%02d" */

/* DrawSaveSlotBox follows DrawSaveSlotSelectScreen in the binary. */
static void DrawSaveSlotBox(FloatUvRect *frame, FloatUvRect *plate, f32 depth, s32 unused0, BOOL isSelected,
                            SaveSlotData *slot);

/* The texture cache slot of `font`'s text texture. */
static inline DrawItemList *GetFontTextureSlot(FontAtlasContext *font) {
    return GetTextureCacheSlot(g_renderState.texBindingCache, font->textureId);
}

/* Scales `rect` about `pivot` by `k`. */
static inline void ScaleFloatUvRect(FloatUvRect *rect, f32 *pivot, f32 k) {
    ScalePointAboutPivot(&rect->x0, pivot, k);
    ScalePointAboutPivot(&rect->x1, pivot, k);
}

/* Copies `src` to `dst`, moved by (`x`, `y`). */
static inline void PlaceFloatUvRect(FloatUvRect *dst, FloatUvRect *src, f32 x, f32 y) {
    *dst = *src;
    dst->x0 += x;
    dst->x1 += x;
    dst->y0 += y;
    dst->y1 += y;
}


/**
 * @note Address: 0x80099F2C
 * @note Size: 0x100
 * @note Match: 100.00% (fuzzy)
 *
 * Opens the Memory Card Manager's two-item confirmation popup (g_confirmPrompts's
 * line pair for the current language) at (`x`, `y`), with item `selected`
 * (0 or 1) highlighted. The popup is already fully open and stays open once
 * answered; MemoryCardConfirmPopupCallback draws it.
 */
PadTriggerPopupRecord *OpenMemoryCardConfirmPopupAt(s16 x, s16 y, s32 selected) {
    return OpenMemoryCardConfirmPopup(x, y, selected);
}

/**
 * @note Address: 0x8009A02C
 * @note Size: 0x1C8
 * @note Match: 100.00% (fuzzy)
 *
 * The confirmation popup's owner hook (PadTriggerPopupCallback). It lets the
 * popup handle its input (op 2) and draws it in place of the kind's draw
 * function (op 3): each item is a framed row from resource slot 8's texture,
 * 0x28 pixels below the previous one, with the highlighted row's frame and
 * text colour.
 */
s32 MemoryCardConfirmPopupCallback(PadTriggerPopupRecord *record, s32 op, s32 arg) {
    s32 i;
    s32 x;
    s32 y;
    s32 rowY;

    if (op == 2) {
        return 0;
    }
    if (op == 3) {
        x = record->pos.x;
        y = record->pos.y;
        if (IsResourceSlotLoaded(8) == 0) {
            LoadTextureCacheEntry(GetResourceSlot(8), 1, 0x430);
        }
        SetFontAtlas(0);
        for (i = 0; i < record->itemCount; i++) {
            rowY = y + i * 0x28;
            BindTextTexture(GetResourceSlotBinding(8));
            ClearVtxDesc(0);
            SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
            SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
            FlushChannelState();
            if (record->items[i].flags & PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED) {
                DrawQuadOffsetXY(&kConfirmPopupRowRects[0], 1, x, rowY);
                DrawQuadOffsetXY(&kConfirmPopupRowRects[1], 1, x, rowY);
                DrawQuadOffsetXY(&kConfirmPopupRowRects[2], 1, x, rowY);
            } else {
                DrawQuadOffsetXY(&kConfirmPopupRowRects[3], 1, x, rowY);
                DrawQuadOffsetXY(&kConfirmPopupRowRects[4], 1, x, rowY);
                DrawQuadOffsetXY(&kConfirmPopupRowRects[5], 1, x, rowY);
            }
            DrawTextLine(x + 0x14, y + 0xC + i * 0x28, 0x12, record->items[i].text,
                         (record->items[i].flags & PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED) ? 0x78FF : 0x49FF);
        }
    }
    return 1;
}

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

/**
 * @note Address: 0x8009A8D8
 * @note Size: 0xD0
 * @note Match: 100% (fuzzy)
 *
 * The text-specific render-state prep called right before DrawText in
 * DrawLanguageSelectMenu: looks up a cache slot via
 * GetTextureCacheSlot (given the render-state's +0x1168 field and the
 * active text context's texture ID) and invalidates it (-1), then configures
 * 3 Tev stages and re-binds the active text texture. The Tev values here
 * match game/Message.c's own text-setup block exactly -
 * DrawLanguageSelectMenu's own inline Tev setup (for its background
 * quads) legitimately differs, since it's a separate draw pass, not the same
 * setup with a bug (see that file's own comment on
 * DrawFullscreenGradientQuad/this function).
 */
void BindTextRenderState(void) {
    FontAtlasContext *ctx = g_activeFontAtlas;
    s32 *slot = (s32 *) GetTextureCacheSlot(g_renderState.texBindingCache, (s32) ctx->textureId);

    *slot = -1;

    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGB, GX_RGB8, 0);

    BindTextTexture((s32) ctx->textureId);

    SetChannelParams(0, 9, 0, 1);
    SetChannelParams(2, 9, 0, 1);
}

/**
 * @note Address: 0x8009A9A8
 * @note Size: 0x94
 * @note Match: 100% (fuzzy)
 *
 * Boot-time save-slot init: clears g_saveDataBuffer, points
 * g_currentSaveSlot at the slot 0x18 bytes into it, and seeds its flags
 * from g_gameSettings.soundModeOffset (bit 0 set when OSGetSoundMode()
 * returns nonzero), then copies the BGM/SE volumes and controller type
 * from g_gameSettings.
 */
void InitSoundEngineState(void) {
    memset(&g_saveDataBuffer, 0, sizeof(SaveDataBuffer));
    g_playTimeSaveSlot = 0;
    g_currentSaveSlot = &g_saveDataBuffer.slots[0];
    g_currentSaveSlot->flags = g_gameSettings.soundModeOffset;

    if (OSGetSoundMode() != 0) {
        g_currentSaveSlot->flags |= 1;
    }

    g_currentSaveSlot->bgmVolume = g_gameSettings.bgmVolume;
    g_currentSaveSlot->seVolume = g_gameSettings.seVolume;
    g_currentSaveSlot->controllerType = g_gameSettings.controllerType;
}

/**
 * @note Address: 0x8009AA3C
 * @note Size: 0x8
 *
 * Save slot select phase 11: does nothing and stays.
 */
s32 SaveSlotPhaseHold11(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {

    return -1;

}

/**
 * @note Address: 0x8009AA44
 * @note Size: 0x5B8
 * @note Match: 99.34% (fuzzy)
 *
 * Draws the save slot select screen: a vertical gradient over the whole
 * screen, the scrolling tiled background, the four slots
 * (DrawSaveSlotBox, the cursor's slot highlighted), the fixed decorations
 * with either the play or the delete prompt set, and, when the cursor's
 * slot is in use, a badge for each rival it has beaten (nonzero rivalWins)
 * from the fourth on, eight to a row.
 *
 * NonMatching: register numbering only.
 */
void DrawSaveSlotSelectScreen(SaveSlotSelectState *state) {
    u8 gradTop[4];
    u8 gradBottom[4];
    TexturedRect tile;
    s32 phase;
    s32 xScroll;
    s32 y;
    s32 x;
    s32 i;

    SetFontAtlas(0);
    *(u32 *) gradBottom = 0x33A5CBFF;
    *(u32 *) gradTop = 0xA1D8E1FF;

    BindTextTexture(-1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 0);
    SetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 1);
    SetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
    SetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);
    SetChannelParams(0, 9, 0, 1);
    SetChannelParams(2, 9, 0, 1);
    SetTexCoordGenCount(0);
    SetTevOrder(0, 0xFF, 0xFF, 4);
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
    FlushChannelState();

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(0, 0, 1);
    GXColor4u8(gradTop[0], gradTop[1], gradTop[2], gradTop[3]);
    GXPosition3s16(0x280, 0, 1);
    GXColor4u8(gradTop[0], gradTop[1], gradTop[2], gradTop[3]);
    GXPosition3s16(0x280, 0x1E0, 1);
    GXColor4u8(gradBottom[0], gradBottom[1], gradBottom[2], gradBottom[3]);
    GXPosition3s16(0, 0x1E0, 1);
    GXColor4u8(gradBottom[0], gradBottom[1], gradBottom[2], gradBottom[3]);
    GXEnd();

    BindTextTexture(state->textures[0].boundIndex);
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    FlushChannelState();

    phase = state->bgScrollPhase;
    tile = kSaveSlotSelectBgTile;
    xScroll = phase % 128;
    for (y = -(phase % 64); y < 0x1E0; y += 0x40) {
        for (x = xScroll - 0x80; x < 0x280; x += 0x80) {
            tile.x0 = x;
            tile.y0 = y;
            tile.x1 = x + 0x80;
            tile.y1 = y + 0x40;
            DrawQuad(&tile, 0x7D0);
        }
    }

    DrawSaveSlotBox(&kSaveSlotRects.boxes[0][0], &kSaveSlotRects.boxes[0][1], 1.9e+03f, 0, state->cursor == 0,
                    &g_saveDataBuffer.slots[0]);
    DrawSaveSlotBox(&kSaveSlotRects.boxes[1][0], &kSaveSlotRects.boxes[1][1], 1.9e+03f, 0, state->cursor == 1,
                    &g_saveDataBuffer.slots[1]);
    DrawSaveSlotBox(&kSaveSlotRects.boxes[2][0], &kSaveSlotRects.boxes[2][1], 1.9e+03f, 0, state->cursor == 2,
                    &g_saveDataBuffer.slots[2]);
    DrawSaveSlotBox(&kSaveSlotRects.boxes[3][0], &kSaveSlotRects.boxes[3][1], 1.9e+03f, 0, state->cursor == 3,
                    &g_saveDataBuffer.slots[3]);

    BindTextTexture(state->textures[0].boundIndex);
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    FlushChannelState();

    DrawQuad(&kSaveSlotSelectDecor[11], 0x708);
    DrawQuad(&kSaveSlotSelectDecor[10], 0x4B0);
    DrawQuad(&kSaveSlotSelectDecor[3], 0x708);
    DrawQuad(&kSaveSlotSelectDecor[2], 0x4B0);
    DrawQuad(&kSaveSlotSelectDecor[7], 0x708);
    DrawQuad(&kSaveSlotSelectDecor[6], 0x4B0);
    DrawQuad(&kSaveSlotSelectDecor[17], 0x708);
    DrawQuad(&kSaveSlotSelectDecor[16], 0x4B0);
    if (state->deleteMode == 0) {
        DrawQuad(&kSaveSlotSelectDecor[0], 0x4B0);
        DrawQuad(&kSaveSlotSelectDecor[5], 0x708);
        DrawQuad(&kSaveSlotSelectDecor[4], 0x4B0);
    } else {
        DrawQuad(&kSaveSlotSelectDecor[1], 0x44C);
        DrawQuad(&kSaveSlotSelectDecor[9], 0x708);
        DrawQuad(&kSaveSlotSelectDecor[8], 0x4B0);
    }
    FlushChannelState();

    if (g_saveDataBuffer.slots[state->cursor].kdMagic == 0x4B44) {
        SaveSlotData *slot = &g_saveDataBuffer.slots[state->cursor];
        s32 shown;

        for (i = shown = 0; i < 18; i++) {
            if (i > 2 && slot->rivalWins[i] != 0) {
                DrawQuadOffsetXY(&kRivalBadgeIcons[i], 0x3E8, ((shown & 7) << 5) + 0x3E,
                                 ((shown >> 3) << 5) + 0x173);
                shown++;
            }
        }
    }

    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 0);
}

/**
 * @note Address: 0x8009AFFC
 * @note Size: 0x510
 *
 * Draws one save slot: the shared slot backdrop and `plate`, both placed
 * relative to `frame`, and `frame` itself. The selected slot draws at full
 * size and colour; the others shrink about the frame's centre and are
 * tinted. An occupied slot then shows its localized "Play Time" label
 * with an H:MM readout and its "Money" label with the amount; an empty one
 * shows the localized "NEW" label. `unused0` is never read.
 *
 * NonMatching: register numbering and scheduling only (the pivot's float
 * registers, and the order of two loads before the DrawText calls).
 */
static void DrawSaveSlotBox(FloatUvRect *frame, FloatUvRect *plate, f32 depth, s32 unused0, BOOL isSelected,
                            SaveSlotData *slot) {
    char buf[40];
    FloatUvRect backdrop;
    FloatUvRect scaled;
    FloatUvRect placed;
    f32 pivot[2];
    f32 scale;
    u32 tint;

    pivot[0] = (frame->x0 + frame->x1) * 0.5f;
    pivot[1] = (frame->y0 + frame->y1) * 0.5f;
    scale = 1.0f;
    if (!isSelected) {
        scale = 0.9f;
        tint = 0xE6E6FFFF;
    } else {
        tint = 0xFFFFFFFF;
    }

    BindTextTexture(g_saveSlotSelectState->textures[0].boundIndex);
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
    FlushChannelState();

    PlaceFloatUvRect(&backdrop, &kSaveSlotRects.backdrop, frame->x0, frame->y0);
    if (1.0f != scale) {
        ScaleFloatUvRect(&backdrop, pivot, scale);
    }
    DrawColoredFloatUvRectQuad(&backdrop, tint, 1.0f + depth);

    if (1.0f == scale) {
        DrawColoredFloatUvRectQuad(frame, tint, depth);
    } else {
        scaled = *frame;
        ScaleFloatUvRect(&scaled, pivot, scale);
        DrawColoredFloatUvRectQuad(&scaled, tint, depth);
    }

    PlaceFloatUvRect(&placed, plate, frame->x0, frame->y0);
    if (1.0f != scale) {
        ScaleFloatUvRect(&placed, pivot, scale);
    }
    DrawColoredFloatUvRectQuad(&placed, tint, depth);

    {
        FontAtlasContext *font = g_activeFontAtlas;
        s32 language = g_gameSettings.language;
        f32 labelY;

        GetFontTextureSlot(font)->defaultChanColor.packed = 0xFFFFFFFF;
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGB, GX_RGB8, 0);
        BindTextTexture(font->textureId);
        SetChannelParams(0, 9, 0, 1);
        SetChannelParams(2, 9, 0, 1);

        if ((s32) slot->kdMagic == 0x4B44) {
            u32 minutes = slot->playSeconds / 60;

            labelY = 75.0f + frame->y0;
            DrawText(g_saveSlotLabels[language][0], 0x7DFFFF, scale, pivot[0], labelY);
            sprintf(buf, "%3d:%02d", minutes / 60, minutes % 60);
            DrawText(buf, 0x7DFFFF, scale, pivot[0], 25.0f + labelY);

            labelY = 1.3e+02f + frame->y0;
            DrawText(g_saveSlotLabels[language][1], 0x7DFFFF, scale, pivot[0], labelY);
            sprintf(buf, "%6d", slot->money);
            DrawText(buf, 0x7DFFFF, scale, pivot[0], 25.0f + labelY);
        } else {
            DrawText(g_saveSlotEmptyLabels[language], 0x7DFFFF, scale, pivot[0], 75.0f + frame->y0);
        }
    }
}

/**
 * @note Address: 0x8009B50C
 * @note Size: 0x8
 *
 * Save slot select phase 17: does nothing and stays.
 */
s32 SaveSlotPhaseHold17(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {

    return -1;

}

/**
 * @note Address: 0x8009B514
 * @note Size: 0x8
 *
 * Save slot select phase 16: does nothing and stays.
 */
s32 SaveSlotPhaseHold16(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {

    return -1;

}

/**
 * @note Address: 0x8009B51C
 * @note Size: 0x11C
 *
 * Save slot select phase 13: writes the save file (PrepareSaveCardFile,
 * then a write by name) and reports the result: back to phase 0 (from
 * phase 12) or 2, phase 0 with message 1 on no card, else phase 10 with
 * message 11.
 */
s32 SaveSlotPhaseWriteSaveFile(SaveSlotSelectState *arg0, PadSlot *pad, f32 dt) {
    s32 getCardWorkerResult;
    u8 prevPhase2;

    if (arg0->subStep == 0) {
        arg0->flags = arg0->flags & ~0x26;
        arg0->prevMessageKind = 0;
        if (arg0->deleteMode != 0) {
            arg0->messageKind = 0x13;
        } else {
            arg0->messageKind = 0x10;
        }
        PrepareSaveCardFile(arg0);
        g_resetHandled = TRUE;
        SubmitCardWriteByNameJob(0, &arg0->cardStat, &arg0->cardFile);
        arg0->subStep = 1;
    }
    getCardWorkerResult = GetCardWorkerResult();
    switch (getCardWorkerResult) {
    case 0:
        arg0->messageKind = 0;
        g_resetHandled = FALSE;
        prevPhase2 = arg0->prevPhase;
        return (prevPhase2 == 0xC) ? 0 : 2;
    case -3:
        g_resetHandled = FALSE;
        arg0->messageKind = 1;
        return 0;
    default:
        arg0->messageKind = 0xB;
        g_resetHandled = FALSE;
        return 0xA;
    case -1:
        return -1;
    }
}

/**
 * @note Address: 0x8009B638
 * @note Size: 0x274
 *
 * Save slot select phase 12: asks (message 12) whether to erase the slot
 * under the cursor; yes clears its used bit and KD magic and goes to
 * phase 13 to write the file, no (or a missing card) to phase 0.
 */
s32 SaveSlotPhaseConfirmErase(SaveSlotSelectState *arg0, PadSlot *pad, f32 dt) {
    s32 popupAnswer;
    s32 sectorSize;
    s32 memSize;
    s32 probeResult;
    s32 result;
    s32 cardState;
    s32 cursor2;
    WidgetRecord *widget;
    WidgetRecord *widget2;
    s32 widgetFlags;

    if (arg0->subStep == 0) {
        ClearWidgetRecordText(arg0->widget);
        SetWidgetRecordText(arg0->widget, g_saveMessageTexts[GetLanguage()][11]);
        widget = arg0->widget;
        widgetFlags = widget->flags & ~4;
        widget->flags = (u16) widgetFlags;
        arg0->prevMessageKind = 0;
        arg0->messageKind = 0;
        arg0->flags = arg0->flags & ~0xE;
        arg0->flags = arg0->flags | 0x30;
        arg0->popup = OpenMemoryCardConfirmPopup(0x1B3, 0x154, 1);
        arg0->unk6F = 1;
        arg0->subStep = 1U;
    }
    result = -1;
    probeResult = CARDProbeEx(0, &memSize, &sectorSize);
    switch (probeResult) {
    case -1:
        cardState = 0;
        break;
    case -128:
    case -3:
        cardState = 3;
        break;
    case -2:
        cardState = 2;
        break;
    case 0:
        cardState = 1;
        arg0->cardMemSize[0] = memSize;
        arg0->cardSectorSize[0] = sectorSize;
        break;
    default:
        cardState = 0;
        break;
    }
    if ((cardState != 1) && (cardState != 0)) {
        result = 0;
    }
    if ((result == -1) && (GetPadTriggerPopupResult(arg0->popup, &popupAnswer) != 0)) {
        if (popupAnswer == 0) {
            cursor2 = arg0->cursor;
            result = 0xD;
            g_saveDataBuffer.usedSlotMask = g_saveDataBuffer.usedSlotMask & ~(1 << cursor2);
            g_saveDataBuffer.slots[cursor2].kdMagic = 0;
        } else {
            result = 0;
        }
    }
    if (result != -1) {
        widget2 = arg0->widget;
        widget2->flags = widget2->flags | 4;
        ReleasePadTriggerPopupRecord(arg0->popup);
        arg0->popup = NULL;
    }
    return result;
}

/**
 * @note Address: 0x8009B8AC
 * @note Size: 0x18
 *
 * Save slot select phase 10: waits for A or B, then returns phase 0.
 */
s32 SaveSlotPhaseWaitForButton(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    return -(((pad->trg & (PAD_BUTTON_A | PAD_BUTTON_B)) == 0) & 1);
}

/**
 * @note Address: 0x8009B8C4
 * @note Size: 0x3BC
 * @note Match: 100.00% (fuzzy)
 *
 * Save slot select phase 8: asks whether to delete the card's
 * "RibbitKing" save file. Step 0 finds the file (phase 0 if it's gone),
 * shows message 3 and opens the yes/no popup. Step 1 watches the card
 * (a missing or broken card returns phase 0) and, once answered, either
 * goes on to delete it (step 2) or starts a new save file in memory:
 * phase 7 with message 6 (no card space config), 7 (not enough free
 * pages for the file) or none. Step 2 submits the delete job; step 3
 * waits for it: phase 0 when done or failed, phase 10 with message 13
 * on error -5.
 *
 * NonMatching: register numbering only (the widget pointer and the loop
 * index).
 */
s32 SaveSlotPhaseConfirmDeleteFile(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    s32 answer;
    s32 i;
    s32 result;
    s32 cardStatus;

    result = -1;
    switch ((s32) state->subStep) {
    case 0:
        for (i = 0; i < (s32) state->recordCount; i++) {
            if (strcmp(state->records[i].stat.fileName, "RibbitKing") == 0) {
                break;
            }
        }
        if (i >= (s32) state->recordCount) {
            return 0;
        }
        ClearWidgetRecordText(state->widget);
        SetWidgetRecordText(state->widget, g_saveMessageTexts[GetLanguage()][2]);
        state->widget->flags = (u16) (state->widget->flags & ~4);
        state->prevMessageKind = 0;
        state->messageKind = 0;
        state->flags = state->flags & ~7;
        state->popup = OpenMemoryCardConfirmPopup(0x1B3, 0x154, 1);
        state->subStep = 1;
        break;
    case 1:
        cardStatus = ClassifyCardProbe(state, 0);
        if (cardStatus >= 2 || cardStatus < 0) {
            result = 0;
        }
        if (result == -1 && GetPadTriggerPopupResult(state->popup, &answer) != 0) {
            if (answer == 0) {
                state->subStep = state->subStep + 1;
            } else {
                u32 length = state->foundFileLength;
                u32 pages;
                u32 pagesLeft;

                result = 7;
                state->newSaveFile = 1;
                pages = (length + 0x1FFF) >> 13;
                pagesLeft = 4 - pages;
                state->savedSlotCount = 0;
                if (GetConfigField0x38() >= 1) {
                    if (GetConfigFieldRatio0x34Over0x3C() >= pagesLeft) {
                        state->messageKind = 0;
                    } else {
                        state->messageKind = 7;
                    }
                } else {
                    state->messageKind = 6;
                }
            }
        }
        if (result != -1 || state->subStep != 1) {
            state->widget->flags = state->widget->flags | 4;
            ReleasePadTriggerPopupRecord(state->popup);
            state->popup = NULL;
        }
        break;
    case 2:
        for (i = 0; i < (s32) state->recordCount; i++) {
            if (strcmp(state->records[i].stat.fileName, "RibbitKing") == 0) {
                break;
            }
        }
        if (i >= (s32) state->recordCount) {
            result = 0;
        } else {
            SubmitCardDeleteJob(0, state->records[i].fileNo);
            state->subStep = state->subStep + 1;
        }
        break;
    case 3:
        switch (GetCardWorkerResult()) {
        case -1:
            break;
        case 0:
            state->messageKind = 0;
        default:
            result = 0;
            break;
        case -5:
            result = 0xA;
            state->messageKind = 0xD;
            break;
        }
        break;
    }
    return result;
}

/**
 * @note Address: 0x8009BC80
 * @note Size: 0x2E4
 *
 * Save slot select phase 9: asks (message 2) whether to format the card;
 * yes formats it (message 8) and returns phase 0, or phase 10 with
 * message 14 on failure; no goes to phase 7 with flag 0x20000.
 */
s32 SaveSlotPhaseConfirmFormat(SaveSlotSelectState *arg0, PadSlot *pad, f32 dt) {
    s32 popupAnswer;
    s32 sectorSize;
    s32 memSize;
    s32 probeResult;
    s32 getCardWorkerResult;
    s32 result;
    s32 cardState;
    s32 widgetFlags;
    u8 subStep2;
    WidgetRecord *widget;
    WidgetRecord *widget2;

    result = -1;
    subStep2 = arg0->subStep;
    switch ((s32) subStep2) {
    case 0:
        ClearWidgetRecordText(arg0->widget);
        SetWidgetRecordText(arg0->widget, g_saveMessageTexts[GetLanguage()][1]);
        widget2 = arg0->widget;
        widgetFlags = widget2->flags & ~4;
        widget2->flags = (u16) widgetFlags;
        arg0->prevMessageKind = 0;
        arg0->messageKind = 0;
        arg0->flags = arg0->flags & ~7;
        arg0->popup = OpenMemoryCardConfirmPopup(0x1B3, 0x154, 1);
        arg0->subStep = 1;
        break;
    case 1:
        probeResult = CARDProbeEx(0, &memSize, &sectorSize);
        switch (probeResult) {
        case -1:
            cardState = 0;
            break;
        case -128:
        case -3:
            cardState = 3;
            break;
        case -2:
            cardState = 2;
            break;
        case 0:
            cardState = 1;
            arg0->cardMemSize[0] = memSize;
            arg0->cardSectorSize[0] = sectorSize;
            break;
        default:
            cardState = 0;
            break;
        }
        if ((cardState >= 2) || (cardState < 0)) {
            result = 0;
        }
        if ((result == -1) && (GetPadTriggerPopupResult(arg0->popup, &popupAnswer) != 0)) {
            if (popupAnswer == 0) {
                arg0->subStep = arg0->subStep + 1;
            } else {
                result = 7;
                arg0->flags = arg0->flags | 0x20000;
            }
        }
        if ((result != -1) || (arg0->subStep != 1)) {
            widget = arg0->widget;
            widget->flags = widget->flags | 4;
            ReleasePadTriggerPopupRecord(arg0->popup);
            arg0->popup = NULL;
        }
        break;
    case 2:
        SubmitCardFormatJob(0);
        arg0->messageKind = 8;
        arg0->subStep = arg0->subStep + 1;
        break;
    case 3:
        getCardWorkerResult = GetCardWorkerResult();
        switch (getCardWorkerResult) {
        case -1:
            break;
        case 0:
        case -3:
            result = 0;
            arg0->messageKind = 0;
            break;
        default:
            result = 0xA;
            arg0->messageKind = 0xE;
            break;
        }
        break;
    }
    return result;
}

/**
 * @note Address: 0x8009BF64
 * @note Size: 0x240
 *
 * Save slot select phase 15: asks (message 9) whether to go on; yes goes
 * to phase 2, no - or a card that changed - to phase 0.
 */
s32 SaveSlotPhaseConfirmContinue(SaveSlotSelectState *arg0, PadSlot *pad, f32 dt) {
    s32 popupAnswer;
    s32 sectorSize;
    s32 memSize;
    s32 probeResult;
    s32 result;
    s32 cardState;
    s32 widgetFlags;
    WidgetRecord *widget2;
    WidgetRecord *widget3;

    result = -1;
    if (arg0->subStep == 0) {
        ClearWidgetRecordText(arg0->widget);
        SetWidgetRecordText(arg0->widget, g_saveMessageTexts[GetLanguage()][8]);
        widget3 = arg0->widget;
        widgetFlags = widget3->flags & ~4;
        widget3->flags = (u16) widgetFlags;
        arg0->prevMessageKind = 0;
        arg0->messageKind = 0;
        arg0->flags = arg0->flags & ~7;
        arg0->popup = OpenMemoryCardConfirmPopup(0x1B3, 0x154, 1);
        arg0->subStep = 1;
    }
    probeResult = CARDProbeEx(0, &memSize, &sectorSize);
    switch (probeResult) {
    case -1:
        cardState = 0;
        break;
    case -128:
    case -3:
        cardState = 3;
        break;
    case -2:
        cardState = 2;
        break;
    case 0:
        cardState = 1;
        arg0->cardMemSize[0] = memSize;
        arg0->cardSectorSize[0] = sectorSize;
        break;
    default:
        cardState = 0;
        break;
    }
    if ((cardState != 0) && (arg0->cardStatus != cardState)) {
        result = 0;
    }
    if ((result == -1) && (GetPadTriggerPopupResult(arg0->popup, &popupAnswer) != 0)) {
        if (popupAnswer == 0) {
            result = 2;
        } else {
            result = 0;
        }
    }
    if (result != -1) {
        widget2 = arg0->widget;
        widget2->flags = widget2->flags | 4;
        ReleasePadTriggerPopupRecord(arg0->popup);
        arg0->popup = NULL;
    }
    return result;
}

/**
 * @note Address: 0x8009C1A4
 * @note Size: 0x268
 *
 * Save slot select phase 14: asks "Do you want to save your game data on the Memory Card?" (message 10) with a yes/no popup (no
 * default) while watching the card - no card sets message 1 and, like a
 * wrong device, returns phase 0. Once answered: no goes to phase 13, yes
 * to phase 15 with any of flags 0x1F0000 set, else phase 2.
 */
s32 SaveSlotPhaseConfirmSave(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    s32 answer;
    s32 result;

    result = -1;
    if (state->subStep == 0) {
        ClearWidgetRecordText(state->widget);
        SetWidgetRecordText(state->widget, g_saveMessageTexts[GetLanguage()][9]);
        state->widget->flags = (u16) (state->widget->flags & ~4);
        state->prevMessageKind = 0;
        state->messageKind = 0;
        state->flags = state->flags & ~7;
        state->popup = OpenMemoryCardConfirmPopup(0x1B3, 0x154, 0);
        state->subStep = 1;
    }
    switch (ClassifyCardProbe(state, 0)) {
    case 3:
        state->messageKind = 1;
        /* fallthrough */
    default:
    case 2:
        result = 0;
        break;
    case 0:
    case 1:
        break;
    }
    if (result == -1 && GetPadTriggerPopupResult(state->popup, &answer) != 0) {
        if (answer == 0) {
            result = 0xD;
        } else if (state->flags & 0x1F0000) {
            result = 0xF;
        } else {
            result = 2;
        }
    }
    if (result != -1) {
        state->widget->flags = state->widget->flags | 4;
        ReleasePadTriggerPopupRecord(state->popup);
        state->popup = NULL;
    }
    return result;
}

/**
 * @note Address: 0x8009C40C
 * @note Size: 0x80
 * @note Match: 100.00% (fuzzy)
 *
 * Shows save-screen message `code` (1-based) in the state's widget right
 * away. Called by several `g_saveScreenStateHandlers` entries
 * (game/RunSaveConfirmPopup.c, game/SaveScreenPhase8.c, game/SaveScreenPhase14.c,
 * game/SaveScreenPhase9.c) with codes 2/0x11/0xF/3. It is the same lookup
 * UpdateSaveScreenState makes when `messageKind` changes, done directly:
 * it clears `messageKind`/`prevMessageKind` so nothing stays pending.
 * Retail re-reads `state->widget` at each use.
 *
 * The `GetLanguage` call goes straight into the table subscript; storing it
 * in a local first gives an `add+lwz -4` shape instead of retail's
 * `subi+lwzx`.
 */
void ShowSaveScreenMessage(SaveSlotSelectState *state, s32 code) {
    char **messages;

    ClearWidgetRecordText(state->widget);
    messages = g_saveMessageTexts[GetLanguage()];
    SetWidgetRecordText(state->widget, messages[code - 1]);
    state->widget->flags &= ~4;
    state->prevMessageKind = 0;
    state->messageKind = 0;
}

/**
 * @note Address: 0x8009C48C
 * @note Size: 0x4D4
 *
 * Save slot select phase 7: picks a save slot with the cursor and points
 * g_currentSaveSlot at it.
 */
s32 SaveSlotPhasePickSlot(SaveSlotSelectState *arg0, PadSlot *pad, f32 dt) {
    s32 sectorSize;
    s32 memSize;
    s16 messageKind2;
    s32 probeResult;
    s32 trg2;
    s32 result;
    s32 trg3;
    s32 cardState;
    s64 now;
    u8 newSaveFile2;

    if (arg0->subStep == 0) {
        messageKind2 = arg0->messageKind;
        switch (messageKind2) {
        case 4:
            arg0->flags = arg0->flags | 0x10000;
            arg0->newSaveFile = 1U;
            break;
        case 1:
            arg0->newSaveFile = 1U;
            arg0->cardStatus = 3U;
            break;
        case 5:
            arg0->flags = arg0->flags | 0x40000;
            arg0->cardStatus = 2U;
            arg0->newSaveFile = 1U;
            break;
        case 6:
            arg0->flags = arg0->flags | 0x80000;
            arg0->cardStatus = 1U;
            break;
        case 7:
            arg0->flags = arg0->flags | 0x100000;
            arg0->cardStatus = 1U;
            break;
        }
        arg0->flags = arg0->flags | 0xB;
        if ((arg0->newSaveFile == 0) && (arg0->savedSlotCount != 0)) {
            arg0->flags = arg0->flags | 4;
        }
        arg0->subStep = arg0->subStep + 1;
    }
    trg3 = pad->trg;
    result = 0;
    if (trg3 & 0x400001) {
        result = -1;
    }
    if (trg3 & 0x800002) {
        result = 1;
    }
    if (result != 0) {
        result += arg0->cursor;
        if (result < 0) {
            result = 3;
        } else if (result > 3) {
            result = 0;
        }
        arg0->cursor = (u8) result;
        PlayUISound(0x177);
    }
    probeResult = CARDProbeEx(0, &memSize, &sectorSize);
    switch (probeResult) {
    case -1:
        cardState = 0;
        break;
    case -128:
    case -3:
        cardState = 3;
        break;
    case -2:
        cardState = 2;
        break;
    case 0:
        cardState = 1;
        arg0->cardMemSize[0] = memSize;
        arg0->cardSectorSize[0] = sectorSize;
        break;
    default:
        cardState = 0;
        break;
    }
    if ((cardState != 0) && ((s32) arg0->cardStatus != cardState)) {
        return 0;
    }
    if (pad->held & 0x400) {
        arg0->showHelpOverlay = 1;
        return -1;
    }
    arg0->showHelpOverlay = 0;
    trg2 = pad->trg;
    if (trg2 & 0x200) {
        return 3;
    }
    if (trg2 & 0x100) {
        s32 cursor2;

        cursor2 = arg0->cursor;
        g_currentSaveSlot = &g_saveDataBuffer.slots[cursor2];
        if (arg0->cardStatus != 1) {
            arg0->newSaveFile = 1U;
        }
        if (arg0->deleteMode != 0) {
            if ((arg0->newSaveFile == 0) && (g_saveDataBuffer.usedSlotMask & (1 << arg0->cursor))) {
                PlayUISound(0x179);
                return 0xC;
            }
            PlayUISound(0x17C);
            return -1;
        }
        if (arg0->newSaveFile != 0) {
            memset(&g_saveDataBuffer, 0, sizeof(SaveDataBuffer));
            now = OSGetTime() / OS_TIMER_CLOCK;
            g_saveDataBuffer.createdTime = now;
            g_saveDataBuffer.saveId = MTRandom();
        }
        if (!(g_saveDataBuffer.usedSlotMask & (1 << cursor2))) {
            memset(g_currentSaveSlot, 0, sizeof(*g_currentSaveSlot));
            g_currentSaveSlot->leadFrog = 0;
            g_currentSaveSlot->partyFrogs[0] = 1;
            g_currentSaveSlot->kdMagic = 0x4B44;
            g_currentSaveSlot->version = 0x104;
            g_currentSaveSlot->money = 0x7D0;
            g_currentSaveSlot->rivalsBeatenMask = 3;
            g_currentSaveSlot->flags = g_gameSettings.soundModeOffset;
            g_currentSaveSlot->bgmVolume = g_gameSettings.bgmVolume;
            g_currentSaveSlot->seVolume = g_gameSettings.seVolume;
            g_currentSaveSlot->controllerType = g_gameSettings.controllerType;
            g_currentSaveSlot->playSeconds = 0;
            arg0->unk6E = 1;
        } else {
            arg0->newSaveFile = 0U;
        }
        PlayUISound(0x179);
        if (OSGetSoundMode() != 0U) {
            g_currentSaveSlot->flags = g_currentSaveSlot->flags | 1;
        } else {
            g_currentSaveSlot->flags = g_currentSaveSlot->flags & ~1;
        }
        g_saveDataBuffer.usedSlotMask = g_saveDataBuffer.usedSlotMask | (1 << cursor2);
        g_saveDataBuffer.selectedSlot = cursor2;
        g_saveDataBuffer.language = g_gameSettings.language;
        g_playTimeSaveSlot = g_currentSaveSlot;
        newSaveFile2 = arg0->newSaveFile;
        if ((newSaveFile2 == 0) && (arg0->cardStatus == 1)) {
            g_saveDataBuffer.isNewFile = 0U;
            return 2;
        }
        g_saveDataBuffer.isNewFile = newSaveFile2;
        if ((arg0->flags & 0x1F0000) || (arg0->cardStatus != 1)) {
            return 0xF;
        }
        return 0xE;
    }
    return -1;
}

/**
 * @note Address: 0x8009C960
 * @note Size: 0x388
 *
 * Save slot select phase 6: reads the "RibbitKing" save file (by name if
 * the card scan didn't list it). A file of the right length whose CRC
 * checks out is copied into g_saveDataBuffer, and slots whose used bit is
 * clear lose their KD magic; then phase 7 with a message about the free
 * space. A bad file goes to phase 8 (message 3), a missing one starts a new
 * save file in phase 7, and card errors go to phases 9, 7 or 0.
 *
 * NonMatching: register numbering only.
 */
s32 SaveSlotPhaseReadSaveFile(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    s32 i;
    s32 j;
    u8 *data;

    if (state->subStep == 0) {
        for (i = 0; i < (s32) state->recordCount; i++) {
            if (strcmp(state->records[i].stat.fileName, "RibbitKing") == 0) {
                break;
            }
        }
        if (i >= (s32) state->recordCount) {
            memset(&state->cardStat, 0, sizeof(CARDStat));
            strcpy(state->cardStat.fileName, "RibbitKing");
            state->cardStat.length = state->fileLength;
            SubmitCardReadByNameJob(0, &state->cardStat, &state->cardFile);
        } else {
            SubmitCardReadByIdJob(0, state->records[i].fileNo, &state->cardFile);
        }
        state->subStep = 1;
    }
    switch (GetCardWorkerResult()) {
    case 0:
        state->foundFileLength = GetConfigField0x44();
        if ((state->foundFileLength == state->fileLength)
            && (Crc32(state->crcTable, 0, (data = state->cardFile.saveData) + 4, 0x414) == *(u32 *) data)) {
            memcpy(&g_saveDataBuffer, data, sizeof(SaveDataBuffer));
            state->savedSlotCount = 0;
            for (j = 0; j < 4; j++) {
                if (g_saveDataBuffer.slots[j].kdMagic == 0x4B44) {
                    if (g_saveDataBuffer.usedSlotMask & (1 << j)) {
                        state->savedSlotCount = (u8) (state->savedSlotCount + 1);
                    } else {
                        g_saveDataBuffer.slots[j].kdMagic = 0;
                    }
                }
            }
            state->newSaveFile = 0;
            if (GetConfigField0x38() >= 1) {
                if ((s32) GetConfigFieldRatio0x34Over0x3C() >= 2) {
                    state->messageKind = 0;
                    return 7;
                }
                state->messageKind = 7;
                return 7;
            }
            state->messageKind = 6;
            return 7;
        }
        state->messageKind = 3;
        return 8;
    case -4:
    case -10:
        state->newSaveFile = 1;
        if (GetConfigField0x38() >= 2) {
            if ((s32) GetConfigFieldRatio0x34Over0x3C() >= 4) {
                state->messageKind = 0;
            } else {
                state->messageKind = 7;
            }
        } else {
            state->messageKind = 6;
        }
        return 7;
    case -6:
    case -13:
        state->messageKind = 2;
        return 9;
    case -3:
        state->messageKind = 1;
    default:
        return 0;
    case -2:
        state->messageKind = 5;
        return 7;
    case -5:
    case -128:
        state->messageKind = 4;
        return 7;
    case -1:
        return -1;
    }
}

/**
 * @note Address: 0x8009CCE8
 * @note Size: 0xE4
 *
 * Save slot select phase 5: scans the card's files; with files goes to
 * phase 6, else to phase 7 with a message about the free space.
 */
s32 SaveSlotPhaseScanCard(SaveSlotSelectState *arg0, PadSlot *pad, f32 dt) {
    s32 getCardWorkerResult;
    s32 getConfigField0x64;

    if (arg0->subStep == 0) {
        SubmitCardScanRecordsJob(0, arg0->records);
        arg0->subStep = 1;
    }
    getCardWorkerResult = GetCardWorkerResult();
    switch (getCardWorkerResult) {
    case -3:
        arg0->messageKind = 1;
    default:
        return 0;
    case 0:
        getConfigField0x64 = GetConfigField0x64();
        if (getConfigField0x64 > 0) {
            arg0->recordCount = getConfigField0x64;
            return 6;
        }
        if (GetConfigField0x38() >= 2) {
            if (GetConfigFieldRatio0x34Over0x3C() >= 4) {
                arg0->messageKind = 0;
                return 7;
            }
            arg0->messageKind = 7;
            return 7;
        }
        arg0->messageKind = 6;
        return 7;
    case -1:
        return -1;
    }
}

/**
 * @note Address: 0x8009CDCC
 * @note Size: 0x110
 *
 * Save slot select phase 4: mounts the memory card; phase 5 when mounted,
 * else a message and phase 0, 7 or 9.
 */
s32 SaveSlotPhaseMountCard(SaveSlotSelectState *arg0, PadSlot *pad, f32 dt) {
    s32 getCardWorkerResult;

    if (arg0->subStep == 0) {
        SubmitCardMountJob(0, arg0->workArea);
        arg0->subStep = 1;
    }
    getCardWorkerResult = GetCardWorkerResult();
    switch (getCardWorkerResult) {
    case 0:
        arg0->messageKind = 0;
        arg0->cardMounted = 1;
        return 5;
    case -6:
        arg0->messageKind = 2;
        return 9;
    case -13:
        arg0->messageKind = 2;
        return 9;
    case -3:
        arg0->messageKind = 1;
    default:
        return 0;
    case -2:
        arg0->messageKind = 5;
        return 7;
    case -5:
    case -128:
        arg0->messageKind = 4;
        return 7;
    case -1:
        return -1;
    }
}

/**
 * @note Address: 0x8009CEDC
 * @note Size: 0x188
 * @note Match: 100.00% (fuzzy)
 *
 * Phases 2 and 3 of the save slot picker (g_saveSlotSelectPhaseHandlers): fades to black,
 * unmounts the Memory Card (or just stops the card worker thread if none is
 * mounted), and once the fade has finished and the worker is idle requests
 * the next game state - GAME_STATE_HOLE_PREVIEW from phase 2, back to
 * GAME_STATE_FRONT_END from phase 3 (ProbeSaveSlotSelectCard's B-button
 * exit). The save picker's counterpart of WaitAndFadeSaveScreenTransition.
 */
s32 WaitAndFadeSaveSlotSelectTransition(SaveSlotSelectState *state, PadSlot *pad, f32 elapsedSeconds) {
    s32 nextState;

    if (state->subStep == 0) {
        AlignedColor4f colorStart;
        AlignedColor4f colorEnd;

        colorStart.c = kSaveSlotSelectFadeOutColorStart;
        colorEnd.c = kSaveSlotSelectFadeOutColorEnd;

        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 2, &colorStart.c, &colorEnd.c, 1.0f, 0.1f);
        SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);

        if (state->cardMounted != 0) {
            SubmitCardUnmountJob(0);
        } else {
            StopCardWorkerThread(0);
        }

        state->subStep = 1;
    }

    if (state->cardMounted != 0) {
        if (GetCardWorkerResult() == 0) {
            state->cardMounted = 0;
            StopCardWorkerThread(0);
        } else {
            return -1;
        }
    }

    if (g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration && GetCardWorkerResult() == 0) {
        g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
        if (state->phase == 2) {
            nextState = GAME_STATE_HOLE_PREVIEW;
        } else {
            nextState = GAME_STATE_FRONT_END;
        }
        g_nextGameStateIndex = nextState;
    }

    return -1;
}

/**
 * @note Address: 0x8009D064
 * @note Size: 0x1D4
 * @note Match: 100.00% (fuzzy)
 *
 * Phase 1 of the save slot picker (g_saveSlotSelectPhaseHandlers): moves the slot cursor
 * (wrapping over the 4 slots), leaves through phase 3 on B, and otherwise
 * probes channel 0's Memory Card. When its classification (`cardStatus`)
 * changes, a ready card goes on to
 * phase 4 (mount the card, SaveSlotPhaseMountCard) and a missing card or a wrong
 * device to phase 7 with the matching message.
 */
s32 ProbeSaveSlotSelectCard(SaveSlotSelectState *state, PadSlot *pad, f32 elapsedSeconds) {
    s32 nextPhase = -1;
    s32 step;
    s32 status;

    if (state->subStep == 0) {
        state->recordCount = 0;
        state->unk69 = 0;
        state->cardStatus = 0;
        g_saveDataBuffer.slots[3].kdMagic = 0;
        g_saveDataBuffer.slots[2].kdMagic = 0;
        g_saveDataBuffer.slots[1].kdMagic = 0;
        g_saveDataBuffer.slots[0].kdMagic = 0;
        state->subStep = 1;
    }

    {
        u32 trg = pad->trg;

        step = 0;
        if (trg & (PAD_SYNTH_STICK_LEFT | PAD_BUTTON_LEFT)) {
            step = -1;
        }
        if (trg & (PAD_SYNTH_STICK_RIGHT | PAD_BUTTON_RIGHT)) {
            step = 1;
        }
    }
    if (step != 0) {
        step += state->cursor;
        if (step < 0) {
            step = 3;
        } else if (step > 3) {
            step = 0;
        }
        state->cursor = step;
        PlayUISound(0x177);
    }

    if (pad->trg & PAD_BUTTON_B) {
        PlayUISound(0x17B);
        return 3;
    }

    status = ClassifyCardProbe(state, 0);
    if (state->cardStatus != status) {
        state->cardStatus = status;
        switch (status) {
        case 1:
            nextPhase = 4;
            state->messageKind = 0;
            break;
        case 3:
            nextPhase = 7;
            state->messageKind = 1;
            break;
        case 2:
            nextPhase = 7;
            state->messageKind = 5;
            break;
        }
    }

    return nextPhase;
}

 /* 0.1f */

/**
 * @note Address: 0x8009D238
 * @note Size: 0xFC
 * @note Match: 100% (fuzzy)
 *
 * First-time init (`subStep` guard byte): masks `flags` with 0xFFF0FFC0,
 * resets the card/slot bookkeeping bytes and `foundFileLength`, zeros a s16
 * +0x18 field inside each of g_saveDataBuffer's 4
 * save-slot records (+0x18/+0x118/+0x218/+0x318), and calls
 * SubmitCardUnmountJob(0) if `cardMounted` is set. Afterward, if it is still set,
 * reads GetCardWorkerResult and either clears `cardMounted` (result in [-1,1)) or
 * calls SubmitCardUnmountJob(0) again (result outside that range, or == -3) -
 * result == -1 does neither. Returns -1 if `cardMounted` is set, else 1.
 * Phase 0.
 */
s32 SaveSlotPhaseInit(SaveSlotSelectState *arg0, PadSlot *pad, f32 dt) {
    s32 getCardWorkerResult;
    s32 nextPhase;

    if (arg0->subStep == 0) {
        arg0->flags &= 0xFFF0FFC0;
        arg0->recordCount = 0;
        arg0->unk69 = 0;
        arg0->cardStatus = 0;
        g_saveDataBuffer.slots[3].kdMagic = 0;
        g_saveDataBuffer.slots[2].kdMagic = 0;
        g_saveDataBuffer.slots[1].kdMagic = 0;
        g_saveDataBuffer.slots[0].kdMagic = 0;
        arg0->cursor = 0;
        arg0->newSaveFile = 1;
        arg0->unk6E = 1;
        arg0->savedSlotCount = 0;
        arg0->foundFileLength = 0;
        if (arg0->cardMounted != 0) {
            SubmitCardUnmountJob(0);
        }
        arg0->subStep = 1;
    }
    if (arg0->cardMounted != 0) {
        getCardWorkerResult = GetCardWorkerResult();
        if (getCardWorkerResult != -1) {
            if (getCardWorkerResult < -1) {
                if (getCardWorkerResult == -3) {
                    goto block_10;
                }
                goto block_11;
            }
            if (getCardWorkerResult < 1) {
block_10:
                arg0->cardMounted = 0;
            } else {
block_11:
                SubmitCardUnmountJob(0);
            }
        }
    }
    nextPhase = 1;
    if (arg0->cardMounted != 0) {
        nextPhase = -1;
    }
    return nextPhase;
}

/**
 * @note Address: 0x8009D334
 * @note Size: 0xB0
 * @note Match: 100.00% (fuzzy)
 *
 * The out-of-line copy of ClassifyCardProbe. Written out rather than as a
 * call to the inline, which puts memSize and sectorSize in the opposite
 * stack slots.
 */
s32 ProbeCardStatus(SaveSlotSelectState *state, s32 channel) {
    s32 memSize;
    s32 sectorSize;

    switch (CARDProbeEx(channel, &memSize, &sectorSize)) {
    case CARD_RESULT_BUSY:
        return 0;
    case CARD_RESULT_FATAL_ERROR:
    case CARD_RESULT_NOCARD:
        return 3;
    case CARD_RESULT_WRONGDEVICE:
        return 2;
    case CARD_RESULT_READY:
        state->cardMemSize[channel] = memSize;
        state->cardSectorSize[channel] = sectorSize;
        return 1;
    default:
        return 0;
    }
}

/**
 * @note Address: 0x8009D3E4
 * @note Size: 0x368
 * @note Match: 99.91% (fuzzy)
 *
 * Per-frame update of the save slot select state. Advances `pulsePhase` by
 * the elapsed time (wrapping at 12*pi), then runs one step per elapsed
 * frame: advances `bgScrollPhase` (wrapping at 0x780), re-polls the pad on
 * every step but the first, runs the phase handler
 * (g_saveSlotSelectPhaseHandlers) and moves to the phase it returns,
 * refreshes the message widget when `messageKind` changes (hidden for 0),
 * opens or closes the help popup (kind 1, or 2 in delete mode), re-rolls
 * the two decorative random timers when they run out, and advances the
 * widgets, popups and both fades. Then draws the screen, the widgets,
 * popups and fades, and finishes the frame.
 *
 * NonMatching: register numbering only.
 */
void UpdateSaveSlotSelectState(s32 elapsedFrames) {
    SaveSlotSelectPhaseHandler *handlers;
    s32 i;
    SaveSlotSelectState *item = g_saveSlotSelectState;

    item->pulsePhase += (f32) elapsedFrames * (1.0f / 30.0f);
    if (item->pulsePhase > (12.0f * PI_F)) {
        item->pulsePhase -= (12.0f * PI_F);
    }

    handlers = g_saveSlotSelectPhaseHandlers;

    for (i = 0; i < elapsedFrames; i++) {
        s32 result;
        u8 phase;

        {
            u32 newPhase = item->bgScrollPhase + 1U;

            item->bgScrollPhase = newPhase;
            if (newPhase >= 0x780U) {
                item->bgScrollPhase = 0U;
            }
        }

        if (i > 0) {
            g_padStatus = UpdatePadSystem(0);
        }

        phase = item->phase;
        result = handlers[phase](item, g_padStatus, 1.0f / 30.0f);
        if (result >= 0 && result != item->phase) {
            item->prevPhase = item->phase;
            item->phase = (u8) result;
            item->subStep = 0;
            item->showHelpOverlay = 0;
        }

        if (item->messageKind != item->prevMessageKind) {
            ClearWidgetRecordText(item->widget);
            if (item->messageKind > 0) {
                SetWidgetRecordText(item->widget, g_saveMessageTexts[GetLanguage()][item->messageKind - 1]);
                item->widget->flags &= ~4;
            } else {
                item->widget->flags |= 4;
            }
            item->prevMessageKind = (u8) item->messageKind;
        }

        if (item->showHelpOverlay != 0) {
            if (item->helpPopup == NULL) {
                s32 kind = (item->deleteMode == 0) ? 1 : 2;

                item->helpPopup = SetupHelpPopupWidget(kind, -1, GetResourceSlot(9));
            }
        } else if (item->helpPopup != NULL) {
            ReleasePadTriggerPopupRecord(item->helpPopup);
            item->helpPopup = NULL;
        }

        if (item->randTimerA == 0) {
            s32 roll = MTRandomSmall();
            s32 phaseRoll;

            item->randTimerA = (u16) (roll % 240 + 0xB4);
            phaseRoll = MTRandomSmall();
            item->randPhaseA = (s8) (phaseRoll % 3);
        } else {
            item->randTimerA -= 1;
        }

        if (item->randTimerB == 0) {
            s32 roll = MTRandomSmall();
            s32 phaseRoll;

            item->randTimerB = (u16) (roll % 240 + 0xB4);
            phaseRoll = MTRandomSmall();
            item->randPhaseB = (s8) (phaseRoll & 1);
        } else {
            item->randTimerB -= 1;
        }

        UpdateActiveWidgetRecords(g_padStatus->trg, 1.0f / 30.0f);
        UpdateActivePadTriggerPopupRecords((s32) g_padStatus->trg, 1.0f / 30.0f);

        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            AdvanceScreenFadeOverlay(&g_screenFadeOverlay, 1.0f / 30.0f);
        }
        if (g_fadeState.phase != 0) {
            UpdateFadeState(&g_fadeState, 1.0f / 30.0f);
        }
    }

    ResetRenderState();
    SetTextRenderState();
    DrawSaveSlotSelectScreen(item);
    DrawActiveWidgetRecords();
    DrawActivePadTriggerPopupRecords();
    if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
        DrawScreenFadeOverlay(&g_screenFadeOverlay);
    }
    if (g_fadeState.phase != 0) {
        DrawFadeState(&g_fadeState);
    }
    RestoreRenderState();
    FinishFrameCopy();
    if (item->movie != NULL) {
        MovieDrawDone(item->movie);
    }
}

/**
 * @note Address: 0x8009D74C
 * @note Size: 0x118
 *
 * Exit for the save-slot select state. Leaving for the front end (state 0)
 * silences the ambient channel; otherwise, if the chosen slot has a BGM
 * volume, applies its sound settings and copies them into g_gameSettings.
 * Then frees the state's widget, help popup, movie and DVD asset list, the
 * shared widget/popup records, and the state block itself.
 */
void ExitSaveSlotSelectState(void) {
    if (g_nextGameStateIndex == 0) {
        SetAmbientSoundChannel(0, 0);
    } else if (g_currentSaveSlot->bgmVolume != 0) {
        ForwardOneArgToSetSoundModeByte((g_currentSaveSlot->flags & 1) ^ 1);
        SetBgmVolume(g_currentSaveSlot->bgmVolume);
        SetSeVolume(g_currentSaveSlot->seVolume);
        SetAmbientSoundChannel(0, 3);
        g_gameSettings.soundModeOffset = g_currentSaveSlot->flags;
        g_gameSettings.bgmVolume = g_currentSaveSlot->bgmVolume;
        g_gameSettings.seVolume = g_currentSaveSlot->seVolume;
        g_gameSettings.controllerType = g_currentSaveSlot->controllerType;
    }

    if (g_saveSlotSelectState->widget != NULL) {
        FreeRecordHeapBuffers(g_saveSlotSelectState->widget);
    }
    if (g_saveSlotSelectState->helpPopup != NULL) {
        ReleasePadTriggerPopupRecord(g_saveSlotSelectState->helpPopup);
    }
    if (g_saveSlotSelectState->movie != NULL) {
        DestroyMovie(g_saveSlotSelectState->movie);
    }
    if (g_saveSlotSelectState->dvdAssetList != NULL) {
        Z_Free(g_saveSlotSelectState->dvdAssetList);
        g_saveSlotSelectState->dvdAssetList = NULL;
    }

    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();
    Z_Free(g_saveSlotSelectState);
    g_saveSlotSelectState = NULL;
}

/**
 * @note Address: 0x8009D864
 * @note Size: 0x220
 * @note Match: 100.00% (fuzzy)
 *
 * `g_gameStates[GAME_STATE_SAVE_SLOT_SELECT/GAME_STATE_SAVE_SLOT_DELETE].init`
 * (include/game/GameState.h) - the real "PLAY WHICH GAME?"/"Delete a saved
 * game" 4-save-slot picker screen's init entry point. Takes NO real
 * arguments (confirmed via disasm: the dynamic-stack-alignment prologue
 * never reads r3/r4 before overwriting them), same convention as
 * InitShopState/InitLevelState.
 *
 * Allocates+zeroes a CONFIRMED 0x2E39E0-byte block (`g_saveSlotSelectState`, the
 * real symbol this whole file's own SaveSlotSelectState struct describes -
 * this is far larger than the currently-modeled struct fields, most of it
 * almost certainly the trailing per-sub-asset TextureCacheEntry[]
 * run LoadSaveSlotSelectTextureAssets populates plus further decoded-texture scratch space not
 * named this pass), resets the scene and font atlases, opens a
 * AllocWidgetRecord-allocated UI widget/"record" (real 4-arg `(6, 0xE0, 0x14, 8)`
 * shape, same allocator PlanetSelectState.widget uses) and configures it
 * via SetWidgetRecordCellSize (real 3-arg `(widget, 0xA, 0x16)` shape - m2c badly
 * over-guessed a 6-arg call here, picking up 3 unrelated leftover live
 * registers already consumed by earlier stores; the real header only takes
 * 2 s16 args besides the widget), switches to async DVD-read mode for its
 * own asset load (`SetDvdReadMode(1)`/`SetSyncDvdRead` - see game/
 * DvdReadMode.c's own extern comment for the confirmed polarity), loads the
 * screen's own small DVD sub-asset group via LoadSaveSlotSelectTextureAssets above, and
 * finally starts a fade from opaque to transparent black on
 * g_screenFadeOverlay before enabling ambient sound channel 3 and
 * requesting a frame-time reset.
 *
 * `state->deleteMode` is set here to `(g_gameStateIndex ==
 * GAME_STATE_SAVE_SLOT_DELETE)`: ONE shared init/update/exit triple serves
 * both the "pick a slot to play" and "pick a slot to delete" entry points.
 * Also starts the card worker thread on `workerStack` and builds the
 * save file's CRC-32 table.
 */
void InitSaveSlotSelectState(void) {

    Scene *scene = g_scene;
    SaveSlotSelectState *ctx;

    g_currentSaveSlot = NULL;
    ctx = g_saveSlotSelectState = (SaveSlotSelectState *) Z_Malloc(sizeof(*g_saveSlotSelectState));

    if (ctx != NULL) {
        memset(ctx, 0, 0x2DF9E0);
        ResetScene(scene);
        ResetFontAtlases();
        FreeAllWidgetRecords();
        ReleaseAllPadTriggerPopupRecords();
        SetDvdReadMode(1);
        LoadSaveSlotSelectTextureAssets(&g_loadTexCatPath, ctx);
        SetSyncDvdRead();

        ctx->widget = (void *) AllocWidgetRecord(6, 0xE0, 0x14, 8);
        if (ctx->widget != NULL) {
            /* Real disasm re-reads `ctx->widget` (+0x10) fresh from memory
             * before EACH of these field writes/the SetWidgetRecordCellSize call,
             * rather than caching it in one register across the whole
             * block - kept as repeated `ctx->widget` dereferences (not a
             * local) to match. */
            ctx->widget->flags &= ~0x2000;
            ctx->widget->flags |= 0x8400;
            {
                WidgetRecord *widget = ctx->widget;

                SetWidgetTextOrigin(widget, 0x14, 0x10);
            }
            ctx->widget->color = 0xC8FF;
            SetWidgetRecordCellSize(ctx->widget, 0xA, 0x16);
            ctx->widget->boxWidth += 0xA;
            ctx->widget->flags |= 4;
        }

        ctx->fileLength = 0x4000;
        StartCardWorkerThread(ctx->workerStack + sizeof(ctx->workerStack), sizeof(ctx->workerStack), 0x12);
        MakeCrc32Table(ctx->crcTable);
        ctx->newSaveFile = 1;
        ctx->deleteMode = (u8) (g_gameStateIndex == GAME_STATE_SAVE_SLOT_DELETE);
    }

    {
        AlignedColor4f colorStart;
        AlignedColor4f colorEnd;

        colorStart.c = kSaveSlotSelectFadeInColorStart;
        colorEnd.c = kSaveSlotSelectFadeInColorEnd;

        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart.c, &colorEnd.c, 1.0f, 0.5f);
    }
    g_screenFadeOverlay.flags |= 1;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;
    SetAmbientSoundChannel(0, 3);
    g_frameTimeNeedsReset = 1;
}

/**
 * @note Address: 0x8009DA84
 * @note Size: 0x80
 * @note Match: 97.97% (fuzzy)
 *
 * Loads the save-slot-select screen's own small DVD sub-asset group via
 * LoadDvdAssetEntry(&g_loadTexCatPath, &size) - a "LZ"-tagged blob whose own
 * header word is a sub-asset count, followed by a cumulative byte-offset
 * table (confirmed via disasm: each loop iteration reads TWO consecutive
 * table words as [start,end), 4 bytes apart - not a stride-0xC struct
 * array). For each of the `count` sub-assets, evicts/(re)binds one
 * `ctx->textures[i]` via
 * FlushTextureCacheEntry, pointing it at that sub-asset's own
 * byte range inside the loaded blob. Finally stores the raw loaded-blob
 * pointer into `ctx->dvdAssetList` (+0x50) so ExitSaveSlotSelectState
 * can free it later. Sole caller: InitSaveSlotSelectState below,
 * passed `&g_loadTexCatPath` (a real but still-unclaimed 4-byte .sdata symbol -
 * likely a DVD asset-table id/format-string slot, same role
 * LoadDvdAssetEntry's own header documents for its `tableEntry` argument;
 * not independently confirmed here).
 *
 * NonMatching: register numbering only through the loop.
 */
void LoadSaveSlotSelectTextureAssets(char **path, SaveSlotSelectState *ctx) {
    s32 i;
    s32 size;
    TextureCatalog *list = LoadDvdAssetEntry(path, &size);

    if (list != NULL) {
        s32 *cursor = (s32 *) list;
        s32 count = list->count;

        for (i = 0; i < count; i++) {
            s32 start = cursor[1];
            s32 end = cursor[2];

            FlushTextureCacheEntry(&ctx->textures[i], (u8 *) list + start, end - start, 0x530);
            cursor += 1;
        }
    }
    ctx->dvdAssetList = list;
}

