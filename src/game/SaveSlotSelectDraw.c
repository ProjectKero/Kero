#include <dolphin/types.h>
#include "game/SaveSlotSelectState.h"
#include "game/SaveSlotState.h"
#include "game/GameSettings.h"
#include "game/Message.h"
#include "game/RenderPipelineState.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawQuad.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawText.h"
#include "game/TevStageSetters.h"
#include "game/MessageChannelParams.h"
#include "game/GetMessageTexCacheSlot.h"
#include "game/game.h"
#include "game/MaybeSetSlotOption.h"
#include <dolphin/gx/GXVert.h>
#include <dolphin/gx/GXGeometry.h>
#include "game/fn_800A5D30.h"
#include "game/SaveSlotSelectDraw.h"

extern u8 g_saveDataBuffer[0x418]; /* see include/game/SaveSlotState.h */
extern FontAtlasContext *g_activeFontAtlas;
extern u8 lbl_8029A810[0x1420]; /* MessageChannelParams - shared message/UI GX-state blob, see game/MessageChannelParams.c's own extern comment */
/* Matches the real definition (src/MSL/printf.c: int(const char *s, const
 * char *format, ...)) more precisely than the shared SDK header
 * (include/dolphin/stl.h: int(char*, char*, ...), non-const) - kept
 * local rather than switching to the weaker-typed header. */
extern s32 sprintf(char *dst, const char *fmt, ...);

/* A shared, generic {x0,y0,x1,y1,u,v} f32 rect - the exact same shape as
 * game/HubTransitionUpdate.c's own file-local `HubRect` (redeclared here
 * rather than sharing a header, matching this project's existing precedent
 * of the identical anonymous rect shape appearing per-file until a later
 * consolidation pass - see game/DrawQuad.h's own comment on `TexturedRect`
 * for the same pattern). */
typedef struct HubRect {
    f32 x0, y0;
    f32 x1, y1;
    f32 u, v;
} HubRect;

/* Real global holding the SAME `SaveSlotSelectState *` both this file and
 * the not-yet-ported MaybeInitSaveSlotSelectState/MaybeUpdateSaveSlotSelectState/
 * MaybeExitSaveSlotSelectState use - confirmed via disasm (MaybeUpdateSaveSlotSelectState
 * loads its own per-frame `item` local from this exact address, and
 * MaybeDrawSaveSlotBox below independently re-fetches it fresh rather than
 * receiving it as a parameter, the same "always re-fetch, don't cache a
 * typed pointer across calls" convention as g_currentSaveSlot). */
extern SaveSlotSelectState *lbl_8029C168;

/* .data:0x8016EFF0 - MaybeUpdateSaveSlotSelectState's OWN per-`phase`-byte
 * function-pointer dispatch table (18 real entries x 4 bytes = 0x48 bytes,
 * already defined with its real 18-`void*` shape and real callee pointers
 * in game/sweep_data/sweep_data_8016A5F8.c - not redefined here, just
 * declared `extern` for the icon-atlas offset below, which lands just past
 * it). Immediately followed by a SEPARATE real symbol, `lbl_8016F038`
 * (0x328-byte TexturedRect/HubRect atlas, also already defined with real
 * values in that same file) - both referenced here as plain byte arrays
 * since this file only ever needs raw offset arithmetic into them, matching
 * that file's own established real types/sizes rather than re-declaring a
 * combined/bigger extern. */
extern u8 lbl_8016EFF0[0x48];
extern u8 lbl_8016F038[0x328];

