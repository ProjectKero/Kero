#include <dolphin/types.h>
#include "game/main.h"
#include "game/TextureCatalog.h"
#include "game/GameSettings.h"
#include "game/GameSystem.h"
#include "game/FrontEnd.h"
#include "game/Message.h"
#include "game/RenderPipeline.h"
#include "game/RenderPipelineState.h"
#include "game/GameStates.h"
#include "game/DrawTiledScrollBackground.h"
#include "game/DrawQuad.h"
#include "game/PadTriggerPopup.h"
#include "game/ChampionLevel.h"
#include "game/FrontEndLayout.h"
#include "game/LocalizedText.h"
#include "game/game.h"
#include "game/LanguageMenu.h"
#include "game/SetLanguageStringTables.h"
#include "game/TextureCacheEntry.h"
#include "game/TexObjCache.h"
#include "game/SaveSlotSelect.h"
#include "game/PsVec.h"
#include "game/GameState.h"
#include "game/NowLoadingState.h"
#include "game/FrontEndPhase.h"
#include "game/ScreenFade.h"
#include "game/ScreenFadeOverlay.h"
#include <string.h>
#include <dolphin/pad.h>
#include "game/PlayUISound.h"
#include "game/SetBgmVolume.h"
#include "game/SetSeVolume.h"
#include "game/StereoMonoModeThunk.h"
#include "game/FrontEndState.h"
#include "game/ResourceSlotTable.h"
#include "game/WidgetRecords.h"
#include "game/AmbientSoundChannel.h"
#include "game/AttractMode.h"
#include "game/FadeState.h"
#include "game/Color4f.h"
#include "game/TextWindow.h"
#include "game/SinCosPoly.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/Movie.h"
#include "game/SetupHelpPopupWidget.h"
#include "game/AssetTables.h"
#include "game/DvdReadMode.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/TextureCacheFade.h"
#include "doom/z_zone.h"
#include "game/Scene.h"
#include "game/LevelTransitionParams.h"
#include "game/MathConstants.h"


FrontEndState *g_frontEndState;



FrontEndPhaseHandler g_frontEndPhaseHandlers[10] = {
    RunFrontEndLoadSequence, /* FRONT_END_PHASE_LOAD_SEQUENCE */
    FrontEndForwardToTitleScreen, /* FRONT_END_PHASE_FORWARD_TO_TITLE_SCREEN */
    UpdateTitleScreenState, /* FRONT_END_PHASE_TITLE_SCREEN */
    UpdateMainMenuState, /* FRONT_END_PHASE_MAIN_MENU */
    UpdateSoundOptionsMenu, /* FRONT_END_PHASE_OPTIONS_MENU */
    FrontEndAwaitSaveSlotSelectLoad, /* FRONT_END_PHASE_AWAIT_SAVE_SLOT_SELECT_LOAD */
    FrontEndFirstBoot, /* FRONT_END_PHASE_FIRST_BOOT */
    FrontEndEntry, /* FRONT_END_PHASE_ENTRY */
    UpdateLanguageSettingScreen, /* FRONT_END_PHASE_LANGUAGE_SETTING */
    FrontEndIdle, /* FRONT_END_PHASE_IDLE */
};



TexturedRect g_frontEndBackgroundRect = {0, 0, 512, 480, 0, 0, 16384, 15360};



TexturedRect g_frontEndMenuRects[10] = {
    {512, 0, 640, 480, 0, 0, 4096, 15360},
    {515, 420, 611, 452, 13312, 0, 16384, 1024},
    {22, 351, 310, 391, 4096, 0, 13312, 1280},
    {22, 351, 310, 391, 4096, 1280, 13312, 2560},
    {35, 355, 299, 387, 4096, 2560, 12544, 3584},
    {35, 355, 299, 387, 4096, 3584, 12544, 4608},
    {35, 387, 299, 419, 4096, 4608, 12544, 5632},
    {35, 387, 299, 419, 4096, 5632, 12544, 6656},
    {35, 419, 299, 451, 4096, 6656, 12544, 7680},
    {35, 419, 299, 451, 4096, 7680, 12544, 8704},
};



FloatUvRect g_frontEndTitleBox = {27.0f, 378.0f, 307.0f, 418.0f, {{0x1000, 0x2200, 0x3300, 0x2700}}};



TexturedRect g_frontEndLoadingRectEarly = {192, 144, 448, 336, 0, 0, 16384, 16384};


TexturedRect g_frontEndLoadingRectLate = {192, 112, 448, 368, 0, 0, 16384, 16384};



TexturedRect g_languageSelectBgRects[2] = {
    {202, 46, 442, 94, 0, 0, 7680, 3072},
    {202, 46, 442, 94, 7680, 3072, 15360, 6144},
};



TexturedRect g_languageSelectCursorRects[4] = {
    {250, 180, 410, 220, 0, 6144, 5120, 8704},
    {250, 180, 410, 220, 0, 8704, 5120, 11264},
    {244, 258, 404, 298, 5120, 11264, 10240, 13824},
    {244, 258, 404, 298, 5120, 13824, 10240, 16384},
};



TexturedRect g_languageSelectChoiceRects[2] = {
    {-203, -176, -139, -136, 14336, 13824, 16384, 16384},
    {-203, -266, -139, -226, 12288, 13824, 14336, 16384},
};



TexturedRect g_languageSelectDecorRects[4] = {
    {64, 385, 88, 449, 15360, 0, 16128, 4096},
    {552, 385, 576, 449, 15360, 4096, 16128, 8192},
    {88, 385, 553, 449, 16128, 0, 16384, 4096},
    {10, 10, 74, 50, 16128, 0, 16384, 4096},
};



TexturedRect g_bootSplashRect = {192, 208, 448, 272, 0, 0, 16384, 16384};



TexturedRect g_soundOptionsRects[49] = {
    {0, 0, 128, 64, 12288, 11520, 16384, 13568},
    {180, 28, 460, 76, 768, 11264, 9728, 12800},
    {27, 346, 91, 482, 14336, 2816, 16384, 7168},
    {91, 346, 603, 434, 0, 0, 16384, 2816},
    {78, 99, 262, 139, 0, 4608, 5888, 5888},
    {78, 147, 262, 187, 5888, 4608, 11776, 5888},
    {78, 195, 262, 235, 0, 5888, 5888, 7168},
    {78, 243, 262, 283, 5888, 5888, 11776, 7168},
    {78, 291, 262, 331, 7168, 8448, 13056, 9728},
    {317, 142, 573, 190, 8192, 0, 16384, 1536},
    {317, 142, 573, 190, 0, 0, 8192, 1536},
    {317, 190, 573, 238, 8192, 0, 16384, 1536},
    {317, 190, 573, 238, 0, 0, 8192, 1536},
    {325, 99, 437, 139, 11776, 4608, 15360, 5888},
    {325, 99, 437, 139, 11776, 5888, 15360, 7168},
    {453, 99, 565, 139, 0, 7168, 3584, 8448},
    {453, 99, 565, 139, 3584, 7168, 7168, 8448},
    {330, 148, 362, 180, 15360, 4608, 16384, 5632},
    {330, 148, 362, 180, 15360, 5632, 16384, 6656},
    {330, 196, 362, 228, 15360, 4608, 16384, 5632},
    {330, 196, 362, 228, 15360, 5632, 16384, 6656},
    {325, 243, 437, 283, 7168, 7168, 10752, 8448},
    {325, 243, 437, 283, 10752, 7168, 14336, 8448},
    {453, 243, 565, 283, 0, 8448, 3584, 9728},
    {453, 243, 565, 283, 3584, 8448, 7168, 9728},
    {340, 289, 380, 329, 14336, 7168, 15616, 8448},
    {340, 289, 380, 329, 12544, 9728, 13824, 11008},
    {426, 289, 466, 329, 13056, 8448, 14336, 9728},
    {426, 289, 466, 329, 13824, 9728, 15104, 11008},
    {512, 289, 552, 329, 14336, 8448, 15616, 9728},
    {512, 289, 552, 329, 15104, 9728, 16384, 11008},
    {108, 363, 244, 411, 4608, 13312, 8960, 14848},
    {288, 363, 436, 411, 0, 14848, 4736, 16384},
    {467, 362, 571, 410, 8960, 12288, 12288, 13824},
    {166, 422, 326, 454, 6912, 12800, 12032, 13824},
    {381, 422, 477, 454, 3840, 12800, 6912, 13824},
    {62, 94, 278, 142, 0, 1536, 6912, 3072},
    {62, 94, 278, 142, 6912, 1536, 13824, 3072},
    {317, 94, 445, 142, 0, 3072, 4096, 4608},
    {317, 94, 445, 142, 4096, 3072, 8192, 4608},
    {317, 238, 445, 286, 0, 3072, 4096, 4608},
    {317, 238, 445, 286, 4096, 3072, 8192, 4608},
    {317, 286, 405, 334, 8192, 3072, 11008, 4608},
    {317, 286, 405, 334, 11008, 3072, 13824, 4608},
    {52, 341, 564, 421, 0, 13824, 16384, 16384},
    {564, 341, 588, 421, 0, 11264, 768, 13824},
    {102, 358, 238, 406, 0, 9728, 4352, 11264},
    {282, 358, 426, 406, 4352, 9728, 8960, 11264},
    {462, 358, 574, 406, 8960, 9728, 12544, 11264},
};



TexturedRect g_controllerIconRects[8] = {
    {0, 0, 32, 24, 13824, 1536, 14848, 2304},
    {0, 0, 32, 24, 13824, 2304, 14848, 3072},
    {0, 0, 32, 24, 13824, 3072, 14848, 3840},
    {0, 0, 32, 24, 13824, 3840, 14848, 4608},
    {0, 0, 32, 24, 14848, 1536, 15872, 2304},
    {0, 0, 32, 24, 14848, 2304, 15872, 3072},
    {0, 0, 32, 24, 14848, 3072, 15872, 3840},
    {0, 0, 32, 24, 14848, 3840, 15872, 4608},
};



u8 g_controllerIconIndices[3][6] = {
    {3, 0, 5, 2, 1, 4},
    {2, 0, 5, 3, 1, 4},
    {3, 6, 5, 2, 7, 4},
};



s16 g_controllerIconPositions[6][2] = {
    {70, 358}, {250, 358}, {430, 358}, {70, 380}, {250, 380}, {430, 380},
};

/* Fundamental UI quad primitive, see game/DrawQuad.c. */
/* g_languagePreviewStrings: real EFIGS preview-sentence table, .data:0x8016A340
 * (see game/LanguageSelectMenu.c/game/DrawText.c's own comments - only
 * slots 0/1 are ever reachable from this shipped build's selector). */


/* Shared message/UI GX-state blob (.bss/.data:0x8029A810, 0x1420 bytes,
 * already used this way by SetChannelParams/RenderEngine.c - see
 * those files' own comments). This function reaches into 2 sub-regions
 * whose exact field layout isn't independently confirmed yet: a small
 * struct at +0x1D0 (dereferenced twice more, ending in a single byte
 * write) and a 10-entry array of unidentified purpose passed to
 * SetDrawItemList. */
/* real 1-arg signature CONFIRMED via ground-truth disasm of both this
 * function's own 2 call sites (0x80023574/0x8002357C) and the callee's own
 * body (game/RenderPipeline.c's landed SetDrawItemList, real address
 * 0x8013069C): the callee only ever reads r3 (`list`) - internally doing
 * `mr r4,r3` itself for its own use - and neither real call site here
 * loads r4 with anything meaningful before the `bl`; the first call's r4
 * is just `sub` left over from the immediately-preceding unrelated
 * `stb r0,5(r4)` write, and the second call doesn't touch r4 at all. What
 * was previously guessed as a real 2nd argument is dead-register noise,
 * the same K&R-dead-register shape this project has hit before (see
 * kero_no_kr_functions memory) - not a real parameter. */

/* Real render-state-reset-and-draw primitive, landed in
 * game/DrawGradientQuad.c - see that file's own comment. Declared in
 * game/DrawGradientQuad.h. */

/* Real text-specific render-state prep, landed in
 * game/BindTextRenderState.c - see that file's own comment. */

/* The g_languageSelect*Rects arrays (game/FrontEndLayout.h) decode as
 * TexturedRects: sane {x0,y0,x1,y1} screen coordinates followed by
 * {u0,v0,u1,v1} in 0-16384 fixed point. The 2 background panels share the
 * position {202,46,442,94} and differ only in their U half (0-7680 vs
 * 7680-15360 of a shared atlas strip), consistent with an overlaid
 * highlight crossfade rather than 2 side-by-side boxes. */

/* Moves an options row's highlight `*scale` up toward 1 by `step`. */
static inline void GrowHighlight(f32 *scale, f32 step) {
    f32 v = *scale;

    if (v < 1.0f) {
        v += step;
        if (v > 1.0f) {
            v = 1.0f;
        }
        *scale = v;
    }
}

/* Moves an options row's highlight `*scale` down toward 0 by `step`. */
static inline void ShrinkHighlight(f32 *scale, f32 step) {
    f32 v = *scale;

    if (v > 0.0f) {
        v -= step;
        if (v < 0.0f) {
            v = 0.0f;
        }
        *scale = v;
    }
}

/* Moves an options row's highlight `*scale` toward 1 if `on`, else toward 0. */
static inline void StepHighlight(f32 *scale, BOOL on, f32 step) {
    f32 v = *scale;

    if (on) {
        if (v < 1.0f) {
            v += step;
            if (v > 1.0f) {
                v = 1.0f;
            }
            *scale = v;
        }
    } else if (v > 0.0f) {
        v -= step;
        if (v < 0.0f) {
            v = 0.0f;
        }
        *scale = v;
    }
}

/**
 * Scales `srcBox` about its own center by `scale` (a copy - `srcBox` itself
 * is left untouched, matching retail's own stack-copy-then-mutate pattern)
 * and submits it as a single quad via DrawFloatUvRectQuad. Shared by exactly 3 real
 * call sites (phase 2/title-prompt, phase 3/main-menu's one-shot entry
 * pose, phase 5/save-slot-select-await's "came from the title screen" case) - all 3
 * are byte-identical in retail's own disasm (down to the stack-slot
 * offsets differing only by frame layout), strongly indicating retail
 * itself had this as one small helper, inlined at each call site under
 * -O4 auto-inline.
 *
 * Both corners are scaled about the center with include/game/PsVec.h's
 * ScalePointAboutPivot, the same helper game/DrawText.c uses to scale its
 * glyph quads.
 */
static inline void ScaleBoxAboutCenterAndDraw(FloatUvRect *box, f32 scale) {
    f32 centerX = 0.5f * (box->x0 + box->x1);
    f32 centerY = 0.5f * (box->y0 + box->y1);
    f32 center[2];

    center[0] = centerX;
    center[1] = centerY;

    ScalePointAboutPivot(&box->x0, center, scale);
    ScalePointAboutPivot(&box->x1, center, scale);

    DrawFloatUvRectQuad(box, 1.0f);
}

/**
 * THE real "Press Start" pulse: `promptScale` (FrontEndState.promptScale,
 * grown every frame by game/TitleScreenState.c's own UpdateTitleScreenState
 * while phase 2 is showing) drives a continuous
 * `0.05*sin(2*promptScale)+1.0f` scale, applied to `box`
 * about its own center - confirmed via direct disasm at 3 real call sites
 * (below), unconditional every frame at 2 of them (phase 2's own title-
 * prompt background, phase 5's "came from the title screen" case) and
 * one-shot only at the 3rd (phase 3/main-menu's own entry frame, which
 * picks up and freezes whatever pulse phase was left over rather than
 * animating further - see DrawMainMenuBackground below).
 */
static inline void DrawPulsingTitleBox(FrontEndState *item, FloatUvRect *boxSrc) {
    /* Real disasm copies this box to a stack-resident local FIRST, before
     * even computing the pulse angle/scale - not lazily right before the
     * scale-and-draw math like a naive "copy where it's used" port would.
     * Hoisting the copy to this function's own top (instead of inside
     * ScaleBoxAboutCenterAndDraw) matches that real instruction order. */
    FloatUvRect box = *boxSrc;
    f32 angle = 2.0f * item->promptScale;
    f32 scale = 0.05f * SinPoly(angle) + 1.0f;

    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0); /* blend mode 4 - alpha-blended, unlike the opaque backgrounds below (always mode 3) */
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    FlushChannelState();
    ScaleBoxAboutCenterAndDraw(&box, scale);
}

/* The shared opaque background-quad pair every phase 2/3/4/5 draw case
 * below starts with - 2 of the 5 title%s.cat sub-images FrontEndEntry
 * (game/FrontEndEntry.c) registers into the front-end state's own texture-
 * cache entries at +0x78/+0x84 (their real bound-index sub-fields sit 8
 * bytes further in, +0x80/+0x8c, confirmed via game/SoundOptionsMenuDraw.c's
 * own identical +0x90/+0x98 pattern for the 5th slot) - i.e. THIS is the
 * real title-screen background render, shared by every front-end phase screen
 * that shows it (title prompt, main menu, options, save-slot-select-await), not
 * exclusive to any one of them. */
static inline void DrawFrontEndBackground(FrontEndState *item) {
    BindTextTexture(item->entries[2].boundIndex);
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    FlushChannelState();
    DrawQuad(&g_frontEndBackgroundRect, 0x64);

    BindTextTexture(item->entries[3].boundIndex);
    FlushChannelState();
    DrawQuad(&g_frontEndMenuRects[0], 0x64);
}

/* One of the interactive main menu's 3 items (0/1/2) - the icon graphic
 * itself (DrawQuadOffsetY, see game/DrawOffsetQuad.c) picked from a
 * dim/highlighted row pair (g_frontEndMenuRects[2]/[3]) based on whether
 * `item->cursor==index`,
 * then shifted down by `index*0x20` to reach that item's own row.
 *
 * Real disasm shows this is NOT a shared runtime-indexed helper at all -
 * retail unrolls all 3 items (and all 3 highlight boxes below) as literal
 * per-index code, each one re-reading `item->cursor` (offset 0x3) FRESH
 * from memory rather than reusing a cached `cursor` value across the 6
 * calls (see kero_branch_duplication_pattern / kero_dont_cache_pointer_fields
 * memories) - this file's own helper functions stay parameterized by
 * `index` for readability (they still fully inline to the same 3 literal
 * call sites either way), but now take `FrontEndState *item` and read
 * `item->cursor` themselves so each inlined instance re-derives it fresh,
 * and the "selected" test is a direct arithmetic `2 + (cursor==index)`
 * instead of a ternary - a ternary here compiles to an EXTRA
 * `neg/or/srwi` re-normalization of the already-0/1 comparison result
 * that retail's disasm doesn't have. */
static inline void DrawMenuItemIcon(FrontEndState *item, s32 index) {
    DrawQuadOffsetY(&g_frontEndMenuRects[2 + (item->cursor == index)], 0x64, index * 0x20);
}

/* The same item's own highlight/selection box, a separate decorative quad
 * (a different row pair per item, `4+2*index` vs `+1` when selected). */
static inline void DrawMenuItemBox(FrontEndState *item, s32 index) {
    DrawQuad(&g_frontEndMenuRects[4 + 2 * index + (item->cursor == index)], 0x32);
}

/* The interactive 3-item cursor list itself - shared verbatim by phase 3
 * (the main menu) and phase 5 (the save-slot-select-await gate, when it was
 * entered from the main menu rather than the title screen - see
 * DrawAwaitSaveSlotSelectLoadBackground). */
static inline void DrawMenuItemList(FrontEndState *item) {
    DrawQuad(&g_frontEndMenuRects[1], 0x64);
    DrawMenuItemIcon(item, 0);
    DrawMenuItemIcon(item, 1);
    DrawMenuItemIcon(item, 2);
    DrawMenuItemBox(item, 0);
    DrawMenuItemBox(item, 1);
    DrawMenuItemBox(item, 2);
}

/* Phase 0 (RunFrontEndLoadSequence) draw case - the genuine
 * asset-streaming loading screen, crossfading between 2 OTHER title%s.cat
 * sub-images (+0x60/+0x6c, i.e. their bound-index sub-fields at +0x68/+0x74 -
 * disjoint from the +0x78/+0x84 pair every later phase's background uses)
 * keyed by the SAME 0-14 step counter phase 0's own update handler
 * advances (FrontEndState.initialized, offset 0x2 - reused here as the
 * loading sequence's own internal step, not an "initialized" flag). */
static inline void DrawLoadingScreenBackground(FrontEndState *item) {
    /* Real disasm re-reads `item->initialized` (the step counter) FRESH
     * from memory at each of these checks rather than caching it into a
     * local - matches the same "never cache" pattern already confirmed
     * project-wide (see kero_dont_cache_pointer_fields memory).
     *
     * CONFIRMED REAL BUG, traced via exact branch-target address (real's
     * `blt` here jumps straight to the SECOND check's own first
     * instruction, skipping this call entirely when step<5): the
     * fullscreen gradient quad draws during the LATER half of the loading
     * sequence (step>=5, while entries[1]/steps 5-9's texture is bound),
     * not the earlier half - the condition here was inverted. */
    if (item->initialized >= 5) {
        DrawFullscreenGradientQuad(-1, -1);
    }

    if (item->initialized < 5) {
        BindTextTexture(item->entries[0].boundIndex);
    } else if (item->initialized < 10) {
        BindTextTexture(item->entries[1].boundIndex);
    }

    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    FlushChannelState();

    if (item->initialized < 5) {
        DrawQuad(&g_frontEndLoadingRectEarly, 1);
    } else {
        DrawQuad(&g_frontEndLoadingRectLate, 1);
    }
}

/* Phase 2 (UpdateTitleScreenState, game/TitleScreenState.c) draw case -
 * THE REAL "PRESS START" TITLE SCREEN: the shared background pair plus the
 * continuous sinusoidal pulse box, unconditionally every single frame (no
 * one-shot gating at all, unlike phase 3's own copy of this same box
 * below) - this is the exact effect the user remembered. */
static inline void DrawTitleScreenBackground(FrontEndState *item) {
    DrawFrontEndBackground(item);
    DrawPulsingTitleBox(item, &g_frontEndTitleBox);
}

/* Phase 3 (UpdateMainMenuState) draw case - the
 * interactive 3-item cursor menu. On the very first frame after entering
 * (`initialized==0`, reset by the outer dispatcher on every phase change),
 * draws ONE final pose of the SAME pulsing box using whatever `promptScale`
 * was left over from phase 2 (frozen, not reset across the transition -
 * see game/TitleScreenState.c's own comment) instead of the cursor list;
 * every frame after that draws the real interactive list. This is why the
 * title screen and main menu render an identical background (the user's
 * own 2 screenshots) - they share the exact same background draw AND the
 * same mid-pulse decorative box, the menu just freezes it as-is. */
static inline void DrawMainMenuBackground(FrontEndState *item) {
    /* Real disasm reads+reduces `item->initialized` to a plain 0/1 flag
     * BEFORE calling DrawFrontEndBackground (kept live across that call
     * in its own saved register), rather than re-reading the raw field at
     * the branch point below - the opposite of this file's usual "never
     * cache" rule, but confirmed here via the exact `neg/or/srwi`
     * boolean-reduction sequence appearing right at entry. */
    s32 initializedFlag = (item->initialized != 0);

    DrawFrontEndBackground(item);

    if (!initializedFlag) {
        DrawPulsingTitleBox(item, &g_frontEndTitleBox);
    } else {
        DrawMenuItemList(item);
    }
}

/* Phase 4 (UpdateSoundOptionsMenu, game/OptionsMenu.c) draw case - on
 * entry only, draws the shared background + the interactive 3-item menu
 * list (CONFIRMED via direct disasm - NOT the pulsing title box; this
 * differs from phase 3/main-menu's own entry-frame special case, which
 * DOES show the pulsing box on its first frame - this phase never does);
 * every frame after that defers entirely to the Options menu's own real,
 * already-landed draw routine (DrawSoundOptionsMenu, game/
 * SoundOptionsMenuDraw.c), which draws its own independent background
 * from the shared pool's 5th slot. */
static inline void DrawOptionsBackground(FrontEndState *item) {
    if (item->initialized == 0) {
        DrawFrontEndBackground(item);
        DrawMenuItemList(item);
    } else {
        DrawSoundOptionsMenu(item);
    }
}