extern f32 lbl_8029EAF0; /* 1.0f - the "no highlight scale" sentinel, same constant as game/DrawText.c's own */
extern f32 lbl_8029EB00; /* shared pulse-phase float fed to every MaybeDrawSaveSlotBox call this frame */
extern f32 lbl_8029EB04; /* 0.5f - halves a coordinate sum into a midpoint */
extern f32 lbl_8029EB08; /* dimmed/unselected slot's highlight scale (smaller than 1.0f) */
extern f32 lbl_8029EB0C; /* "Play Time" row's Y offset from the slot box's own y0 */
extern f32 lbl_8029EB10; /* vertical offset from a label row down to its value row */
extern f32 lbl_8029EB14; /* "Money" row's Y offset from the slot box's own y0 */
extern char lbl_8029EB18[4]; /* "%6d" - money sprintf format */
extern char lbl_8014C880[9]; /* "%3d:%02d" - HH:MM play-time sprintf format */

/* {playTimeLabel, moneyLabel} pointer pairs x 6 languages (JP,EN,ES,FR,DE,IT
 * in that order - confirmed via a direct DOL byte read of each string:
 * "Play Time"/EN, "Tiempo"/ES, "Temps de jeu"/FR, "Spielzeit"/DE, "Tempo
 * gioco"/IT, plus JP text for both halves of the JP pair). See game/
 * sweep_data/sweep_data_801696EC.c (array definition) and
 * game/sweep_data/sweep_data_80143640.c's own top comment entries #8/#9 for
 * the fuller trail - entry #9 there guessed the 2nd half of each pair was a
 * "runtime buffer"; a direct byte read done for this pass shows every
 * language's 2nd half is actually a real static "Money" string (English/
 * Spanish/French/German/Italian/Japanese), not a buffer - corrected here. */
extern void *lbl_8016A058[12];
/* Localized "NEW"/"start fresh" label for an empty save slot, one string
 * per language (JP/EN/ES/FR/DE/IT) - some are abbreviated to fit ("NUE",
 * "NOUV") but all 6 are real static strings (also correcting sweep_data_
 * 80143640.c's own entry #9 guess that only the JP slot was real text). */
extern void *lbl_8016A088[6];

/* Real signature confirmed via game/fn_8000E3A4.c's own extern declaration
 * (5 independent call sites there, all `fn_800A5D30(&rect, color, dt)`) -
 * a Gekko-paired-single scale-about-center-and-draw primitive, the same
 * family as game/HubTransitionUpdate.c's own ScaleBoxAboutCenterAndDraw/
 * fn_800A5E64 but with its own internal color+dt-driven pulse instead of a
 * precomputed scale factor. Not independently decompiled yet. */

/* Scales `*rect` about `pivot` by `scale` in place - the exact same
 * ps_sub/ps_madds0 paired-single idiom as game/HubTransitionUpdate.c's own
 * ScaleBoxAboutCenterAndDraw (see that function's own comment for why this
 * math is kept as a hand-transcribed asm macro rather than factored into a
 * shared function: MWCC's -inline auto does not reproduce the identical
 * inlined shape once equivalent math crosses a real function boundary, even
 * a trivial one, so every file with its own copy of this idiom keeps its
 * own independent asm island). Used 3 times in MaybeDrawSaveSlotBox below,
 * hence a macro (not a single inlined copy) to avoid a 4th near-duplicate
 * copy-paste of the asm block itself. */
#define SCALE_RECT_ABOUT_PIVOT(rectPtr, pivotPtr, scaleVal)                  \
    do {                                                                    \
        register HubRect *_rp = (rectPtr);                                  \
        register f32 *_pv = (pivotPtr);                                     \
        register f32 _sv = (scaleVal);                                      \
        register f32 p0, p1, pc;                                            \
        asm {                                                               \
            psq_l p0, 0(_rp), 0, 0 ; psq_l p1, 8(_rp), 0, 0 ;                \
            psq_l pc, 0(_pv), 0, 0 ; ps_sub p0, p0, pc ; ps_sub p1, p1, pc ; \
            ps_madds0 p0, p0, _sv, pc ; ps_madds0 p1, p1, _sv, pc ;          \
            psq_st p0, 0(_rp), 0, 0 ; psq_st p1, 8(_rp), 0, 0               \
        }                                                                    \
    } while (0)