/* Phase 5 (FrontEndAwaitSaveSlotSelectLoad) draw case - the
 * ScreenFadeOverlay non-visual completion gate's own draw case (see that
 * function's own comment). RENAMED 2026-09-17 (was `DrawMovieWaitBackground`,
 * a stale pre-2026-09-05 "plays a movie" framing): game/FrontEndPhases.c's
 * own phase-5 identification (RESOLVED 2026-09-05) confirmed the real
 * destination this gate leads to is the save-slot-select screen, not a
 * movie - this is the background shown while waiting for the
 * ScreenFadeOverlay completion timer that gates entry into
 * GAME_STATE_SAVE_SLOT_SELECT/GAME_STATE_SAVE_SLOT_DELETE (see
 * game/FrontEndPhases.c's own phase-5 writeup and game/SaveSlotSelectDraw.c
 * for the real save-slot-select screen's own draw routines, called only
 * once this gate's timer completes and the state transition actually
 * happens). The `prevPhase == 0xa` (10) early-out below is
 * CONFIRMED DEAD CODE, not an unidentified byte use: `FrontEndState.prevPhase`
 * has exactly one write site anywhere in the game (this same file's
 * UpdateFrontEndState, `item->prevPhase = (u8) phase` immediately
 * before every real phase transition), and only ever copies a PRIOR value of
 * `FrontEndState.phase`. `phase` itself has exactly one other write site
 * (`item->phase = (u8) result`, same function, gated on `result != phase`),
 * where `result` is one of the 10 real g_frontEndPhaseHandlers entries'
 * return value. Every one of those 10 handlers' literal return values was
 * enumerated directly (including phase 0/RunFrontEndLoadSequence,
 * re-disassembled from retail bytes for this check since it isn't ported to
 * C yet - its own internal 15-entry jump table converges to exactly 2 `li r3`
 * sites, -1 and 2, no others): the complete set ever returned anywhere is
 * {-1, 0, 2, 3, 4, 5, 7} - 0xa is not among them, so neither `phase` nor
 * `prevPhase` can ever numerically become 10. A raw .text scan for every
 * reference to the front-end state pointer (`g_frontEndState`, 9 hits total:
 * 7 loads + the alloc-time seed store + the exit-time clear store) confirms
 * no other function anywhere in the DOL reads or writes these 2 fields, so
 * this isn't just "no write site found yet" - it's a closed, exhaustively-
 * checked enumeration.
 *
 * The `prevPhase == 2` split right below is ALSO dead in practice, for the
 * same reason: the only confirmed edge INTO phase 5 anywhere in the 10
 * handlers is phase 3's own `(cursor < 2) ? 5 : 4` (UpdateMainMenuState, TRUE
 * 100%) - no handler, including phase 2/UpdateTitleScreenState, ever
 * returns 5 - so `prevPhase` is always 3 (never 2) whenever this function
 * runs. Despite this file's own now-corrected "from the title screen"
 * framing, only the `else` branch (DrawMenuItemList) has ever been
 * observed to execute in retail; the still-pulsing-title-box branch is
 * unreachable given the current known transition graph. Kept as-is
 * (matches retail's own compiled logic, dead branches included) rather
 * than simplified, per this project's decompile-exactly convention. */
static inline void DrawAwaitSaveSlotSelectLoadBackground(FrontEndState *item, u8 prevPhase) {
    if (prevPhase == 0xa) {
        return;
    }

    DrawFrontEndBackground(item);

    if (prevPhase != FRONT_END_PHASE_MAIN_MENU) {
        DrawPulsingTitleBox(item, &g_frontEndTitleBox);
    } else {
        DrawMenuItemList(item);
    }
}

/* Phase 8 (UpdateLanguageSettingScreen, game/OptionsLanguageSetting.c)
 * draw case - defers entirely to the already-landed, real language-select
 * widget draw routine. */
static inline void DrawLanguageSelectBackground(FrontEndState *item) {
    DrawLanguageSelectMenu(&item->languageBgEntry, &item->languageMenu);
}

/**
 * @note Address: 0x80025A30
 * @note Size: 0x130
 * @note Match: 100.00% (fuzzy)
 *
 * GAME_STATE_FRONT_END (0)'s real init handler - see game/GameStates.c's
 * own dispatch table. Clears g_levelTransitionParams entirely (the
 * results-screen input data written by several other states'
 * exit handlers - see game/ExitVsArenaState.c/game/
 * ExitVsSetupState.c's own comments), resets the scene,
 * calls the 2 still-unclaimed 0-arg siblings FreeAllWidgetRecords/ReleaseAllPadTriggerPopupRecords
 * (same pair game/ExitSaveScreenState.c/game/ExitJpTitleState.c
 * call), then InitSoundEngineState/ResetFontAtlases - the same
 * generic per-level-entry cleanup sequence game/InitGashaponState.c/
 * game/InitVsArenaState.c's own comments already document.
 *
 * Allocates a 0x500-byte state blob (Z_Malloc, zeroed) - this IS the
 * real FrontEndState (include/game/FrontEndState.h), confirmed via
 * game/FrontEnd.c's own identical Z_Malloc(0x500) callee
 * - and seeds its own byte 0 (FrontEndState.phase) to FRONT_END_PHASE_ENTRY, the front end's
 * dispatcher's real first phase (see include/game/FrontEndPhase.h), then
 * stores it into g_frontEndState (this screen's own private blob pointer,
 * read by game/ExitFrontEndState.c but with a completely
 * different real struct shape/size accessed there - only a handful of
 * its 0x500 bytes are used by either landed function so far).
 *
 * Finishes by starting a full-screen fade from opaque to transparent black
 * on g_screenFadeOverlay (there is no loading progress bar), configuring
 * pad repeat, and setting g_frameTimeNeedsReset.
 *
 * Remaining gap: retail keeps `colorStart`'s first word in callee-saved r30
 * (with a matching prologue save/restore) because it computes both
 * argument addresses before the copy; this compile computes `&colorEnd`
 * after it and uses a volatile register instead.
 */
void InitFrontEndState(void) {
    void *state;

    memset(&g_levelTransitionParams, 0, sizeof(g_levelTransitionParams));
    ResetScene(g_scene);
    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();
    InitSoundEngineState();
    ResetFontAtlases();

    state = Z_Malloc(0x500);
    memset(state, 0, 0x500);

    StartBootSplashExitFade();

    *(u8 *) state = FRONT_END_PHASE_ENTRY;
    g_frontEndState = state;
    ConfigurePadRepeatState(1, 0xF, 0xA, 5);
    g_frameTimeNeedsReset = 1;
}

/**
 * @note Address: 0x8002599C
 * @note Size: 0x94
 * @note Match: 100% (fuzzy)
 *
 * GAME_STATE_FRONT_END (0)'s real exit handler: clears pad slot 1's
 * flags, mutes the ambient sound channel, conditionally releases the
 * state's own +0xa4 field via ReleasePadTriggerPopupRecord, conditionally frees the
 * state's own +0x9c and +0xa0 fields via Z_Free (clearing
 * each), then unconditionally frees the whole state blob via
 * Z_Free (no null check on `state` itself here, unlike sibling
 * exit handlers) and clears the state pointer.
 */
void ExitFrontEndState(void) {
    ClearPadSlotFlags(1);
    SetAmbientSoundChannel(0, 0);
    if (g_frontEndState->helpOverlayHandle != NULL) {
        ReleasePadTriggerPopupRecord(g_frontEndState->helpOverlayHandle);
    }
    if (g_frontEndState->titleCatBuffer != NULL) {
        Z_Free(g_frontEndState->titleCatBuffer);
        g_frontEndState->titleCatBuffer = NULL;
    }
    if (g_frontEndState->unkA0Buffer != NULL) {
        Z_Free(g_frontEndState->unkA0Buffer);
        g_frontEndState->unkA0Buffer = NULL;
    }
    Z_Free(g_frontEndState);
    g_frontEndState = NULL;
}

/**
 * @note Address: 0x80025874
 * @note Size: 0x128
 * @note Match: 100% (fuzzy)
 *
 * Phase 7 of g_frontEndPhaseHandlers (game/FrontEndPhases.c) - the front end's real
 * "entry" phase, seeded as the very first phase by
 * InitFrontEndState.
 *
 * It loads `title%s.cat` (via the same generic
 * SetDvdReadMode/LoadDvdAssetEntry/SetSyncDvdRead LZ-asset-load sequence used
 * throughout this project) and, if the load succeeds, splits the decompressed
 * archive into 5 sub-images by reading 6 consecutive u32 offsets packed at
 * the start of the buffer (buf[1..6], i.e. a tiny embedded "sub-resource
 * directory" - each image is `buf + offset[i]`..`buf + offset[i+1]`) and
 * registers each one into the shared message-texture-cache system via 5 calls
 * to `FlushTextureCacheEntry`
 * (game/FlushMessageTextureCacheEntry.c), targeting `item->entries[0..4]`
 * (item+0x60/0x6c/0x78/0x84/0x90 - see game/FrontEndState.h for the full confirmed
 * struct, including this array's own real 0xC-byte stride and its individual
 * consumers: entries[0]/[1] feed game/FrontEnd.c's own
 * loading-screen crossfade, entries[2]/[3] feed the shared title/menu/options
 * background pair, and entries[4] IS entries[4].boundIndex).
 * The raw decompressed buffer pointer is stashed at `item->titleCatBuffer`
 * either way (even on a failed load, where it's just NULL) - not read back by
 * any currently-decompiled code, but confirmed (via the front end's own
 * not-yet-ported exit function) to be Z_Free'd on teardown.
 *
 * There is no separate g_gameStates entry or front-end phase that itself
 * IS a "title screen" - instead, this one-time entry phase preloads a shared
 * decoration/background texture set from title%s.cat (retail's DVD image
 * ships title_en.cat/title_sp.cat, 362KB/368KB) into the SAME front-end
 * `item` every later phase reuses. game/SoundOptionsMenuDraw.c (phase 4's own
 * draw routine, landed separately) reads item+0x90's own +8 sub-field
 * (item+0x98) as a plain texture-cache index fed into BindTextTexture for its
 * OWN background - i.e. at least one of these 5 cached title%s.cat images is
 * reused by the Options menu too, not exclusive to a single "title screen".
 * These 5 slots are better understood as a shared decoration/background
 * texture set used across MULTIPLE front-end phase screens (loading, main menu,
 * Options...), loaded once here rather than per-phase - which still explains
 * why no separate title-screen state/phase was ever found (its background is
 * just one particular use of this shared, already-loaded pool), but does NOT
 * independently confirm a still-unfound main-menu draw routine uses
 * these SPECIFIC slots for a "PRESS START"/Help-overlay graphic - that
 * remains unconfirmed. The real title-screen DRAW routine (whatever shows the
 * background the user remembers, live behind UpdateMainMenuState's cursor) is
 * still not independently found.
 *
 * After the load, picks the next phase by `g_prevGameStateIndex`: -1 (first
 * boot) -> phase 0 (the loading sequence), 0x10 (Attract Mode) -> phase 2
 * (skip straight to the post-confirm delay, i.e. resume in progress), 0x13
 * (Hole Preview) -> phase 4 (Options, matching game/OptionsMenu.c's own
 * cross-confirmed reachability note), anything else -> starts ambient channel
 * 0 and enters phase 3 (the main menu).
 */
s32 FrontEndEntry(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds) {
    s32 size;
    void *buf;

    SetDvdReadMode(1);
    buf = LoadDvdAssetEntry(&g_titleCatPath, &size);
    SetSyncDvdRead();

    if (buf != NULL) {
        TextureCatalog *catalog = buf;

        FlushTextureCacheEntry(&item->entries[0],
            (u8 *) buf + catalog->offsets[0], catalog->offsets[1] - catalog->offsets[0], 0);
        FlushTextureCacheEntry(&item->entries[2],
            (u8 *) buf + catalog->offsets[1], catalog->offsets[2] - catalog->offsets[1], 0x430);
        FlushTextureCacheEntry(&item->entries[3],
            (u8 *) buf + catalog->offsets[2], catalog->offsets[3] - catalog->offsets[2], 0x430);
        FlushTextureCacheEntry(&item->entries[1],
            (u8 *) buf + catalog->offsets[3], catalog->offsets[4] - catalog->offsets[3], 0);
        FlushTextureCacheEntry(&item->entries[4],
            (u8 *) buf + catalog->offsets[4], catalog->offsets[5] - catalog->offsets[4], 0x430);
    }

    item->titleCatBuffer = buf;

    if (g_prevGameStateIndex == -1) {
        return FRONT_END_PHASE_LOAD_SEQUENCE;
    } else if (g_prevGameStateIndex == GAME_STATE_ATTRACT_MODE) {
        return FRONT_END_PHASE_TITLE_SCREEN;
    } else if (g_prevGameStateIndex == GAME_STATE_HOLE_PREVIEW) {
        return FRONT_END_PHASE_OPTIONS_MENU;
    } else {
        SetAmbientSoundChannel(0, 1);
        return FRONT_END_PHASE_MAIN_MENU;
    }
}

/* Real 1-arg signature confirmed via this call site (called with the
 * state's own +0xa4 field). Possibly the same function
 * include/game/GameState.h's own UpdateFrontEndState writeup calls
 * "SetupHelpPopupWidget" at this identical address (a lazily-
 * allocated help-overlay handle, gated on a flag) - that identification
 * was made in a different investigation context and not independently
 * re-confirmed here, so kept as ReleasePadTriggerPopupRecord rather than asserting the
 * name. Not yet independently landed. */

/**
 * @note Address: 0x80024D28
 * @note Size: 0xB4C
 * @note Match: 100.00% (fuzzy)
 *
 * State 0 (GAME_STATE_FRONT_END)'s update. Runs the current phase's
 * handler from g_frontEndPhaseHandlers (game/FrontEndPhases.c) `tickCount`
 * times, then draws the current phase once.
 *
 * When a handler returns a phase other than the current one, the old phase
 * goes to `prevPhase` and `initialized` and `xHeld` are cleared; each
 * handler reuses `initialized` for its own purpose (a first-frame flag for
 * UpdateMainMenuState, a 0-14 step counter for RunFrontEndLoadSequence).
 *
 * `promptScale` wraps at 24*pi, 24 whole periods of the title pulse's
 * `sin(2x)`, so the pulse's sine argument stays bounded without a visible
 * jump.
 *
 * Holding X (outside phase 6) shows the Help overlay: SetupHelpPopupWidget
 * creates it into `helpOverlayHandle` and ReleasePadTriggerPopupRecord frees
 * it on release (ExitFrontEndState frees it the same way).
 *
 * Phases 1, 6, 7 and 9 draw nothing. `prevPhase` is read into a local here
 * and passed to DrawAwaitSaveSlotSelectLoadBackground; read inside the
 * helper, it lands in a different register than retail's.
 */
void UpdateFrontEndState(s32 tickCount) {
    s32 i;
    f32 delta = (g_use60HzUpdate == 0) ? (1.0f / 30.0f) : (1.0f / 60.0f);
    FrontEndState *item = g_frontEndState;
    u8 phase;
    u8 prevPhase;

    {
        f32 promptScale = item->promptScale;
        if (promptScale > (24.0f * PI_F)) {
            item->promptScale = promptScale - (24.0f * PI_F);
        }
    }

    for (i = 0; i < tickCount; i++) {
        u16 angle = item->scrollPhase;
        s32 result;

        angle += 1;
        item->scrollPhase = angle;
        if (angle >= 0x780) {
            item->scrollPhase = 0;
        }

        if (i > 0) {
            g_padStatus = UpdatePadSystem(0);
        }

        phase = item->phase;
        result = g_frontEndPhaseHandlers[phase](item, g_padStatus, delta);

        /* Real disasm re-reads `item->phase` fresh for both the comparison
         * AND the prevPhase store below, rather than reusing the `phase`
         * local read above for the handler-table index - same "never
         * cache" pattern as elsewhere in this file. */
        if (result >= 0 && result != item->phase) {
            item->prevPhase = item->phase;
            item->phase = (u8) result;
            item->initialized = 0;
            item->xHeld = 0;
        }

        phase = item->phase;
        if (phase != FRONT_END_PHASE_FIRST_BOOT) {
            if (item->xHeld != 0) {
                if (item->helpOverlayHandle == NULL) {
                    s32 mask = (phase == FRONT_END_PHASE_OPTIONS_MENU) ? 6 : 0;
                    item->helpOverlayHandle = SetupHelpPopupWidget(mask, -1, GetResourceSlot(9));
                }
            } else if (item->helpOverlayHandle != NULL) {
                ReleasePadTriggerPopupRecord(item->helpOverlayHandle);
                item->helpOverlayHandle = NULL;
            }
        }

        UpdateActiveWidgetRecords(g_padStatus->trg, delta);
        UpdateActivePadTriggerPopupRecords(g_padStatus->trg, delta);

        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            AdvanceScreenFadeOverlay(&g_screenFadeOverlay, delta);
        }
        if (g_fadeState.phase != 0) {
            UpdateFadeState(&g_fadeState, delta);
        }
    }

    ResetRenderState();
    SetTextRenderState();

    phase = item->phase;
    switch (phase) {
    case FRONT_END_PHASE_LOAD_SEQUENCE:
        DrawLoadingScreenBackground(item);
        break;
    case FRONT_END_PHASE_TITLE_SCREEN:
        DrawTitleScreenBackground(item);
        break;
    case FRONT_END_PHASE_MAIN_MENU:
        DrawMainMenuBackground(item);
        break;
    case FRONT_END_PHASE_OPTIONS_MENU:
        DrawOptionsBackground(item);
        break;
    /* Real disasm's jump-table entries resolve to case bodies laid out in
     * this exact order (0, 2, 3, 4, 8, 5) - case 8's tiny body (just an
     * addi/addi/bl) physically sits BETWEEN case 4's and case 5's, not
     * after case 5 in source numeric order - so the switch's own case
     * order here matches retail's real source order, not ascending value
     * order. */
    case FRONT_END_PHASE_LANGUAGE_SETTING:
        DrawLanguageSelectBackground(item);
        break;
    case FRONT_END_PHASE_AWAIT_SAVE_SLOT_SELECT_LOAD:
        prevPhase = item->prevPhase;
        DrawAwaitSaveSlotSelectLoadBackground(item, prevPhase);
        break;
    default:
        break;
    }

    DrawActiveWidgetRecords();
    DrawActivePadTriggerPopupRecords();

    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 0);
    if (item->movie != NULL) {
        DrawMovieFrame(item->movie);
        if (item->textWindow != NULL) {
            InitTextRenderState(item->textWindow);
        }
    }
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);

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

/* FlushTextureCacheEntry's real signature is the 3-arg
 * (void *entry, s32 value, s32 flags) form (game/FlushMessageTextureCacheEntry.h)
 * - this file's own calls pass 4 distinct pieces (entry, srcPtr, size,
 * flags) instead, a 3rd inconsistent calling convention on top of the
 * 2 already documented as an unresolved oddity in that function's own
 * comment (raw_bytes_match 13/61, flagged there for a future pass).
 * Kept local rather than switching to the shared header. */


/* Real 4-argument call shape confirmed via THIS function's own disasm:
 * r3(entry)/r4(srcPtr)/r5(size)/r6(flags) are ALL populated at every one
 * of this function's 5 call sites, with no gaps - a 3rd, independent data
 * point beyond the 2 already-documented-as-inconsistent caller shapes in
 * game/FlushMessageTextureCacheEntry.c's own comment (that file's
 * canonical 3-arg `(entry, value, flags)` declaration matches neither this
 * shape nor its own 2 real Message.c callers, which use yet another
 * r4/r5-only shape skipping r3 entirely - a genuinely unresolved,
 * already-flagged ABI puzzle, not solved here). Declared function-local
 * (shadowing the canonical 3-arg extern) purely to reproduce THIS
 * function's own real register-per-argument shape, matching this
 * project's established convention for a locally-observed call
 * convention that conflicts with a shared declaration elsewhere (see
 * game/GameBoot.c's own FlushTextRingSegment1/2 shadow declarations). */

/**
 * @note Address: 0x80024C5C
 * @note Size: 0xCC
 * @note Match: 100.00% (fuzzy)
 *
 * game/GameBoot.c's BOOT_STAGE_SPLASH_EXIT handler: starts the
 * full-screen fade from opaque to transparent black on g_screenFadeOverlay
 * once RunBootSequence advances past the boot splash.
 *
 * Remaining gap: retail keeps `colorStart`'s first word in callee-saved r31
 * (0x10 larger frame, extra save/restore) and computes both argument
 * addresses before the copy - the same residual as
 * game/InitFrontEndState.c. Swapping the declaration or copy
 * order makes it worse.
 */
void StartBootSplashExitFade(void) {
    AlignedColor4f colorStart = {{0.0f, 0.0f, 0.0f, 1.0f}};
    AlignedColor4f colorEnd = {{0.0f, 0.0f, 0.0f, 0.0f}};

    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, SCREEN_FADE_OVERLAY_KIND_VISUAL, &colorStart.c, &colorEnd.c, 0.5f, 0.5f);
    g_screenFadeOverlay.flags |= 1;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;
}

 /* not yet independently landed */

/* Real name/signature confirmed via game/DrawOffsetQuad.c's own landed
 * body - was previously declared as a 3rd "texOffsetY" argument, but the
 * real function only ever adds this onto y0/y1 alongside the position
 * writes, nowhere near the u/v writes; it's a Y POSITION offset, not a
 * texture-coordinate one. Also the 2nd argument is a GX depth-sort value
 * (matches every sibling call in that file), not a "scale". */

/**
 * @note Address: 0x80024BA0
 * @note Size: 0xBC
 * @note Match: 100.00% (fuzzy)
 *
 * game/GameBoot.c's BOOT_STAGE_UNKNOWN_9 handler: arms g_screenFadeOverlay
 * as a fade from transparent to opaque black, the same kind-2 setup as
 * game/FrontEndAwaitSaveSlotSelectLoad.c. BOOT_STAGE_FINAL_LOAD then
 * polls its elapsed/duration timer to end the boot sequence. The fade
 * covers the idle language-select menu, which game/GameBoot.c draws every
 * frame in every stage but BOOT_STAGE_SPLASH.
 *
 * Remaining gap: retail loads 0.5f/0.1f before the r30 save in
 * the prologue; this compile loads them after it.
 */
void StartBootFinalLoadFade(void) {
    AlignedColor4f colorStart = {{0.0f, 0.0f, 0.0f, 0.0f}};
    AlignedColor4f colorEnd = {{0.0f, 0.0f, 0.0f, 1.0f}};

    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, SCREEN_FADE_OVERLAY_KIND_TIMER, &colorStart.c, &colorEnd.c, 0.5f, 0.1f);
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
}

/**
 * @note Address: 0x80024858
 * @note Size: 0x348
 *
 * Front-end phase 0: the boot loading screens. Three rounds of: fade in,
 * hold for waits[cursor] seconds (Start skips once a save is loaded),
 * fade out, then fade back in for the next round; after the ninth step it
 * hands over to the title screen.
 */
s32 RunFrontEndLoadSequence(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds) {
    f32 waits[3] = {5.0f, 5.0f, 5.0f};

    switch (item->initialized) {
    case 0:
        StartBootSplashExitFade();
        item->cursor = 0;
    case 5:
    case 10:
        item->promptScale = 0.0f;
        item->initialized++;
        break;

    case 1:
        item->promptScale += elapsedSeconds;
        if (item->promptScale > waits[item->cursor]
            || (g_bootSaveLoaded && (pad->held & PAD_BUTTON_START))) {
            item->initialized++;
        }
        break;

    case 6:
    case 11:
        item->promptScale += elapsedSeconds;
        if (item->promptScale > waits[item->cursor]
            || (g_bootSaveLoaded && (pad->held & PAD_BUTTON_START))) {
            item->initialized++;
        }
        break;

    case 2:
    case 7:
    case 12:
        StartBootFinalLoadFade();
        item->initialized++;
    case 3:
    case 8:
    case 13:
        if (g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration) {
            item->initialized++;
            item->promptScale = 0.0f;
        }
        break;

    case 4:
    case 9:
    case 14:
        item->promptScale += elapsedSeconds;
        if (item->promptScale >= 1.0f) {
            StartBootSplashExitFade();
            if (item->initialized >= 9) {
                return FRONT_END_PHASE_TITLE_SCREEN;
            }
            item->cursor++;
            item->initialized++;
        }
        break;
    }
    return -1;
}

/**
 * @note Address: 0x80024850
 * @note Size: 0x8
 * @note Match: 100% (fuzzy)
 *
 * FRONT_END_PHASE_FORWARD_TO_TITLE_SCREEN of g_frontEndPhaseHandlers - see
 * game/FrontEndPhases.c's own top comment for the full phases 1/4/5
 * identification writeup. Trivial: always forwards straight to
 * FRONT_END_PHASE_TITLE_SCREEN (UpdateTitleScreenState's post-confirm delay). No
 * confirmed entry point into this phase has been found yet.
 */
s32 FrontEndForwardToTitleScreen(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds) {
    return FRONT_END_PHASE_TITLE_SCREEN;
}