/* Forward-declared so MaybeDrawSaveSlotSelectScreen (below) can be defined
 * FIRST in this file, matching the 2 real functions' actual address order
 * (fn_8009AA44 at 0x8009AA44, fn_8009AFFC immediately after at 0x8009AFFC) -
 * splits.txt/configure.py wire this whole file to that exact combined
 * address range, so compiled function order must match. */
static void MaybeDrawSaveSlotBox(void *box1, void *box2, f32 pulsePhase,
                                  s32 unused0, BOOL isSelected, SaveSlotData *slot);

/**
 * @note Address: 0x8009AA44
 * @note Size: 0x5B8
 *
 * The real "PLAY WHICH GAME?" save-slot-select screen's own draw/update
 * routine - CONFIRMED (not just named by convention) via this function's
 * own real data references: it reads `g_saveDataBuffer`'s 4 per-slot
 * records directly (`g_saveDataBuffer + N*0x100 + 0x18`, the exact formula
 * include/game/SaveSlotState.h already documents for `g_currentSaveSlot`)
 * and calls MaybeDrawSaveSlotBox once per slot, which in turn draws each
 * slot's localized "Play Time"/"Money"/"NEW" labels from the same
 * `lbl_8016A058`/`lbl_8016A088` tables the user's own screenshot-based save-
 * slot-select identification led this session to in the first place. Sole
 * caller: MaybeUpdateSaveSlotSelectState (.text:0x8009D3E4, still raw asm),
 * unconditionally once per elapsed-frame batch, AFTER that function's own
 * per-`phase` dispatch loop runs - i.e. this whole 4-slot screen is drawn
 * every frame regardless of which internal phase (create/pick/confirm/
 * delete) `MaybeUpdateSaveSlotSelectState` is currently in. See include/game/
 * SaveSlotSelectState.h's own top comment for the fuller
 * MaybeUpdateSaveSlotSelectState/GAME_STATE_SAVE_SLOT_SELECT/MOVIE2_ALIAS relationship
 * writeup.
 *
 * Draws, in order: a full-screen top-to-bottom gradient quad using the SAME
 * colors as game/SoundOptionsMenuDraw.c's own `MaybeDrawFullscreenGradientQuad
 * (0xA1D8E1FF, 0x33A5CBFF)` call - but ground-truth disasm shows this is a
 * separate literal copy of that function's whole body (every sub-call its
 * own real `bl`, no `bl` to MaybeDrawFullscreenGradientQuad itself), so it's
 * reproduced inline here rather than called (see the function body's own
 * comment at that point), a scrolling background tile grid (rotate-based scroll offset driven by `state->bgScrollPhase`,
 * matching the general shape - though not the exact math - of
 * MaybeDrawTiledScrollBackground elsewhere in this project), all 4 save
 * slots via MaybeDrawSaveSlotBox, a row of 4 confirm/decoration quad pairs
 * plus 2 more, one of 2 alternate 3-quad icon sets selected by
 * `state->mode`, and finally - only when the CURRENTLY SELECTED slot is
 * occupied - a grid of up to 15 small unlock-badge icons (8 columns, 32px
 * cells) read from a not-yet-named `u16[18]` array at `SaveSlotData+0x18`
 * (entries 3-17 only, i.e. 15 checked slots - the same count as this
 * project's own confirmed 15-frog roster, a strong but NOT yet confirmed
 * candidate for what these badges represent; left as a raw offset rather
 * than a named SaveSlotState.h field since that identification isn't
 * confirmed).
 *
 * NonMatching first-cut, same pipeline/process as MaybeDrawSaveSlotBox
 * below. Not yet raw_bytes_match-diffed.
 */