/**
 * @note Address: 0x8002478C
 * @note Size: 0xC4
 * @note Match: 100.00% (fuzzy)
 *
 * Phase 2 of g_frontEndPhaseHandlers (game/FrontEndPhases.c) - was named
 * "ConfirmMainMenuSelection" from an earlier, incomplete reading (only its
 * reachability from UpdateMainMenuState's PAD_BUTTON_B "quick start"
 * shortcut had been traced). Renamed once its OTHER, primary entry point
 * was found: RunFrontEndLoadSequence (phase 0) itself transitions
 * here once its own internal loading-progress-bar sequence completes (its
 * step counter, `item`'s own byte 2, reaching 9) - i.e. THIS is the real
 * "press START to continue" title-screen gate the user remembered seeing
 * right after the boot/loading sequence and before the interactive 3-item
 * main menu, resolving the long-open "where's the title screen" investigation
 * (see kero_mainloop_exoskeleton memory for the full prior trail).
 *
 * Reuses the exact same front-end state as UpdateMainMenuState
 * (FrontEndState) - byte 2 (`initialized`) is reset
 * to 0 by this state machine's own outer dispatcher (UpdateFrontEndState,
 * .text:0x80024D28, not yet ported) every time the current phase changes,
 * so it doubles here as "just entered this phase" exactly like it does for
 * UpdateMainMenuState. On a fresh entry, starts ambient sound channel 0 and
 * resets `promptScale` (offset 0x4) to `0.0f`.
 *
 * Every frame after that, `promptScale` grows by real elapsed time
 * (`elapsedSeconds`) - this is the confirmed source of the continuous
 * sinusoidal "Press Start" pulse the user remembered: this phase's own
 * still-unported DRAW routine (case 2 of UpdateFrontEndState's
 * draw switch, .text:0x80024FD8-0x80025134) computes
 * `0.05f * sin(2.0f * promptScale) + 1.0f` every single
 * frame (no gating condition at all, unlike the analogous one-shot
 * computation in the main-menu's own draw case) and uses it to scale a
 * decorative quad about its own center - the literal grow/shrink breathing
 * effect. `UpdateFrontEndState`'s own outer loop separately wraps
 * `promptScale` by 24*pi (.sdata2:0x8029CC18) whenever it grows past that,
 * keeping the sine's argument bounded during an arbitrarily long idle title
 * screen without ever visibly resetting the animation (24*pi is exactly 24
 * whole periods of `sin(2x)`).
 *
 * PAD_BUTTON_START (checked as `pad->trg`, i.e. pressed THIS frame) plays
 * the "confirm" SFX (0x179), clears `initialized` back to 0 (so the NEXT
 * time this phase is entered - e.g. after backing out of the main menu with
 * PAD_BUTTON_B - it resets `promptScale` again, restarting the pulse from
 * its dimmest point) and returns phase 3 (`UpdateMainMenuState`, the
 * interactive cursor menu) - `promptScale` itself is deliberately left as-is
 * across this transition, so the main menu's own draw case's one-shot
 * pulse-quad computation picks up and freezes the SAME box already mid-
 * pulse rather than visibly snapping it, matching the 2 screenshots'
 * confirmed identical background.
 *
 * If PAD_BUTTON_START is never pressed, `promptScale` (never reset by
 * anything else in this branch) reaches 30 after 30 real seconds of
 * showing this screen -
 * at which point this function auto-starts a new game itself
 * (`SeedNewGameRandomOrder`+`StartNewGameSetup`, the exact same pair
 * UpdateMainMenuState's own PAD_BUTTON_B shortcut eventually reaches via
 * this same phase) and resets `promptScale` back to the minimum - a classic
 * GameCube-era attract-mode/idle-timeout fallback, not documented anywhere
 * before this. This single function is genuinely reused for 2 real
 * purposes depending purely on which phase transitioned into it (a fresh
 * boot's loading-complete hand-off, or the main menu's own "back"/quick-
 * start shortcut) - both share the identical "show this decorative pulse,
 * wait for START or a 30s timeout" behavior, so one function correctly
 * covers both call sites without any special-casing.
 *
 * CONFIRMED 2026-09-10: this really is THE attract-mode trigger, not just
 * an analogous mechanism - `StartNewGameSetup` is the ONLY function in the
 * whole game that sets `g_pendingPlayMode = 1`, the byte game/NowLoadingState.c's own
 * router switches on to reach `GAME_STATE_ATTRACT_MODE` (formerly named
 * `GAME_STATE_SUDDEN_DEATH`, renamed once the user confirmed from having
 * played retail Ribbit King that this is really its single-player,
 * unmotivated-random-shots "DEMO"-watermarked attract loop - see
 * include/game/GameState.h's own updated enum comment for the full
 * writeup). PAD_BUTTON_A on the main menu's "Start a game"/"Delete a saved
 * game" items never reaches this branch at all (see game/FrontEndState.h's
 * own writeup) - so THIS 30-second idle timeout, and the PAD_BUTTON_B
 * quick-start shortcut that funnels into it, are the only 2 ways attract
 * mode is ever entered.
 */
s32 UpdateTitleScreenState(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds) {
    if (item->initialized == 0) {
        SetAmbientSoundChannel(0, 1);
        item->promptScale = 0.0f;
        item->initialized = 1;
    }

    if (pad->trg & PAD_BUTTON_START) {
        PlayUISound(0x179);
        item->initialized = 0;
        return FRONT_END_PHASE_MAIN_MENU;
    }

    item->promptScale += elapsedSeconds;
    if (item->promptScale > 30.0f) {
        SeedNewGameRandomOrder();
        StartNewGameSetup();
        item->promptScale = 0.0f;
    }

    return -1;
}

/**
 * @note Address: 0x800245C4
 * @note Size: 0x1C4
 *
 * The main menu: B jumps straight to the title screen, A picks the
 * highlighted item (the first two load a save slot, the third opens the
 * options), up and down move the cursor, and each item's highlight eases
 * toward the cursor. See game/FrontEndState.h for how it is reached.
 *
 * NonMatching: register numbering only (the highlight loop's index and
 * item pointer swap r3/r4).
 */
s32 UpdateMainMenuState(FrontEndState *menuState, PadSlot *pad, f32 elapsedSeconds) {

    s32 cursorDelta;
    s32 newCursor;
    f32 step;
    s32 i;

    cursorDelta = 0;

    if (menuState->initialized == 0) {
        menuState->promptScale = 0.0f;
        menuState->xHeld = 0;
        menuState->cursorScale[0] = 1.0f;
        menuState->cursorScale[1] = menuState->cursorScale[2] = 0.0f;
        menuState->cursor = 0;
        menuState->initialized = 1;
    }

    if (pad->held != 0) {
        menuState->promptScale = 0.0f;
    }

    if (pad->held & PAD_BUTTON_X) {
        menuState->xHeld = 1;
        return -1;
    }
    menuState->xHeld = 0;

    if (pad->trg & PAD_BUTTON_B) {
        /* cursor-independent "quick start a new game" shortcut - see this
         * function's own header comment. */
        PlayUISound(0x17B);
        return FRONT_END_PHASE_TITLE_SCREEN;
    }

    if (pad->trg & PAD_BUTTON_A) {
        /* confirm the highlighted item. */
        PlayUISound(0x179);
        /* The (s32) casts on both branches are load-bearing, not decoration:
         * MWCC computes an un-cast `cond ? FRONT_END_PHASE_AWAIT_SAVE_SLOT_SELECT_LOAD
         * : FRONT_END_PHASE_OPTIONS_MENU` as having FrontEndPhase's own enum type (despite
         * both enumerators being plain `int` per the C standard), which
         * disables the adjacent-integer-values optimization retail's own
         * compile uses here (`subi/srwi/addi` computing 4+(cursor<2) directly)
         * in favor of a bulkier branch-based li/cmplwi/bge/li sequence -
         * confirmed via a real rebuild + raw_bytes_match regression (13 extra
         * mismatching bytes) the first time this was written without the
         * casts. Casting each branch back to `s32` restores the exact
         * original byte-identical codegen. */
        return (menuState->cursor < 2) ? (s32) FRONT_END_PHASE_AWAIT_SAVE_SLOT_SELECT_LOAD : (s32) FRONT_END_PHASE_OPTIONS_MENU;
    }

    if (pad->trg & (PAD_SYNTH_STICK_UP | PAD_BUTTON_UP)) {
        cursorDelta = -1;
    }
    if (pad->trg & (PAD_SYNTH_STICK_DOWN | PAD_BUTTON_DOWN)) {
        cursorDelta += 1;
    }

    if (cursorDelta != 0) {
        newCursor = menuState->cursor + cursorDelta;
        if (newCursor >= 0 && newCursor < 3) {
            menuState->cursor = (u8) newCursor;
            PlayUISound(0x177);
        }
    }

    step = elapsedSeconds * 2.0f;

    for (i = 0; i < 3; i++) {
        if (menuState->cursor == i) {
            GrowHighlight(&menuState->cursorScale[i], step);
        }
        if (menuState->cursor != i) {
            ShrinkHighlight(&menuState->cursorScale[i], step);
        }
    }

    return -1;
}

/* Real 30-second real-time idle threshold (.sdata2:0x8029CC0C, confirmed
 * float 30.0f) - see this function's own comment. */

/**
 * @note Address: 0x800243EC
 * @note Size: 0x1D8
 * @note Match: 100% (fuzzy)
 *
 * The interactive language-select menu shown right after the boot splash:
 * a 2-way toggle seeded from the current language through the code table
 * {0xFF, 0, 1}, with wraparound, a confirm button and a highlight-scale
 * animation per choice. See LanguageMenuState (game/LanguageMenu.h).
 * Returns 0 while still running, 1 once confirmed.
 *
 * The toggle really is 2-way: the wraparound uses immediate 2s, not a
 * loaded language count, although the asset data carries a full EFIGS
 * preview-sentence table (g_languagePreviewStrings) indexed by `cursor`.
 */
s32 UpdateLanguageSelectMenu(PadSlot *pad, LanguageMenuState *menuState, f32 elapsedSeconds) {
    u8 codes[3] = {0xFF, 0x00, 0x01};
    s32 cursor = menuState->cursor;

    if (menuState->state == 0) {
        cursor = menuState->cursor = codes[g_gameSettings.language];
        menuState->highlightScale = 1.0f;
        menuState->unk_02 = 0;
        menuState->choiceScales[0] = 0.0f;
        menuState->choiceScales[1] = 0.0f;
        menuState->state += 1;
    }

    if (menuState->state == 1) {
        f32 step = 5.0f * elapsedSeconds;
        u32 trg;
        s32 i;

        for (i = 0; i < 2; i++) {
            if (menuState->cursor == i) {
                menuState->choiceScales[i] += step;
            } else {
                menuState->choiceScales[i] -= step;
            }
            if (menuState->choiceScales[i] > 1.0f) {
                menuState->choiceScales[i] = 1.0f;
            }
            if (menuState->choiceScales[i] < 0.0f) {
                menuState->choiceScales[i] = 0.0f;
            }
        }

        trg = pad->trg;
        if (trg & PAD_BUTTON_A) {
            menuState->cursor = cursor;
            menuState->state += 1;
        } else {
            /* Either the D-pad or the stick moves the cursor - see
             * PadSynthDirBits (game/GameSystem.h). */
            if (trg & (PAD_BUTTON_UP | PAD_SYNTH_STICK_UP)) {
                cursor--;
            }
            if (trg & (PAD_BUTTON_DOWN | PAD_SYNTH_STICK_DOWN)) {
                cursor++;
            }
            if (cursor != menuState->cursor) {
                while (cursor < 0) {
                    cursor += 2;
                }
                while (cursor >= 2) {
                    cursor -= 2;
                }
                menuState->cursor = cursor;
            }
        }
    } else if (menuState->state == 2) {
        return 1;
    }
    return 0;
}

/* PlayUISound's real 1-arg signature (a sound-id-keyed UI SFX trigger) is
 * already confirmed elsewhere in the project (game/OpPlayUISound.c,
 * also used identically by game/OptionsMenu.c). */

/**
 * @note Address: 0x8002420C
 * @note Size: 0x1E0
 *
 * Phase 8: the Options-menu-reachable "change language" screen - confirmed
 * via disasm to embed ANOTHER instance of the exact same
 * UpdateLanguageSelectMenu widget the one-time boot prompt uses (see
 * game/LanguageSelectMenu.c), proving that widget is genuinely a shared,
 * reusable component, not boot-only. On confirm, maps the widget's 0/1
 * cursor through its own local {1, 2} codes array into the real active-
 * language byte `g_gameSettings.language` - falling back to 1 if the mapped value
 * isn't 1 or 2 (a real sanity check, not a guess: both branches confirmed
 * via disasm) - applies it via the already-confirmed
 * SetLanguageStringTables, starts a brief "applying" screen-fade overlay
 * transition (phase 2), then waits for it to finish before returning to
 * phase 7 (the shared idle/entry phase). The `initialized` field doubles as
 * the phase-8-local sub-state (0=first entry, 1=selecting, 2=applying);
 * dispatch on it is an if/else-if chain with one shared `return -1`. */