void MaybeDrawSaveSlotSelectScreen(SaveSlotSelectState *state) {
    s32 i;
    u32 counter;
    u32 sign;
    u32 rotY;
    u32 rotX;
    s32 y;
    TexturedRect *iconAtlas;
    u8 gradTop[4];
    u8 gradBottom[4];

    /* Real ground-truth disasm shows this is NOT a `bl` to the shared
     * game/DrawGradientQuad.c's MaybeDrawFullscreenGradientQuad - every one
     * of its sub-calls (BindTextTexture/SetRenderOption x2/MaybeSetSlotOption
     * x4/MaybeSetChannelParams x2/SetTexCoordGenCount/SetTevOrder/
     * MaybeResetTevStage/MaybeSetTevStageParam x2/MaybeFlushChannelState) is
     * its own separate real `bl` here, plus its own raw GX vertex pokes for
     * the quad itself - i.e. retail's real source for this file has its own
     * literal copy of that whole sequence, the same per-TU-duplicate pattern
     * already established for game/SoundOptionsMenuDraw.c's own atlas-inlining
     * fix and game/HubTransitionUpdate.c's ScaleBoxAboutCenterAndDraw. */
    *(u32 *) gradTop = 0xA1D8E1FFU;
    *(u32 *) gradBottom = 0x33A5CBFFU;

    BindTextTexture(-1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 0);
    MaybeSetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 2);
    MaybeSetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 1);
    MaybeSetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
    MaybeSetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);
    MaybeSetChannelParams(0, 9, 0, 1);
    MaybeSetChannelParams(2, 9, 0, 1);
    SetTexCoordGenCount(0);
    SetTevOrder(0, 0xFF, 0xFF, 4);
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 3, 0);
    MaybeSetTevStageParam(0, 0xB, 1, 1, 5, 0);
    MaybeFlushChannelState();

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

    BindTextTexture(state->bgTextureCacheIndex);
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 3, 0);
    MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
    MaybeFlushChannelState();

    /* Scrolling background tile grid - a rotate-based (not plain modulo)
     * scroll offset, confirmed via direct disasm; kept as the same
     * nested-loop shape retail's own control flow uses. */
    counter = state->bgScrollPhase;
    sign = counter >> 31;
    rotY = (counter << 0x1A) - sign;
    rotX = (counter << 0x19) - sign;
    y = -(s32) (((rotY << 6) | (rotY >> 0x1A)) + sign);
    for (; y < 0x1E0; y += 0x40) {
        s32 x = (s32) (((rotX << 7) | (rotX >> 0x19)) + sign) - 0x80;
        for (; x < 0x280; x += 0x80) {
            TexturedRect tile;
            tile.x0 = (s16) x;
            tile.y0 = (s16) y;
            tile.x1 = (s16) (x + 0x80);
            tile.y1 = (s16) (y + 0x40);
            tile.u0 = tile.v0 = tile.u1 = tile.v1 = 0;
            DrawQuad(&tile, 0x7D0);
        }
    }

    for (i = 0; i < 4; i++) {
        void *box1 = lbl_8016F038 + i * 0x30;
        void *box2 = lbl_8016F038 + i * 0x30 + 0x18;
        SaveSlotData *slot = (SaveSlotData *) (g_saveDataBuffer + i * 0x100 + 0x18);

        MaybeDrawSaveSlotBox(box1, box2, lbl_8029EB00, 0, state->cursor == i, slot);
    }

    BindTextTexture(state->bgTextureCacheIndex);
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 3, 0);
    MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
    MaybeFlushChannelState();

    DrawQuad((TexturedRect *) (lbl_8016F038 + 0x188), 0x708);
    DrawQuad((TexturedRect *) (lbl_8016F038 + 0x178), 0x4B0);
    DrawQuad((TexturedRect *) (lbl_8016F038 + 0x108), 0x708);
    DrawQuad((TexturedRect *) (lbl_8016F038 + 0xF8), 0x4B0);
    DrawQuad((TexturedRect *) (lbl_8016F038 + 0x148), 0x708);
    DrawQuad((TexturedRect *) (lbl_8016F038 + 0x138), 0x4B0);
    DrawQuad((TexturedRect *) (lbl_8016F038 + 0x1E8), 0x708);
    DrawQuad((TexturedRect *) (lbl_8016F038 + 0x1D8), 0x4B0);

    if (state->mode == 0) {
        DrawQuad((TexturedRect *) (lbl_8016F038 + 0xD8), 0x4B0);
        DrawQuad((TexturedRect *) (lbl_8016F038 + 0x128), 0x708);
        DrawQuad((TexturedRect *) (lbl_8016F038 + 0x118), 0x4B0);
    } else {
        DrawQuad((TexturedRect *) (lbl_8016F038 + 0xE8), 0x44C);
        DrawQuad((TexturedRect *) (lbl_8016F038 + 0x1C8), 0x708);
        DrawQuad((TexturedRect *) (lbl_8016F038 + 0x1B8), 0x4B0);
    }
    MaybeFlushChannelState();

    {
        SaveSlotData *selected = (SaveSlotData *) (g_saveDataBuffer + state->cursor * 0x100 + 0x18);

        if (selected->kdMagic == 0x4B44) {
            s32 shown = 0;

            iconAtlas = (TexturedRect *) (lbl_8016F038 + 0x1F8);
            for (i = 0; i < 0x12; i++) {
                if (i > 2 && *(u16 *) ((u8 *) selected + 0x18 + i * 2) != 0) {
                    DrawQuadOffsetXY(iconAtlas + i, 0x3E8, ((shown & 7) << 5) + 0x3E,
                                      ((shown >> 3) << 5) + 0x173);
                    shown++;
                }
            }
        }
    }

    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 0);
}