s32 UpdateLanguageSettingScreen(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds) {
    u8 codes[2] = {1, 2};

    if (item->initialized == 0) {
        item->promptScale = 0.0f;
        item->xHeld = 0;
        item->initialized = 1;
        ConfigurePadRepeatState(1, 0xF, 0x14, 0xF);
    }

    if (item->initialized == 1) {
        if (UpdateLanguageSelectMenu(pad, &item->languageMenu, elapsedSeconds) != 0) {
            s32 mapped = codes[item->languageMenu.cursor];
            if (mapped == GAME_LANGUAGE_ENGLISH || mapped == GAME_LANGUAGE_SPANISH) {
                g_gameSettings.language = mapped;
            } else {
                g_gameSettings.language = GAME_LANGUAGE_ENGLISH;
            }
            SetLanguageStringTables(g_gameSettings.language);
            InitResourceSlotTable();
            ResetResourceRecordManager(4);
            ResetPadTriggerRecordManager(8);
            StartBootFinalLoadFade();
            item->initialized += 1;
        }
    } else if (item->initialized == 2) {
        ConfigurePadRepeatState(1, 0xF, 0xA, 5);
        if (g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration) {
            return FRONT_END_PHASE_ENTRY;
        }
    }
    return -1;
}

/**
 * @note Address: 0x80023A8C
 * @note Size: 0x780
 *
 * The sound options menu: B restores the saved settings and leaves (back
 * to Hole Preview when it came from there), A saves the edited ones, up
 * and down move the row cursor, left and right edit the cursor's row
 * (stereo/mono, BGM and SE volume, row 3's toggle, controller type) with
 * live previews. Every frame the rows' and choices' highlights ease
 * toward their targets and the cursor blink advances.
 *
 * NonMatching: register numbering only (the highlight loop's index and
 * row pointer swap r3/r4).
 */
s32 UpdateSoundOptionsMenu(FrontEndState *menuState, PadSlot *pad, f32 elapsedSeconds) {

    s32 rowDelta;
    s32 playSound;
    s32 i;

    rowDelta = 0;

    if (menuState->initialized == 0) {
        menuState->xHeld = 0;
        menuState->rowScale[0] = 1.0f;
        menuState->rowScale[1] = menuState->rowScale[2] = menuState->rowScale[3] = menuState->rowScale[4] = 0.0f;
        menuState->stereoMono = (u8) (g_gameSettings.soundModeOffset & 1);
        menuState->toggle28 = (u8) ((g_gameSettings.soundModeOffset >> 2) & 1);
        menuState->bgmVolume = g_gameSettings.bgmVolume;
        menuState->seVolume = g_gameSettings.seVolume;
        menuState->controllerType = g_gameSettings.controllerType;

        memset(&menuState->stereoMonoScale, 0, 0x24);
        menuState->stereoMonoScale[!menuState->stereoMono] = 1.0f;
        menuState->toggle28Scale[!menuState->toggle28] = 1.0f;
        menuState->controllerTypeScale[menuState->controllerType] = 1.0f;

        menuState->cursor = 0;
        menuState->blinkPhase = 0;
        menuState->blinkTimer = 0;
        menuState->initialized = 1;
    }

    if (pad->held & PAD_BUTTON_X) {
        menuState->xHeld = 1;
        return -1;
    }
    menuState->xHeld = 0;

    if (pad->trg & PAD_BUTTON_B) {
        /* back: re-sync the live audio engine to the still-saved settings
         * (discarding any in-progress row edits, which only ever touched
         * menuState's own copy), then leave - resuming Hole Preview
         * directly if that's genuinely where we came from. */
        ForwardOneArgToSetSoundModeByte((g_gameSettings.soundModeOffset & 1) ^ 1);
        SetBgmVolume(g_gameSettings.bgmVolume);
        SetSeVolume(g_gameSettings.seVolume);
        PlayUISound(0x17B);
        if (g_prevGameStateIndex == GAME_STATE_HOLE_PREVIEW) {
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = GAME_STATE_HOLE_PREVIEW;
            return -1;
        }
        return FRONT_END_PHASE_MAIN_MENU;
    }

    if (pad->trg & PAD_BUTTON_A) {
        /* confirm: commit every edited row into the real settings blob. */
        if (menuState->stereoMono != 0) {
            g_gameSettings.soundModeOffset |= 1;
        } else {
            g_gameSettings.soundModeOffset &= ~1;
        }
        if (menuState->toggle28 != 0) {
            g_gameSettings.soundModeOffset |= 4;
        } else {
            g_gameSettings.soundModeOffset &= ~4;
        }
        g_gameSettings.bgmVolume = menuState->bgmVolume;
        g_gameSettings.seVolume = menuState->seVolume;
        g_gameSettings.controllerType = menuState->controllerType;
        PlayUISound(0x179);
        return FRONT_END_PHASE_MAIN_MENU;
    }

    if (pad->trg & (PAD_SYNTH_STICK_UP | PAD_BUTTON_UP)) {
        rowDelta = -1;
    }
    if (pad->trg & (PAD_SYNTH_STICK_DOWN | PAD_BUTTON_DOWN)) {
        rowDelta += 1;
    }

    if (rowDelta != 0) {
        rowDelta += menuState->cursor;
        if (rowDelta >= 0 && rowDelta < 5) {
            menuState->blinkPhase = 1;
            menuState->blinkTimer = 0x14;
            menuState->cursor = rowDelta;
            PlayUISound(0x177);
        }
    } else {
        if (pad->trg & (PAD_SYNTH_STICK_LEFT | PAD_BUTTON_LEFT)) {
            rowDelta -= 1;
        }
        if (pad->trg & (PAD_SYNTH_STICK_RIGHT | PAD_BUTTON_RIGHT)) {
            rowDelta += 1;
        }

        if (rowDelta != 0) {
            playSound = -1;
            switch (menuState->cursor) {
            case 0:
                if (rowDelta < 0) {
                    if (menuState->stereoMono == 0) {
                        menuState->stereoMono = 1;
                        ForwardOneArgToSetSoundModeByte(0);
                        playSound = 0x184;
                    }
                } else if (menuState->stereoMono == 1) {
                    menuState->stereoMono = 0;
                    ForwardOneArgToSetSoundModeByte(1);
                    playSound = 0x184;
                }
                break;
            case 1:
                if (rowDelta < 0) {
                    if (menuState->bgmVolume != 0) {
                        menuState->bgmVolume -= 1;
                        SetBgmVolume(menuState->bgmVolume);
                        playSound = 0x184;
                    }
                } else if (menuState->bgmVolume < 3) {
                    menuState->bgmVolume += 1;
                    SetBgmVolume(menuState->bgmVolume);
                    playSound = 0x184;
                }
                break;
            case 2:
                if (rowDelta < 0) {
                    if (menuState->seVolume != 0) {
                        menuState->seVolume -= 1;
                        SetSeVolume(menuState->seVolume);
                        playSound = 0x184;
                    }
                } else if (menuState->seVolume < 3) {
                    menuState->seVolume += 1;
                    SetSeVolume(menuState->seVolume);
                    playSound = 0x184;
                }
                break;
            case 3:
                if (rowDelta < 0) {
                    if (menuState->toggle28 != 1) {
                        playSound = 0x184;
                        menuState->toggle28 = 1;
                    }
                } else if (menuState->toggle28 == 1) {
                    playSound = 0x184;
                    menuState->toggle28 = 0;
                }
                break;
            case 4:
                if (rowDelta < 0) {
                    if (menuState->controllerType != 0) {
                        playSound = 0x184;
                        menuState->controllerType -= 1;
                    }
                } else if (menuState->controllerType < 2) {
                    playSound = 0x184;
                    menuState->controllerType += 1;
                }
                break;
            }
            if (playSound >= 0) {
                PlayUISound(playSound);
            }
        }
    }

    elapsedSeconds *= 2.0f;

    for (i = 0; i < 5; i++) {
        if (menuState->cursor == i) {
            GrowHighlight(&menuState->rowScale[i], elapsedSeconds);
        }
        if (menuState->cursor != i) {
            ShrinkHighlight(&menuState->rowScale[i], elapsedSeconds);
        }
    }

    StepHighlight(&menuState->stereoMonoScale[0], menuState->stereoMono == 1, elapsedSeconds);
    StepHighlight(&menuState->stereoMonoScale[1], menuState->stereoMono == 0, elapsedSeconds);
    StepHighlight(&menuState->toggle28Scale[0], menuState->toggle28 == 1, elapsedSeconds);
    StepHighlight(&menuState->toggle28Scale[1], menuState->toggle28 == 0, elapsedSeconds);
    StepHighlight(&menuState->controllerTypeScale[0], menuState->controllerType == 0, elapsedSeconds);
    StepHighlight(&menuState->controllerTypeScale[1], menuState->controllerType == 1, elapsedSeconds);
    StepHighlight(&menuState->controllerTypeScale[2], menuState->controllerType == 2, elapsedSeconds);

    if (menuState->blinkTimer != 0) {
        if (--menuState->blinkTimer == 0) {
            if (++menuState->blinkPhase > 2) {
                menuState->blinkPhase = 0;
            } else {
                menuState->blinkTimer = 0xF;
            }
        }
    }

    return -1;
}

/* CONFIRMED via direct DOL byte read - see game/FrontEndAwaitSaveSlotSelectLoad.c's
 * own identical-call-site comment for the full byte dump/analysis: {0,0,0,0}. */
/* CONFIRMED via direct DOL byte read - see game/FrontEndAwaitSaveSlotSelectLoad.c's
 * own comment: {0, 0, 0, 1.0f, 5.0f, 5.0f, 5.0f, 0.0f} (first 3 as the s32
 * args read here, rest as f32 - likely read internally by SetScreenFadeOverlayThresholds
 * through the `d` pointer both call sites pass this same array as). */

/**
 * @note Address: 0x80023958
 * @note Size: 0x134
 * @note Match: 100% (fuzzy)
 *
 * FRONT_END_PHASE_AWAIT_SAVE_SLOT_SELECT_LOAD of g_frontEndPhaseHandlers - see
 * game/FrontEndPhases.c's own top comment for the full phases 1/4/5
 * identification writeup. CONFIRMED reachable (corrected 2026-09-12 - an
 * earlier pass here and in game/FrontEndPhases.c had this as "no confirmed
 * entry point found yet"): game/FrontEnd.c's own exhaustive
 * return-value enumeration across all 10 g_frontEndPhaseHandlers entries
 * found `UpdateMainMenuState`'s own `(cursor < 2) ? 5 : 4` return
 * (UpdateMainMenuState) is the sole real producer of
 * this phase. Arms g_screenFadeOverlay as a non-visual timer
 * (SCREEN_FADE_OVERLAY_KIND_TIMER), the same setup as
 * game/OptionsLanguageSetting.c's phase 8, then waits for that elapsed/duration timer to complete before
 * queuing a transition to
 * g_gameStates index 11 or 21 depending on the front-end state's own byte 3 - both
 * indices hold byte-identical init/update/exit function pointers
 * (InitSaveSlotSelectState/UpdateSaveSlotSelectState/ExitSaveSlotSelectState,
 * confirmed via a raw dump of the g_gameStates table itself). Keeps
 * returning -1 (stay) throughout, including after queuing the transition -
 * the actual state change happens via MainLoop's own pending-transition
 * flag, not this phase's return value.
 */
s32 FrontEndAwaitSaveSlotSelectLoad(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds) {
    if (item->initialized == 0) {
        StartBootFinalLoadFade();
        item->initialized = 1;
    }

    if (g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration) {
        switch (item->cursor) {
        case 0:
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = GAME_STATE_SAVE_SLOT_SELECT;
            break;
        case 1:
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = GAME_STATE_SAVE_SLOT_DELETE;
            break;
        }
    }

    return -1;
}

/* PlayUISound's real 1-arg signature (a sound-id-keyed UI SFX trigger) is
 * already confirmed elsewhere in the project (game/OpPlayUISound.c).
 * SetSeVolume/SetBgmVolume (per-value SE/BGM volume setters, matching this
 * function's own bgmVolume/seVolume row handlers) and ForwardOneArgToSetSoundModeByte (a
 * stereo/mono mode setter) are not yet independently landed - declared
 * locally here with the exact 1-arg shape retail's own disasm shows at
 * every call site in this function. ForwardOneArgToSetSoundModeByte itself is already
 * confirmed (game/StereoMonoModeThunk.c, byte-exact) to take NO real
 * argument - its callers' own r3 setup is dead, the same K&R-dead-argument
 * shape as GameBoot.c's FlushTextRingSegment1/2 calls (see that file's own
 * comment) - reproduced here as a real 1-arg call to match retail's bytes
 * (ForwardOneArgToSetSoundModeByte itself is now landed, game/StereoMonoModeThunk.c)
 * at this call site instead of the header's real void(void) signature. */

/**
 * @note Address: 0x80023928
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Resets the active language to 1 and refreshes the language string
 * tables to match.
 */
void ResetLanguageToDefault(void) {
    g_gameSettings.language = GAME_LANGUAGE_ENGLISH;
    SetLanguageStringTables(GAME_LANGUAGE_ENGLISH);
}