/**
 * @note Address: 0x8009AFFC
 * @note Size: 0x510
 *
 * Draws one save-slot's info box: a shared backdrop rect (lbl_8016F038+0xC0,
 * repositioned to `box1`'s own origin every call), `box1` itself, and
 * `box2` (repositioned relative to `box1`'s origin) - all 3 via the shared
 * `fn_800A5D30` primitive, scaled about `box1`'s own center whenever
 * `isSelected` is false (the highlighted/selected slot draws at its base
 * 1.0f scale with full-white tint; every other slot draws shrunk to
 * `lbl_8029EB08` with a dimmed `0xE6E6FFFF` tint - CONFIRMED via direct
 * disasm, not guessed). Then, gated on the save slot's own "KD" magic tag
 * (SaveSlotData, include/game/SaveSlotState.h): if occupied, draws the
 * localized "Play Time" label + a sprintf'd "HH:MM" readout
 * (SaveSlotData.playSeconds) and the localized "Money" label + a sprintf'd
 * decimal readout (SaveSlotData.money); if empty, draws only the localized
 * "NEW" label. Sole caller: MaybeDrawSaveSlotSelectScreen below, called
 * once per slot (4x).
 *
 * `unused0` (always a literal 0 at every real call site, never read here)
 * matches the same "genuinely dead argument" class as game/DrawText.c's own
 * documented `unused` parameter - kept in the real signature rather than
 * dropped, per this project's own no-K&R-functions rule.
 *
 * NonMatching first-cut ported via this project's m2c pipeline (tools/m2c)
 * against ground-truth disasm, then hand-cleaned: replaced m2c's raw
 * `M2C_ERROR`-guarded paired-single placeholders with the real
 * `SCALE_RECT_ABOUT_PIVOT` asm macro above, replaced every raw offset guess
 * with the real named SaveSlotData/RenderState fields, and corrected the
 * "Money"-label second half of each `lbl_8016A058` pair (m2c/an earlier
 * data-recovery pass had it as an unexplained "runtime buffer"). Not yet
 * raw_bytes_match-diffed.
 */