/**
 * @note Address: 0x8002391C
 * @note Size: 0xC
 * @note Match: 100.00% (fuzzy)
 *
 * Returns the selected text language (`g_gameSettings.language`).
 */
s32 GetLanguage(void) {
    return g_gameSettings.language;
}

/**
 * @note Address: 0x800238CC
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * Sets `g_gameSettings.language` to `language` if it's 1 or 2 (Japanese/
 * English?), else defaults to 1, then applies it via
 * SetLanguageStringTables.
 */
void SetGameLanguage(s32 language) {
    if (language == GAME_LANGUAGE_ENGLISH || language == GAME_LANGUAGE_SPANISH) {
        g_gameSettings.language = (u8) language;
    } else {
        g_gameSettings.language = GAME_LANGUAGE_ENGLISH;
    }
    SetLanguageStringTables(g_gameSettings.language);
}

/**
 * @note Address: 0x800237E8
 * @note Size: 0xE4
 * @note Match: 100% (fuzzy)
 *
 * Boot-splash-screen counterpart of DrawLanguageSelectMenu
 * (game/LanguageSelectMenuDraw.c) - called from game/GameBoot.c's own stage-0
 * draw branch with the same renderCtx-shaped scratch buffer (texture ID at
 * +8, confirmed identical convention). Same render-state reset sequence
 * (gradient quad, texture bind, render options, channel params, Tev setup,
 * flush) but draws exactly one quad (g_bootSplashRect) instead of the
 * language-menu's animated set - the static boot-splash background image.
 */
void DrawBootSplashBackground(TextureCacheEntry *cache) {
    DrawFullscreenGradientQuad(0xFF, 0xFF);
    BindTextTexture(cache->boundIndex);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    SetChannelParams(0, 9, 0, 1);
    SetChannelParams(2, 9, 0, 1);
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    FlushChannelState();
    DrawQuad(&g_bootSplashRect, 0x64);
}

/**
 * @note Address: 0x80023504
 * @note Size: 0x2E4
 * @note Match: 97.70% (fuzzy)
 *
 * Draws the language-select menu (see UpdateLanguageSelectMenu): each
 * choice's panel and label faded in by its highlight scale, each choice's
 * label graphic (the highlighted one pulsing with highlightScale, both
 * plain while `cursor` is the -1 "not yet set" sentinel), three decoration
 * quads and, once a choice is highlighted, that language's preview
 * sentence from g_languagePreviewStrings.
 *
 * NonMatching: retail loads DrawText's last float and builds the 0xFFFF
 * color before it loads the string pointer (arguments evaluated last to
 * first); none of the spellings tried (locals, order) changes that here.
 * The constants are retail's shared pool entries, declared extern const.
 */
void DrawLanguageSelectMenu(TextureCacheEntry *cache, LanguageMenuState *menuState) {
    s32 i;
    s32 cursor = menuState->cursor;
    u8 *blobPtr;
    u8 *sub;
    TexturedRect *bgRects;
    TexturedRect *choiceRects;

    DrawFullscreenGradientQuad(0xFF, 0xFF);
    BindTextTexture(cache->boundIndex);

    blobPtr = (u8 *) g_renderState.drawItemList;
    sub = (u8 *) ((DrawItemList *) blobPtr)->items;
    ((DrawItemRecord *) sub)->unk5 = 0;
    SetDrawItemList(NULL);
    SetDrawItemList(blobPtr);

    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    SetChannelParams(0, 9, 0, 1);
    SetChannelParams(2, 9, 0, 1);
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
    FlushChannelState();

    bgRects = g_languageSelectBgRects;
    choiceRects = g_languageSelectChoiceRects;

    {
        for (i = 0; i < 2; i++) {
            u32 highlight;

            DrawColoredQuad(&bgRects[i], 0x64, (u8) (s32) (255.0f * menuState->choiceScales[i]) | 0xFFFFFF00u);
            DrawColoredQuad(&choiceRects[i], 0x64, (u8) (s32) (127.0f * menuState->choiceScales[i] + 128.0f) | 0xFFFFFF00u);

            highlight = (u8) (s32) (255.0f * menuState->highlightScale) | 0xFFFFFF00u;
            if (cursor == -1) {
                DrawColoredQuad(&g_languageSelectCursorRects[i * 2 + 1], 1, 0xFFFFFFFFu);
            } else {
                DrawColoredQuad(&g_languageSelectCursorRects[i * 2 + (i != cursor)], 1, i == cursor ? highlight : 0xFFFFFFFFu);
            }
        }
    }

    DrawColoredQuad(&g_languageSelectDecorRects[0], 0x64, 0xFFFFFFFFu);
    DrawColoredQuad(&g_languageSelectDecorRects[1], 0x64, 0xFFFFFFFFu);
    DrawColoredQuad(&g_languageSelectDecorRects[2], 0x64, 0xFFFFFFFFu);

    if (cursor != -1) {
        SetFontAtlas(0);
        BindTextRenderState();
        DrawText(g_languagePreviewStrings[cursor], 0xFFFF, 1.0f, 320.0f, 400.0f);
    }
}

/* Real size 0x3CC (symbols.txt) - much bigger than one TexturedRect (16
 * bytes), so this is only the first entry of a larger table; the rest is
 * unconfirmed/unused by this function. */

/**
 * @note Address: 0x80022DEC
 * @note Size: 0x718
 *
 * Draws the sound options menu (input: UpdateSoundOptionsMenu): the
 * gradient and scrolling tiled background, the five row boxes with the
 * cursor's highlighted, the stereo/mono, BGM and SE volume, rumble and
 * controller-type choices (each drawn from g_soundOptionsRects as a
 * selected/unselected pair), and then either the chosen controller
 * type's six button icons (cursor on row 4) or the row's help text in
 * the current language.
 */
void DrawSoundOptionsMenu(FrontEndState *menuState) {
    s32 i;
    s32 offset;
    char *helpLine0;
    char *helpLine1;

    DrawFullscreenGradientQuad(0xA1D8E1FF, 0x33A5CBFF);
    BindTextTexture(menuState->entries[4].boundIndex);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    FlushChannelState();

    DrawTiledScrollBackground(&g_soundOptionsRects[0], 1, menuState->scrollPhase, 0x80, 0x40);
    DrawQuad(&g_soundOptionsRects[1], 1);

    for (i = 0, offset = 0; i < 5; i++) {
        DrawQuadOffsetY(&g_soundOptionsRects[menuState->cursor == i ? 0x24 : 0x25], 0x708, offset);
        offset += 0x30;
    }

    DrawQuad(&g_soundOptionsRects[4], 0x640);
    DrawQuad(&g_soundOptionsRects[5], 0x640);
    DrawQuad(&g_soundOptionsRects[6], 0x640);
    DrawQuad(&g_soundOptionsRects[7], 0x640);
    DrawQuad(&g_soundOptionsRects[8], 0x640);

    DrawQuadOffsetX(&g_soundOptionsRects[menuState->stereoMono != 0 ? 0x26 : 0x27], 0x708, 0);
    DrawQuadOffsetX(&g_soundOptionsRects[menuState->stereoMono == 0 ? 0x26 : 0x27], 0x708, 0x80);
    DrawQuad(&g_soundOptionsRects[menuState->stereoMono != 0 ? 0xD : 0xE], 0x640);
    DrawQuad(&g_soundOptionsRects[menuState->stereoMono == 0 ? 0xF : 0x10], 0x640);

    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
    FlushChannelState();

    DrawQuad(&g_soundOptionsRects[menuState->cursor == 1 ? 0x9 : 0xA], 0x708);
    DrawQuad(&g_soundOptionsRects[menuState->cursor == 2 ? 0xB : 0xC], 0x708);

    for (i = 0, offset = 0; i < 4; i++) {
        DrawQuadOffsetX(&g_soundOptionsRects[i == menuState->bgmVolume ? 0x11 : 0x12], 0x640, offset);
        DrawQuadOffsetX(&g_soundOptionsRects[i == menuState->seVolume ? 0x13 : 0x14], 0x640, offset);
        offset += 0x43;
    }

    DrawQuadOffsetX(&g_soundOptionsRects[menuState->toggle28 != 0 ? 0x28 : 0x29], 0x708, 0);
    DrawQuadOffsetX(&g_soundOptionsRects[menuState->toggle28 == 0 ? 0x28 : 0x29], 0x708, 0x80);
    DrawQuad(&g_soundOptionsRects[menuState->toggle28 != 0 ? 0x15 : 0x16], 0x640);
    DrawQuad(&g_soundOptionsRects[menuState->toggle28 == 0 ? 0x17 : 0x18], 0x640);

    DrawQuadOffsetX(&g_soundOptionsRects[menuState->controllerType == 0 ? 0x2A : 0x2B], 0x708, 0);
    DrawQuadOffsetX(&g_soundOptionsRects[menuState->controllerType == 1 ? 0x2A : 0x2B], 0x708, 0x56);
    DrawQuadOffsetX(&g_soundOptionsRects[menuState->controllerType == 2 ? 0x2A : 0x2B], 0x708, 0xAC);
    DrawQuad(&g_soundOptionsRects[menuState->controllerType == 0 ? 0x19 : 0x1A], 0x708);
    DrawQuad(&g_soundOptionsRects[menuState->controllerType == 1 ? 0x1B : 0x1C], 0x708);
    DrawQuad(&g_soundOptionsRects[menuState->controllerType == 2 ? 0x1D : 0x1E], 0x708);

    DrawQuad(&g_soundOptionsRects[0x2C], 0x708);
    DrawQuad(&g_soundOptionsRects[0x2D], 0x708);
    DrawQuad(&g_soundOptionsRects[0x22], 0x708);
    DrawQuad(&g_soundOptionsRects[0x23], 0x708);

    if (menuState->cursor == 4) {
        u8 *iconIndices = g_controllerIconIndices[menuState->controllerType];

        DrawQuad(&g_soundOptionsRects[0x2E], 0x640);
        DrawQuad(&g_soundOptionsRects[0x2F], 0x640);
        DrawQuad(&g_soundOptionsRects[0x30], 0x640);

        for (i = 0; i < 6; i++) {
            DrawQuadOffsetXY(&g_controllerIconRects[iconIndices[i]], 0x640, g_controllerIconPositions[i][0],
                             g_controllerIconPositions[i][1]);
        }
        return;
    }

    helpLine0 = NULL;
    helpLine1 = NULL;
    SetFontAtlas(0);

    switch (g_gameSettings.language) {
    case 1:
        helpLine0 = g_optionsHelpTextEn[menuState->cursor][0];
        helpLine1 = g_optionsHelpTextEn[menuState->cursor][1];
        break;
    case 2:
        helpLine0 = g_optionsHelpTextEs[menuState->cursor][0];
        helpLine1 = g_optionsHelpTextEs[menuState->cursor][1];
        break;
    case 3:
        helpLine0 = g_optionsHelpTextFr[menuState->cursor][0];
        helpLine1 = g_optionsHelpTextFr[menuState->cursor][1];
        break;
    case 4:
        helpLine0 = g_optionsHelpTextDe[menuState->cursor][0];
        helpLine1 = g_optionsHelpTextDe[menuState->cursor][1];
        break;
    case 5:
        helpLine0 = g_optionsHelpTextIt[menuState->cursor][0];
        helpLine1 = g_optionsHelpTextIt[menuState->cursor][1];
        break;
    }

    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);

    if (helpLine0 != NULL) {
        DrawTextGlyphs(0x1E6173FF, 90.0f, 358.0f, 1.0f, helpLine0, 0x12);
    }
    if (helpLine1 != NULL) {
        DrawTextGlyphs(0x1E6173FF, 90.0f, 382.0f, 1.0f, helpLine1, 0x12);
    }
}

/**
 * @note Address: 0x80022DB8
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Phase 6 of g_frontEndPhaseHandlers: runs exactly once on a genuine first
 * boot (`g_prevGameStateIndex == -1`, via `FrontEndEntry`'s
 * phase-0 path - the chain isn't fully traced from 0 to 6 yet). Sets a
 * byte flag and the default language, then returns to phase 7 (the same
 * "waiting" entry state) - a one-time default-language bootstrap, not a
 * menu selection itself.
 */
s32 FrontEndFirstBoot(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds) {
    g_gameSettings.language = GAME_LANGUAGE_ENGLISH;

    SetLanguageStringTables(GAME_LANGUAGE_ENGLISH);

    return FRONT_END_PHASE_ENTRY;
}