static void MaybeDrawSaveSlotBox(void *box1, void *box2, f32 pulsePhase,
                                  s32 unused0, BOOL isSelected, SaveSlotData *slot) {
    HubRect *rect1 = (HubRect *) box1;
    HubRect *rect2 = (HubRect *) box2;
    HubRect backdrop;
    HubRect rect1Scaled;
    HubRect rect2Scaled;
    f32 pivot[2];
    f32 scale;
    s32 tintColor;
    u8 language;
    char buf[16];
    f32 labelX;
    f32 labelY;

    pivot[0] = (rect1->x0 + rect1->x1) * lbl_8029EB04;
    pivot[1] = (rect1->y0 + rect1->y1) * lbl_8029EB04;
    labelX = pivot[0];

    if (isSelected) {
        scale = lbl_8029EAF0;
        tintColor = -1; /* 0xFFFFFFFF - full white/no tint */
    } else {
        scale = lbl_8029EB08;
        tintColor = (s32) 0xE6E6FFFFU; /* dimmed light-gray tint */
    }

    BindTextTexture(lbl_8029C168->bgTextureCacheIndex);
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
    MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
    MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
    MaybeSetTevStageParam(0, 0xB, 1, 1, 5, 0);
    MaybeFlushChannelState();

    backdrop = *(HubRect *) (lbl_8016F038 + 0xC0);
    backdrop.x0 += rect1->x0;
    backdrop.x1 += rect1->x0;
    backdrop.y0 += rect1->y0;
    backdrop.y1 += rect1->y0;
    if (scale != lbl_8029EAF0) {
        SCALE_RECT_ABOUT_PIVOT(&backdrop, pivot, scale);
    }
    fn_800A5D30(&backdrop, tintColor, lbl_8029EAF0 + pulsePhase);

    if (scale == lbl_8029EAF0) {
        fn_800A5D30(rect1, tintColor, pulsePhase);
    } else {
        rect1Scaled = *rect1;
        SCALE_RECT_ABOUT_PIVOT(&rect1Scaled, pivot, scale);
        fn_800A5D30(&rect1Scaled, tintColor, pulsePhase);
    }

    rect2Scaled = *rect2;
    rect2Scaled.x0 += rect1->x0;
    rect2Scaled.x1 += rect1->x0;
    rect2Scaled.y0 += rect1->y0;
    rect2Scaled.y1 += rect1->y0;
    if (scale != lbl_8029EAF0) {
        SCALE_RECT_ABOUT_PIVOT(&rect2Scaled, pivot, scale);
    }
    fn_800A5D30(&rect2Scaled, tintColor, pulsePhase);

    *(s32 *) GetMessageTexCacheSlot(((RenderState *) lbl_8029A810)->messageTexCacheBase,
                                    (s32) g_activeFontAtlas->textureId) = -1;
    MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
    MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
    MaybeSetTevStageParam(0, 0xB, 1, 0, 1, 0);
    BindTextTexture((s32) g_activeFontAtlas->textureId);
    MaybeSetChannelParams(0, 9, 0, 1);
    MaybeSetChannelParams(2, 9, 0, 1);

    language = g_gameSettings.language;
    labelY = lbl_8029EB0C + rect1->y0;
    if (slot->kdMagic == 0x4B44) {
        s32 totalMinutes = slot->playSeconds / 60;

        DrawText((u8 *) lbl_8016A058[language * 2], 0x7DFFFF, lbl_8016A058[language * 2],
                  scale, labelX, labelY);
        sprintf(buf, lbl_8014C880, totalMinutes / 60, totalMinutes % 60);
        DrawText((u8 *) buf, 0x7DFFFF, buf, scale, labelX, lbl_8029EB10 + labelY);

        labelY = lbl_8029EB14 + rect1->y0;
        DrawText((u8 *) lbl_8016A058[language * 2 + 1], 0x7DFFFF, lbl_8016A058[language * 2 + 1],
                  scale, labelX, labelY);
        sprintf(buf, lbl_8029EB18, slot->money);
        DrawText((u8 *) buf, 0x7DFFFF, buf, scale, labelX, lbl_8029EB10 + labelY);
        return;
    }

    DrawText((u8 *) lbl_8016A088[language], 0x7DFFFF, lbl_8016A088, scale, labelX, labelY);
}