/* `g_frontEndPhaseHandlers` (.data:0x80166658, a 10-entry function-pointer
 * table found via a raw pointer scan of .data - NOT the language menu
 * despite `FrontEndFirstBoot` calling `SetLanguageStringTables`
 * below) is the real per-item "phase" dispatcher for state 0's front-end
 * screen (see `UpdateFrontEndState`, .text:0x80024D28, not yet
 * ported to real C): each frame it reads a byte holding the current phase
 * index (0-9), calls `g_frontEndPhaseHandlers[phase](item, ...)`, and moves
 * to whatever phase the handler returns (-1 = stay). `InitFrontEndState`
 * seeds the very first item's phase to 7 (`FrontEndEntry`,
 * .text:0x80025874, not yet ported - loads a shared LZ asset archive and
 * picks the phase to enter next based on `g_prevGameStateIndex`: -1 (first
 * boot) -> phase 0, 16/Attract Mode or 19/Hole Preview -> phase 2/4
 * respectively i.e. resume without replaying the front end, anything else ->
 * starts ambient channel 1 and enters phase 3 -
 * `UpdateMainMenuState` (LANDED game/MainMenuState.c, TRUE 100%) -
 * CONFIRMED BY THE USER (screenshot) to be the game's real main menu,
 * with its exact 3 items: "Start a game" (cursor 0), "Delete a saved
 * game" (cursor 1), "Options" (cursor 2). D-pad navigation (move SFX),
 * a confirm button (SFX + phase 2 or 4/5 depending on cursor - see
 * game/MainMenuState.h's own writeup) and a back button (SFX + phase 3
 * or 4 depending on cursor position), plus a smooth highlight-scale
 * animation toward the selected item. Also holds the PAD_BUTTON_X
 * held-Help-overlay mechanic the user remembered from "the title
 * screen" (see the TITLE SCREEN note below - this may be the same
 * screen).
 *
 * CORRECTED 2026-09-10 (an earlier pass here had this backwards): phase 2
 * (`UpdateTitleScreenState`, game/TitleScreenState.c, .text:0x8002478C) is
 * NOT reached by confirming "Start a game"/"Delete a saved game" - per
 * game/MainMenuState.h's own confirmed writeup, PAD_BUTTON_A on cursor 0/1
 * goes to phase 5 (the save-slot-select loading gate) instead, a totally
 * separate path. Phase 2 is reached only 2 ways: the fresh-boot "press
 * START to continue" title gate (phase 0's loading-complete hand-off), and
 * `UpdateMainMenuState`'s own PAD_BUTTON_B "quick start" shortcut
 * (cursor-independent). Phase 2 itself never unconditionally starts a
 * game - it waits for PAD_BUTTON_START (-> phase 3, the interactive main
 * menu) and only calls `SeedNewGameRandomOrder`+`StartNewGameSetup`
 * (.text:0x800987B8/0x800985CC, not yet ported) once `g_titlePromptTimeoutSeconds`
 * (30.0f) of real time pass with NO press - a classic attract-mode idle
 * timeout, not a "confirm" action. `StartNewGameSetup` picks a random
 * entry from the 40-entry course/level table (`g_levelTable`, stride
 * 0x2C, index drawn from a 4-slot pre-shuffled buffer `SeedNewGameRandomOrder`
 * sets up), writes the picked entry's fields into `g_levelTransitionParams`
 * (player count HARDCODED to 1, course index = `g_pendingStageIndex`,
 * `g_pendingPlayMode` = 1), sets `g_gameStateFlags`'s pending-transition bit,
 * and sets `g_nextGameStateIndex = GAME_STATE_NOW_LOADING` - transitioning THROUGH state 1
 * (`LogoState`/the router in game/NowLoadingState.c), which then reads back the
 * exact `g_pendingStageIndex`/`g_pendingPlayMode` this function just wrote to pick the
 * real destination. `g_pendingPlayMode = 1` is set in EXACTLY this one place in
 * the whole game, so `UpdateNowLoadingState`'s own switch routing to state
 * 0x10 (`GAME_STATE_ATTRACT_MODE`) happens ONLY when the idle-timeout/
 * quick-start chain above ran - never from a deliberate "Start a game".
 *
 * RESOLVED 2026-09-05, RENAMED+CONFIRMED 2026-09-10 (decompiled
 * InitLevelStateAttractMode, UpdateLevelStateAttractMode,
 * ExitLevelStateAttractMode - see game/LevelStateAttractMode.c/
 * LevelStateUpdateAttractMode.c/LevelStateExitAttractMode.c, and
 * include/game/GameState.h's own updated enum comment for the full
 * writeup, now including the user's own 2026-09-10 confirmation from
 * having played retail Ribbit King): state 0x10 is a genuine Attract Mode
 * demo loop, not a competitive ruleset variant of any kind. Its `update` adds one
 * mechanism Champion mode has nothing like - every elapsed frame, on ANY
 * of the 4 pad slots, ANY of A/B/X/Y/START/Z/R/L newly pressed INSTANTLY
 * queues an unconditional transition back to GAME_STATE_FRONT_END (confirmed
 * via ground-truth disasm) - a real player can skip the demo with almost
 * any press, exactly like a classic GameCube attract loop.
 *
 * CAVEAT RESOLVED 2026-09-05: state 0x10's own separate 10-entry per-state
 * dispatch table (`g_attractModePhaseHandlers`) has now been decoded enough (ground-truth
 * disasm of all 10 real targets - see include/game/GameState.h's own
 * updated enum comment for the full per-slot writeup) to confirm it does
 * NOT hide real hole-by-hole scoring: every entry is the same generic
 * "claim a lily-pad target, aim, resolve the throw's score/combo, show a
 * caption+SFX pair" mini state machine already independently characterized
 * elsewhere in this codebase (the `g_strokePlayPhaseHandlers` table family in
 * StrokePlay.c and AttractMode.c, shared with Champion mode's own per-item
 * dispatch), not anything Attract-Mode-specific or match-level. This
 * conclusion is now closed, not just the best-supported reading. */

/* Phase 0 (`RunFrontEndLoadSequence`, .text:0x80024858, not yet
 * ported - the phase entered on a genuine first boot, per
 * `FrontEndEntry` above) was investigated as a language-menu
 * candidate and RULED OUT: its own internal 15-step sub-state machine
 * (switched on the item's OWN byte 2, a second state var independent of
 * the outer phase index here) reconstructs to 2 distinct steps repeated in
 * a group of 5 - each step just re-runs the same `SetScreenFadeOverlayThresholds`/
 * `SetScreenFadeOverlayEasingType` overlay setup `InitFrontEndState`
 * itself already runs (same globals: `g_screenFadeOverlay`, and the
 * fade-in colors), or waits for that fade's
 * elapsed/duration timer to complete before advancing. No pad/button reads
 * anywhere in it. This is a genuine multi-stage LOADING sequence (several
 * sequential asset streams, each gated by its own fade-timer segment),
 * matching the state's existing "loading screen" name exactly - not a menu
 * of any kind. The real
 * language-select screen the user remembers is therefore NOT anywhere in
 * this front-end phase machine; it must run even
 * earlier - before `g_gameStates` dispatch starts at all (i.e. somewhere
 * in `GameBoot.c`/`MainLoop.c`'s own boot sequence) - and hasn't been
 * located yet. */

/* Phases 1/4/5 identified (full session writeup - see also game/GameBoot.c's
 * own top comment for the separate title-screen conclusion below):
 *
 * TITLE SCREEN: still genuinely unresolved as a SEPARATE screen/state,
 * but `UpdateMainMenuState` (now landed, TRUE 100%, see above) turned
 * out to hold the EXACT held-X-Help-overlay mechanic the user remembered
 * from "the title screen" (X held -> Help-overlay flag set, skips all
 * other input that frame; released -> cleared instantly - same idiom,
 * same struct offset 0x24, as game/OptionsMenu.c's own xHeld). No
 * internal "waiting for START" sub-state exists inside it though - the
 * cursor is live from frame one, no separate press-to-continue gate.
 * Checked and ruled out: none of phases 0-9 here, none of
 * `GameBoot.c`'s 11 boot stages, and no separate press-start code
 * anywhere else found via disasm. Leading conclusion: either this main
 * menu doubles as what the user remembers as "the title screen" (same
 * screen, title-card background + Help overlay + live cursor from the
 * first frame, no separate press-start step), or a genuinely separate
 * title screen exists somewhere not yet found. A DOL string-sweep ruled
 * out a plain-text "PRESS START" (likely a texture asset instead, not
 * findable via string search). See kero_mainloop_exoskeleton memory for
 * the full trail.
 *
 * Phase 1 (`FrontEndForwardToTitleScreen`,
 * game/FrontEndForwardToTitleScreen.c) is a trivial unconditional
 * `return 2` - immediately forwards to phase 2 (`ConfirmMainMenuSelection`'s
 * post-confirm delay). Like phase 5, no `return 1` has been found anywhere
 * in phases 0/2/3/6/7/8/9 or the outer `Init/Update/ExitFrontEndState`
 * trio, so its own entry point is still unconfirmed - it may be dead code,
 * or reached from phase 0's still-unported internal sub-state machine.
 *
 * Phase 4 (`UpdateSoundOptionsMenu`, game/OptionsMenu.c,
 * .text:0x80023A8C) is the REAL interactive Options menu - CONFIRMED, not
 * a title/logo screen of any kind. Its 5 selectable rows read/write
 * `g_gameSettings.bgmVolume`/`seVolume`/`controllerType` directly (an exact
 * field-shape match, not a guess) plus 2 single-bit toggles packed into
 * `g_gameSettings.soundModeOffset` (bit 0 = Stereo/Mono, already
 * documented; bit 2, newly found here, is a 2nd on/off toggle -
 * game/GameSettings.h's own "possibly Vibration, in pad6" guess for that
 * toggle is now known WRONG about its storage location, though not about
 * its identity). Reachable 2 confirmed ways: from `UpdateMainMenuState`
 * (phase 3)'s own back-button-on-"Options" path, and directly from
 * `FrontEndEntry` (phase 7) when resuming the front end from a paused
 * Hole Preview (state 19/0x13) - and its OWN exit logic cross-confirms
 * that 2nd path independently: pressing the confirm button always exits
 * to phase 3 (main menu), but pressing back checks
 * `g_prevGameStateIndex == 0x13` (GAME_STATE_HOLE_PREVIEW) and, if true,
 * re-requests state 19 to resume the paused round instead of falling
 * through to the main menu.
 * See game/OptionsMenu.h for the full struct/field writeup.
 *
 * Phase 5 (`FrontEndAwaitSaveSlotSelectLoad`,
 * game/FrontEndAwaitSaveSlotSelectLoad.c) is a ScreenFadeOverlay
 * non-visual completion gate (SCREEN_FADE_OVERLAY_KIND_TIMER) - once its
 * elapsed/duration timer completes, it queues a transition to
 * `g_gameStates` index 11 or 21 (`GAME_STATE_SAVE_SLOT_SELECT`/
 * `GAME_STATE_SAVE_SLOT_DELETE`, selected by the front-end state's own byte 3;
 * both indices hold byte-identical init/update/exit function pointers -
 * `InitSaveSlotSelectState`/`UpdateSaveSlotSelectState`/`ExitSaveSlotSelectState`,
 * confirmed via a raw dump of the g_gameStates table itself, not a name
 * coincidence) - RESOLVED 2026-09-05: this phase's real job is "show the
 * PLAY WHICH GAME? save-slot-select screen after this load finishes", not
 * playing a movie - see game/SaveSlotSelectDraw.c's own top comment
 * (DrawSaveSlotSelectScreen/DrawSaveSlotBox, the real draw
 * routines this state's own update function calls) and include/game/
 * SaveSlotSelectState.h for the full writeup. Not a title screen either
 * (it's mid-game, gated behind the shared ScreenFadeOverlay non-visual
 * completion timer, using the same setup call as
 * game/OptionsLanguageSetting.c's phase 8).
 *
 * CORRECTED 2026-09-12 (this paragraph's own "no confirmed entry point"
 * claim, below, was stale): game/FrontEnd.c's own later,
 * exhaustive return-value enumeration across all 10 g_frontEndPhaseHandlers
 * entries found phase 5 IS real - reached exclusively via
 * `UpdateMainMenuState`'s own `(cursor < 2) ? 5 : 4` return
 * (UpdateMainMenuState) - so this phase is confirmed
 * reachable, unlike phase 1 (see include/game/FrontEndPhase.h's FrontEndPhase
 * enum for the current status of every phase). */

/**
 * @note Address: 0x80022DB0
 * @note Size: 0x8
 * @note Match: 100% (fuzzy)
 *
 * Phase 9 of g_frontEndPhaseHandlers: an always-idle placeholder ("stay in
 * place", never used as an entry phase by anything found so far).
 */
s32 FrontEndIdle(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds) {
    return -1;
}
