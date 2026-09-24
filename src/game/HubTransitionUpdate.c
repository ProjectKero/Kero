#include <dolphin/types.h>
#include <dolphin/pad.h>
#include "game/MainMenuState.h"
#include "game/HubItem.h"
#include "game/HubTransition.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawGradientQuad.h"
#include "game/RenderPipelineState.h"
#include "game/ScreenFadeOverlay.h"
#include "game/DrawOffsetQuad.h"
#include "game/LanguageSelectMenuDraw.h"
#include "game/MaybeInitTextRenderState.h"
#include "game/SoundOptionsMenuDraw.h"
#include "game/GetStride0xCArrayElementAddress.h"
#include "game/fn_80140A30.h"
#include "game/FadeState.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/DrawActiveWidgetRecords.h"
#include "game/fn_800BB594.h"
#include "game/ReleasePadTriggerPopupRecord.h"
#include "game/MaybeUpdateLoadingScreenState.h"
#include "game/fn_800BC8B8.h"
#include "game/UpdateActivePadTriggerPopupRecords.h"
#include "game/fn_800BEC88.h"
#include "game/SetupHubTransitionHintWidget.h"
#include "game/sweep_800BEC50.h"

extern f32 g_menuCursorScaleMax;
extern f32 g_menuCursorScaleMin;
extern f32 g_menuHighlightScaleSpeed;

extern f32 kHalf2; /* 0.5f - box-center-average constant, also used by game/MainMenuState.c's own grow/shrink clamp */
extern f32 lbl_8029CBFC; /* 0.05f - the title/press-start pulse's amplitude */
extern f32 lbl_8029CC10; /* 1/30 - per-tick delta seconds when g_use60HzUpdate==0 */
extern f32 lbl_8029CC14; /* 1/60 - per-tick delta seconds when g_use60HzUpdate!=0 (dead branch - g_use60HzUpdate is always 0, see game/MainLoop.c's own comment) */
extern f32 lbl_8029CC18; /* 24*pi - promptScale's own wraparound period (24 whole periods of sin(2x)) */

extern s32 g_use60HzUpdate;
extern HubItem *lbl_8029C098; /* the single shared hub item pointer, see game/HubItem.h for the full struct writeup and game/HubTransitionEntry.c's own comment */

extern void *g_padStatus;

/* g_hubTransitionHandlers (.data:0x80166658, size 0x1D0) starts with the 10
 * real g_hubTransitionHandlers phase function pointers (see
 * game/HubTransition.c's own top comment) but is also independently
 * declared and read as raw UI-rect/atlas data further in by
 * game/LanguageSelectMenuDraw.c (+0x110/+0x130/+0x190/+0x1A0/+0x1B0) and
 * game/SoundOptionsMenuDraw.c (+0x1E0 atlas) - one shared, overloaded data
 * blob, not a name collision. This file adds a 3rd, disjoint range within
 * the same 0x1D0 bytes (+0x28/+0x38/+0xd8-0xf0/+0xf0/+0x100) for ITS OWN
 * draw dispatch below - the background/decoration quad rects for the
 * loading screen, title-screen prompt, and main menu. */
extern u8 g_hubTransitionHandlers[0x1D0];

typedef s32 (*HubPhaseHandler)(void *item, PadSlot *pad, f32 elapsedSeconds);

 /* not yet independently landed */
#include "game/Message.h"
#include "game/GameSystem.h"

/* Real name/signature confirmed via game/DrawOffsetQuad.c's own landed
 * body - was previously declared as a 3rd "texOffsetY" argument, but the
 * real function only ever adds this onto y0/y1 alongside the position
 * writes, nowhere near the u/v writes; it's a Y POSITION offset, not a
 * texture-coordinate one. Also the 2nd argument is a GX depth-sort value
 * (matches every sibling call in that file), not a "scale". */
/* fn_80140A30 - a real, standalone (NOT force-inlined) `sin(angle)`: same
 * g_sinCosRangeReduction range-reduction + minimax-polynomial shape as the
 * auto-inlined SinCosPoly (game/SinCosPoly.c), but a separate function a
 * little further along in .text (0x80140A30 vs SinCosPoly's 0x801408F4)
 * that handles the full-range quadrant sign flip itself - i.e. a real
 * `float Sin(float)` wrapper, not SinCosPoly re-inlined. Its sibling right
 * before it (fn_801409B0, same shape, different quadrant-sign test) is
 * almost certainly the matching `Cos`. Neither independently landed/named
 * yet - used here as the direct source of the title-screen pulse. Its own
 * disasm (`build/GKREB2/asm/auto_01_801409B0_text.s` @ 0x80140A30) only
 * ever reads f1 - the header's 2nd f32 parameter (game/fn_80140A30.h,
 * confirmed real at ITS OTHER call sites) is dead in every caller
 * examined so far including this one (retail's own disasm never sets up
 * f2 before any of this file's 3 real `bl fn_80140A30` sites either - same
 * situation as game/QuatSlerp.c's own identical note), so a harmless
 * placeholder 2nd argument is passed below. This file previously called
 * `MaybeSin` here instead - a real bug (confirmed wrong function, not just
 * a naming gap): retail's own disasm at all 3 inlined call sites shows
 * `bl fn_80140A30`, never `bl MaybeSin`. */
/* Real, already-landed Options-menu draw routine (game/SoundOptionsMenuDraw.c) -
 * declared here with a generic `void *` (rather than its own OptionsMenuState*)
 * since this file treats the shared hub item generically; same locally-
 * shadowed-declaration convention as game/FlushMessageTextureCacheEntry.c's
 * own note. */
/* Real, already-landed language-select draw routine (game/LanguageSelectMenuDraw.c),
 * declared the same generic way as MaybeDrawSoundOptionsMenu above. */

/* A shared, generic {x0,y0,x1,y1,u,v} rect - CONFIRMED shape via the exact
 * paired-single load/store pattern game/HubTransitionUpdate.c's own draw
 * helpers below copy it with (u/v are copied but never read by any of the
 * 3 real call sites that use this specific box). */
typedef struct HubRect {
    f32 x0, y0;
    f32 x1, y1;
    f32 u, v;
} HubRect;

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
 * The center-and-scale math itself is real Gekko paired-single: {x0,y0}
 * and {x1,y1} are each loaded/stored as one paired-single vec2 (`psq_l`/
 * `psq_st`), `{centerX,centerY}` is subtracted from both via one more
 * paired load + `ps_sub`, and `scale` (a plain scalar) is multiplied back
 * in and `center` re-added via `ps_madds0` (which broadcasts scale's own
 * ps0 slot across both lanes) - m2c can't decode ps_* math (see
 * kero_ps_math_asm_blocks memory), hand-transcribed directly from disasm,
 * not derived from the plain-scalar C shape below.
 *
 * game/DrawText.c's own scale-about-pivot transform uses this exact same
 * `ps_sub`+`ps_madds0` formula (per-point `(p-pivot)*scale+pivot`), but
 * CONFIRMED NOT extractable into one shared callable function: factoring
 * just the 2-instruction single-point core out of this box's own 2-point
 * batch (tested directly via a real MWCC compile+rebuild+raw_bytes_match
 * pass) changes this function's own compiled instruction stream at this
 * exact call site even with the helper marked `static inline`/`-inline
 * auto` - MWCC does not reproduce the identical inlined shape once the
 * math is behind a separate function boundary, even a trivial 5-instruction
 * one. Kept as 2 independent, hand-transcribed asm islands per file
 * (matching each file's own real retail instruction order) rather than
 * risk a byte regression for the sake of tidiness.
 */
static inline void ScaleBoxAboutCenterAndDraw(HubRect *box, f32 scale) {
    f32 centerX = kHalf2 * (box->x0 + box->x1);
    f32 centerY = kHalf2 * (box->y0 + box->y1);
    f32 center[2];

    center[0] = centerX;
    center[1] = centerY;

    {
        register HubRect *b = box;
        register f32 *c = center;
        register f32 s = scale;
        register f32 p0, p1, pc;
        asm {
            psq_l p0, 0(b), 0, 0
            psq_l p1, 8(b), 0, 0
            psq_l pc, 0(c), 0, 0
            ps_sub p0, p0, pc
            ps_sub p1, p1, pc
            ps_madds0 p0, p0, s, pc
            ps_madds0 p1, p1, s, pc
            psq_st p0, 0(b), 0, 0
            psq_st p1, 8(b), 0, 0
        }
    }

    DrawFloatUvRectQuad(box, g_menuCursorScaleMax);
}

/**
 * THE real "Press Start" pulse: `promptScale` (MainMenuState.promptScale,
 * grown every frame by game/TitleScreenState.c's own UpdateTitleScreenState
 * while phase 2 is showing) drives a continuous
 * `0.05*sin(2*promptScale)+g_menuCursorScaleMax` scale, applied to `box`
 * about its own center - confirmed via direct disasm at 3 real call sites
 * (below), unconditional every frame at 2 of them (phase 2's own title-
 * prompt background, phase 5's "came from the title screen" case) and
 * one-shot only at the 3rd (phase 3/main-menu's own entry frame, which
 * picks up and freezes whatever pulse phase was left over rather than
 * animating further - see DrawMainMenuBackground below).
 */
static inline void DrawPulsingTitleBox(HubItem *item, void *boxSrc) {
    /* Real disasm copies this box to a stack-resident local FIRST, before
     * even computing the pulse angle/scale - not lazily right before the
     * scale-and-draw math like a naive "copy where it's used" port would.
     * Hoisting the copy to this function's own top (instead of inside
     * ScaleBoxAboutCenterAndDraw) matches that real instruction order. */
    HubRect box = *(HubRect *) boxSrc;
    f32 angle = g_menuHighlightScaleSpeed * item->promptScale;
    f32 scale = lbl_8029CBFC * fn_80140A30(angle, 0.0f) + g_menuCursorScaleMax;

    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 4, 0); /* blend mode 4 - alpha-blended, unlike the opaque backgrounds below (always mode 3) */
    MaybeSetTevStageParam(0, 0xd, 1, 1, 3, 0xe);
    MaybeFlushChannelState();
    ScaleBoxAboutCenterAndDraw(&box, scale);
}

/* The shared opaque background-quad pair every phase 2/3/4/5 draw case
 * below starts with - 2 of the 5 title%s.cat sub-images MaybeHubTransitionEntry
 * (game/HubTransitionEntry.c) registers into the hub item's own texture-
 * cache entries at +0x78/+0x84 (their real bound-index sub-fields sit 8
 * bytes further in, +0x80/+0x8c, confirmed via game/SoundOptionsMenuDraw.c's
 * own identical +0x90/+0x98 pattern for the 5th slot) - i.e. THIS is the
 * real title-screen background render, shared by every hub-phase screen
 * that shows it (title prompt, main menu, options, save-slot-select-await), not
 * exclusive to any one of them. */
static inline void DrawSharedHubBackground(HubItem *item, u8 *base) {
    BindTextTexture(item->entries[2].boundIndex);
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 3, 0);
    MaybeSetTevStageParam(0, 0xd, 1, 1, 3, 0xe);
    MaybeFlushChannelState();
    DrawQuad((TexturedRect *) (base + 0x28), 0x64);

    BindTextTexture(item->entries[3].boundIndex);
    MaybeFlushChannelState();
    DrawQuad((TexturedRect *) (base + 0x38), 0x64);
}

/* One of the interactive main menu's 3 items (0/1/2) - the icon graphic
 * itself (DrawQuadOffsetY, see game/DrawOffsetQuad.c) picked from a
 * highlighted/dim row pair (+0x20/+0x30 within the 3-row-tall icon atlas
 * at g_hubTransitionHandlers+0x38) based on whether `item->cursor==index`,
 * then shifted down by `index*0x20` to reach that item's own row.
 *
 * Real disasm shows this is NOT a shared runtime-indexed helper at all -
 * retail unrolls all 3 items (and all 3 highlight boxes below) as literal
 * per-index code, each one re-reading `item->cursor` (offset 0x3) FRESH
 * from memory rather than reusing a cached `cursor` value across the 6
 * calls (see kero_branch_duplication_pattern / kero_dont_cache_pointer_fields
 * memories) - this file's own helper functions stay parameterized by
 * `index` for readability (they still fully inline to the same 3 literal
 * call sites either way), but now take `HubItem *item` and read
 * `item->cursor` themselves so each inlined instance re-derives it fresh,
 * and the "selected" test is a direct arithmetic `2 + (cursor==index)`
 * instead of a ternary - a ternary here compiles to an EXTRA
 * `neg/or/srwi` re-normalization of the already-0/1 comparison result
 * that retail's disasm doesn't have. */
static inline void DrawMenuItemIcon(HubItem *item, s32 index, u8 *base) {
    DrawQuadOffsetY((TexturedRect *) (base + 0x38 + (2 + (item->cursor == index)) * 0x10), 0x64, index * 0x20);
}

/* The same item's own highlight/selection box, a separate decorative quad
 * (a different row pair per item, `4+2*index` vs `+1` when selected). */
static inline void DrawMenuItemBox(HubItem *item, s32 index, u8 *base) {
    DrawQuad((TexturedRect *) (base + 0x38 + (4 + 2 * index + (item->cursor == index)) * 0x10), 0x32);
}

/* The interactive 3-item cursor list itself - shared verbatim by phase 3
 * (the main menu) and phase 5 (the save-slot-select-await gate, when it was
 * entered from the main menu rather than the title screen - see
 * DrawAwaitSaveSlotSelectLoadBackground). */
static inline void DrawMenuItemList(HubItem *item, u8 *base) {
    DrawQuad((TexturedRect *) (base + 0x48), 0x64);
    DrawMenuItemIcon(item, 0, base);
    DrawMenuItemIcon(item, 1, base);
    DrawMenuItemIcon(item, 2, base);
    DrawMenuItemBox(item, 0, base);
    DrawMenuItemBox(item, 1, base);
    DrawMenuItemBox(item, 2, base);
}

/* Phase 0 (MaybeRunHubTransitionLoadSequence) draw case - the genuine
 * asset-streaming loading screen, crossfading between 2 OTHER title%s.cat
 * sub-images (+0x60/+0x6c, i.e. their bound-index sub-fields at +0x68/+0x74 -
 * disjoint from the +0x78/+0x84 pair every later phase's background uses)
 * keyed by the SAME 0-14 step counter phase 0's own update handler
 * advances (MainMenuState.initialized, offset 0x2 - reused here as the
 * loading sequence's own internal step, not an "initialized" flag). */
static inline void DrawLoadingScreenBackground(HubItem *item, u8 *base) {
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
        MaybeDrawFullscreenGradientQuad(-1, -1);
    }

    if (item->initialized < 5) {
        BindTextTexture(item->entries[0].boundIndex);
    } else if (item->initialized < 10) {
        BindTextTexture(item->entries[1].boundIndex);
    }

    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 3, 0);
    MaybeSetTevStageParam(0, 0xd, 1, 1, 3, 0xe);
    MaybeFlushChannelState();

    if (item->initialized < 5) {
        DrawQuad((TexturedRect *) (base + 0xf0), 1);
    } else {
        DrawQuad((TexturedRect *) (base + 0x100), 1);
    }
}

/* Phase 2 (UpdateTitleScreenState, game/TitleScreenState.c) draw case -
 * THE REAL "PRESS START" TITLE SCREEN: the shared background pair plus the
 * continuous sinusoidal pulse box, unconditionally every single frame (no
 * one-shot gating at all, unlike phase 3's own copy of this same box
 * below) - this is the exact effect the user remembered. */
static inline void DrawTitleScreenBackground(HubItem *item, u8 *base) {
    DrawSharedHubBackground(item, base);
    DrawPulsingTitleBox(item, base + 0xd8);
}

/* Phase 3 (UpdateMainMenuState, game/MainMenuState.c) draw case - the
 * interactive 3-item cursor menu. On the very first frame after entering
 * (`initialized==0`, reset by the outer dispatcher on every phase change),
 * draws ONE final pose of the SAME pulsing box using whatever `promptScale`
 * was left over from phase 2 (frozen, not reset across the transition -
 * see game/TitleScreenState.c's own comment) instead of the cursor list;
 * every frame after that draws the real interactive list. This is why the
 * title screen and main menu render an identical background (the user's
 * own 2 screenshots) - they share the exact same background draw AND the
 * same mid-pulse decorative box, the menu just freezes it as-is. */
static inline void DrawMainMenuBackground(HubItem *item, u8 *base) {
    /* Real disasm reads+reduces `item->initialized` to a plain 0/1 flag
     * BEFORE calling DrawSharedHubBackground (kept live across that call
     * in its own saved register), rather than re-reading the raw field at
     * the branch point below - the opposite of this file's usual "never
     * cache" rule, but confirmed here via the exact `neg/or/srwi`
     * boolean-reduction sequence appearing right at entry. */
    s32 initializedFlag = (item->initialized != 0);

    DrawSharedHubBackground(item, base);

    if (!initializedFlag) {
        DrawPulsingTitleBox(item, base + 0xd8);
    } else {
        DrawMenuItemList(item, base);
    }
}

/* Phase 4 (MaybeUpdateSoundOptionsMenu, game/OptionsMenu.c) draw case - on
 * entry only, draws the shared background + the interactive 3-item menu
 * list (CONFIRMED via direct disasm - NOT the pulsing title box; this
 * differs from phase 3/main-menu's own entry-frame special case, which
 * DOES show the pulsing box on its first frame - this phase never does);
 * every frame after that defers entirely to the Options menu's own real,
 * already-landed draw routine (MaybeDrawSoundOptionsMenu, game/
 * SoundOptionsMenuDraw.c), which draws its own independent background
 * from the shared pool's 5th slot. */
static inline void DrawOptionsBackground(HubItem *item, u8 *base) {
    if (item->initialized != 0) {
        MaybeDrawSoundOptionsMenu((OptionsMenuState *) item);
        return;
    }

    DrawSharedHubBackground(item, base);
    DrawMenuItemList(item, base);
}

/* Phase 5 (MaybeHubTransitionAwaitSaveSlotSelectLoad) draw case - the
 * ScreenFadeOverlay non-visual completion gate's own draw case (see that
 * function's own comment). RENAMED 2026-09-17 (was `DrawMovieWaitBackground`,
 * a stale pre-2026-09-05 "plays a movie" framing): game/HubTransition.c's
 * own phase-5 identification (RESOLVED 2026-09-05) confirmed the real
 * destination this gate leads to is the save-slot-select screen, not a
 * movie - this is the background shown while waiting for the
 * ScreenFadeOverlay completion timer that gates entry into
 * GAME_STATE_SAVE_SLOT_SELECT/GAME_STATE_SAVE_SLOT_DELETE (see
 * game/HubTransition.c's own phase-5 writeup and game/SaveSlotSelectDraw.c
 * for the real save-slot-select screen's own draw routines, called only
 * once this gate's timer completes and the state transition actually
 * happens). The `prevPhase == 0xa` (10) early-out below is
 * CONFIRMED DEAD CODE, not an unidentified byte use: `MainMenuState.prevPhase`
 * has exactly one write site anywhere in the game (this same file's
 * MaybeUpdateLoadingScreenState, `item->prevPhase = (u8) phase` immediately
 * before every real phase transition), and only ever copies a PRIOR value of
 * `MainMenuState.phase`. `phase` itself has exactly one other write site
 * (`item->phase = (u8) result`, same function, gated on `result != phase`),
 * where `result` is one of the 10 real g_hubTransitionHandlers entries'
 * return value. Every one of those 10 handlers' literal return values was
 * enumerated directly (including phase 0/MaybeRunHubTransitionLoadSequence,
 * re-disassembled from retail bytes for this check since it isn't ported to
 * C yet - its own internal 15-entry jump table converges to exactly 2 `li r3`
 * sites, -1 and 2, no others): the complete set ever returned anywhere is
 * {-1, 0, 2, 3, 4, 5, 7} - 0xa is not among them, so neither `phase` nor
 * `prevPhase` can ever numerically become 10. A raw .text scan for every
 * reference to the shared hub item pointer (`lbl_8029C098`, 9 hits total:
 * 7 loads + the alloc-time seed store + the exit-time clear store) confirms
 * no other function anywhere in the DOL reads or writes these 2 fields, so
 * this isn't just "no write site found yet" - it's a closed, exhaustively-
 * checked enumeration.
 *
 * The `prevPhase == 2` split right below is ALSO dead in practice, for the
 * same reason: the only confirmed edge INTO phase 5 anywhere in the 10
 * handlers is phase 3's own `(cursor < 2) ? 5 : 4` (MainMenuState.c, TRUE
 * 100%) - no handler, including phase 2/UpdateTitleScreenState, ever
 * returns 5 - so `prevPhase` is always 3 (never 2) whenever this function
 * runs. Despite this file's own now-corrected "from the title screen"
 * framing, only the `else` branch (DrawMenuItemList) has ever been
 * observed to execute in retail; the still-pulsing-title-box branch is
 * unreachable given the current known transition graph. Kept as-is
 * (matches retail's own compiled logic, dead branches included) rather
 * than simplified, per this project's decompile-exactly convention. */
static inline void DrawAwaitSaveSlotSelectLoadBackground(HubItem *item, u8 *base) {
    u8 prevPhase = item->prevPhase;

    if (prevPhase == 0xa) {
        return;
    }

    DrawSharedHubBackground(item, base);

    if (prevPhase == HUB_PHASE_MAIN_MENU) {
        DrawMenuItemList(item, base);
    } else {
        DrawPulsingTitleBox(item, base + 0xd8);
    }
}

/* Phase 8 (MaybeUpdateLanguageSettingScreen, game/OptionsLanguageSetting.c)
 * draw case - defers entirely to the already-landed, real language-select
 * widget draw routine. */
static inline void DrawLanguageSelectBackground(HubItem *item) {
    MaybeDrawLanguageSelectMenu(&item->languageBgEntry, &item->languageMenu);
}

/**
 * @note Address: 0x80024D28
 * @note Size: 0xB4C
 * @note Match: 74.73%
 *
 * State 0 (GAME_STATE_LOADING)'s real `update` - the hub/menu machine's
 * whole per-frame exoskeleton, driving BOTH real dispatches keyed by the
 * shared hub item's own `phase` byte: the already-landed g_hubTransitionHandlers
 * per-phase UPDATE table (game/HubTransition.c) inside a real "catch-up"
 * loop (runs the update up to `tickCount` times in one real frame - the
 * exact same elapsed-tick value MainLoop.c's own per-frame dispatch passes
 * through, whichever of its 2 call shapes is active), and a SEPARATE 9-
 * entry DRAW table (`jumptable_80166C30`, see DrawHubPhase above) called
 * exactly once per real frame after the update loop finishes - resolving
 * the standing "where's the title screen draw routine" investigation (see
 * kero_mainloop_exoskeleton memory): it was never a separate function or
 * state, just the other half of THIS function's own dual dispatch.
 *
 * On every real phase transition (the update handler's return value differs
 * from the current phase), saves the old phase to `prevPhase`, advances
 * `phase`, and resets both `initialized` and `xHeld` to 0 - i.e. those 2
 * "MainMenuState-owned-looking" fields are really this shared dispatcher's
 * own generic "just changed phase" bookkeeping, reused per-phase for
 * whatever each handler needs (a one-time-init flag for
 * UpdateMainMenuState, a 0-14 step counter for MaybeRunHubTransitionLoadSequence).
 *
 * `promptScale` (MainMenuState.promptScale) is periodically wrapped by
 * 24*pi here (not by any individual phase) to keep the title-screen pulse's
 * sine argument bounded during an arbitrarily long idle session, without
 * ever visibly resetting the animation (24*pi is exactly 24 whole periods
 * of `sin(2x)`).
 *
 * The `xHeld`-gated `fn_800B9B10`/`SetupHubTransitionHintWidget`/`ReleasePadTriggerPopupRecord` block (phase
 * 6 excluded, using `item->helpOverlayHandle`) is the Help message overlay
 * shown while holding X (CONFIRMED by the user directly from in-game
 * screenshots) - allocates it via the shared hint/message-box widget
 * factory `SetupHubTransitionHintWidget` while X is held and none is up yet, releases it via
 * `ReleasePadTriggerPopupRecord` once X is released (independently confirmed real: the
 * hub's own not-yet-ported exit function, .text:0x8002599C, frees the
 * exact same field via the same `ReleasePadTriggerPopupRecord` call on teardown). The
 * separate `fn_800BB594`/`UpdateActivePadTriggerPopupRecords`/`AdvanceScreenFadeOverlay`/
 * `UpdateFadeState` calls right after it are a DIFFERENT,
 * still-unidentified generic growth/fade-widget update - structurally
 * confirmed via disasm but not independently understood beyond that.
 * `item`'s real type/layout (game/HubItem.h) is now fully confirmed
 * though, including its real 0x500-byte GameHeapAlloc size - see that
 * header for the complete derivation - so this field is a named struct
 * member rather than a raw offset cast even though its purpose isn't
 * further identified (same convention as game/GameState.h's own
 * `PlayerRecord` pad/field style).
 *
 * The draw-side switch below (`jumptable_80166C30`, a 9-entry table keyed
 * by the SAME `phase` byte the update-side g_hubTransitionHandlers dispatch
 * uses) was previously factored out as its own DrawHubPhase(item, phase,
 * cursor) static helper, matching the file's other small per-phase Draw*
 * helpers above. Real retail disasm shows it's NOT a separate function at
 * all, though: DrawHubPhase had exactly one call site here and its own
 * compiled body (0x9ac bytes, entirely switch dispatch - a real function
 * containing a switch/jump table is never chosen by MWCC's `-inline auto`
 * heuristic here regardless of the `inline` keyword, unlike every other
 * helper in this file, all of which DO successfully auto-inline at their
 * own call site(s) once marked `static inline` despite several being
 * individually larger, e.g. DrawAwaitSaveSlotSelectLoadBackground's 0x300-byte body) was
 * never actually reachable via a real `bl` in retail - the raw bytes show
 * the switch's own `cmplwi/bgt/jumptable/mtctr/bctr` dispatch sequence
 * sitting directly in THIS function's own instruction stream, immediately
 * after the SetTextRenderState call below. So the switch is inlined
 * here by hand instead, matching retail's real shape; phases 1/6/7 (and 9,
 * out of this table's own range) draw nothing - no jumptable entry does
 * anything but fall straight through to the shared tail below.
 *
 * NonMatching, real logic/call-order/globals confirmed via direct disasm
 * (every branch, struct field, and call site read and cross-checked
 * against this file's own draw-side callers). UPDATED: this pass did the
 * first-ever real tools/elfutil.py diff_symbol/raw_bytes_match byte-level
 * pass (was 19.6% fuzzy, un-diffed; now 61.8% fuzzy, object size 2832 vs
 * retail's real 2892 - only 60 bytes over). 4 real, confirmed fixes
 * landed:
 *   1) The whole draw-side switch (see above) and every one of its Draw*
 *      helper bodies were real functions in our compile (separate `bl`s)
 *      where retail has them ALL fully inlined into this one function -
 *      marking every one of them `static inline` (not just `static`) was
 *      enough to force MWCC's `-inline auto` to actually do it, EXCEPT the
 *      switch itself (a real function containing a jump table is never
 *      auto-inlined here regardless of size or the `inline` keyword), which
 *      is why the switch is written directly inline above by hand instead
 *      of through a wrapper. This one structural fix closed the vast
 *      majority of the gap (628 -> 3020 bytes compiled, vs retail's 2892).
 *   2) `ScaleBoxAboutCenterAndDraw`'s center-and-scale math is real Gekko
 *      paired-single (`psq_l`/`ps_sub`/`ps_madds0`/`psq_st` operating on
 *      {x0,y0}/{x1,y1} as 2 vec2 pairs) - the plain-scalar C shape compiled
 *      to 4 separate `fmadds`, not matching; hand-transcribed as an asm
 *      block (kero_ps_math_asm_blocks convention), fixing all 3 of its
 *      real inlined call sites (title screen, main menu one-shot,
 *      save-slot-select-await) at once.
 *   3) `DrawPulsingTitleBox` called `MaybeSin` - a real, confirmed WRONG
 *      FUNCTION bug (this file's own top-of-file comment had already
 *      identified `fn_80140A30` as the real callee via direct disasm of
 *      its own body, but the fix was never actually applied until now).
 *      Its 2nd f32 parameter is confirmed dead here too (same as
 *      game/QuatSlerp.c's identical note) - passed as a harmless 0.0f.
 *   4) `g_screenFadeOverlay`/`g_fadeState` were both undersized (`u8[0xC]`/lone
 *      `u8`) vs their real symbol sizes (`0xA0`/`0x40`, config/GKREB2/
 *      symbols.txt) - same bug class as game/ShopStateUpdate.c's own fix.
 *      The undersized `g_fadeState` made MWCC wrongly pick 1-instruction
 *      SDA-relative addressing where retail's real (too-big-for-SDA)
 *      symbol needs full lis/addi addressing cached across the loop.
 *      Also threaded the update loop's own `handlers` local down into
 *      every draw helper as an explicit `u8 *base` parameter (instead of
 *      each helper re-referencing the `g_hubTransitionHandlers` global by
 *      name) so MWCC reuses ONE already-materialized base address across
 *      every draw call site instead of re-doing `lis+addi` per use - this
 *      alone accounted for a large share of fix #4's improvement.
 *
 * Remaining ~38% gap is systematic register-allocation renumbering
 * (nearly every GPR/FPR is shifted by a small constant offset from
 * retail's own choice throughout the whole function - e.g. retail's
 * `stmw r24` vs our `stmw r25`, one GPR short) plus a couple of isolated
 * `cmplwi`-vs-`cmpwi` mnemonic ties (semantically identical, e.g. the
 * `phase != 6` check) and one small `lbzu`-address-reuse trick at the very
 * end (retail reuses the already-materialized `&g_screenFadeOverlay` register via
 * displacement to also reach the adjacent `&g_fadeState`, exploiting that
 * `g_fadeState`'s real 0x40-byte span ends exactly where `g_screenFadeOverlay`
 * begins) - all textbook "register/instruction differs, logic already
 * correct" residuals per this project's own convention, not chased
 * further. Tried moving the new `base` local's declaration earlier to
 * force retail's extra duplicate `handlers`-in-2-registers copy - no
 * effect (MWCC already collapses it to 1 register either way), confirming
 * that specific gap isn't reachable via simple reordering.
 *
 * 2 MORE real fixes landed 2026-09-05 (61.79% -> 61.84% fuzzy, small but
 * both independently confirmed via report.json, not just eyeballed disasm):
 *   5) The `delta = (g_use60HzUpdate != 0) ? CC14 : CC10` ternary compiled
 *      to the OPPOSITE branch sense from retail (`beq`+swapped fall-
 *      through/branch bodies vs retail's `bne`) - flipping the source to
 *      `(g_use60HzUpdate == 0) ? CC10 : CC14` (same value either way, just
 *      restated from the other polarity) matched retail's real `bne`
 *      exactly.
 *   6) `item->promptScale > lbl_8029CC18` / `item->promptScale -=
 *      lbl_8029CC18` computed the field-vs-constant `fcmpo` with the 2
 *      operands in swapped f0/f1 registers vs retail (a pure register-
 *      choice tie, not a real operand-order difference - both computed
 *      `promptScale > CC18` correctly). Reading `item->promptScale` into
 *      an explicit local BEFORE the comparison (forcing it to be computed
 *      before the constant load, per this project's documented "read one
 *      operand into its own named temp before the other is computed"
 *      technique) made MWCC choose the same f0/f1 assignment as retail -
 *      the whole `fcmpo`+`ble`+`fsubs` sequence is now byte-for-byte
 *      identical, register numbers included.
 * The remaining systematic 1-register-shift gap described above was NOT
 * resolved by either fix and is still the dominant remaining residual.
 *
 * MAJOR follow-up pass 2026-09-06 (61.84% -> 74.32% fuzzy, 8 more real bugs
 * found via a full section-by-section ground-truth disasm comparison, not
 * just the register-tiebreak polish the previous pass's comment implied
 * was all that was left):
 *   7) The draw-side switch was wrapped in a redundant `if (phase <= 8)`
 *      guard - retail relies ENTIRELY on the switch's own generated bounds
 *      check (a single `cmplwi r0,8; bgt <tail>`); the extra wrapping `if`
 *      compiled to a genuinely duplicate 2nd bounds check retail doesn't
 *      have. Removed - the plain `switch` alone reproduces retail's exact
 *      single check.
 *   8) `DrawMenuItemIcon`/`DrawMenuItemBox` (the interactive 3-item cursor
 *      list's icon/highlight-box helpers) took a `cursor` parameter cached
 *      ONCE by the caller from `item->cursor` - retail's real disasm
 *      re-reads `item->cursor` (offset 0x3) FRESH at each of the 6 calls
 *      (3 icons + 3 boxes), never caching it, and computes the offset as
 *      a direct `2 + (cursor==index)` arithmetic expression rather than a
 *      `selected ? 3 : 2` ternary (a ternary here compiles to an extra
 *      `neg/or/srwi` re-normalization of the already-0/1 comparison result
 *      that retail doesn't have). Fixed both: helpers now take `HubItem
 *      *item` and read `item->cursor` themselves (a fresh read per
 *      inlined instance), and the ternary was rewritten as direct
 *      arithmetic.
 *   9) `DrawOptionsBackground` (phase 4) was WRONG about what it draws on
 *      entry: this file's own prior comment claimed it shows the shared
 *      background + pulsing title box (like phase 2/3); real disasm shows
 *      it draws the shared background + the interactive 3-item MENU LIST
 *      instead - phase 4 never shows the pulsing box at all. Fixed the
 *      call and the doc comment.
 *  10) `DrawAwaitSaveSlotSelectLoadBackground` (phase 5) compared `prevPhase == 2` to
 *      decide between the pulsing box and the menu list - the literal
 *      constant was wrong, confirmed via the exact branch-target address
 *      in retail's disasm (`cmplwi r24,3; beq <menu-list-body>`): it's
 *      `prevPhase == 3`, not `2`. Since `prevPhase` is confirmed (this
 *      file's own earlier exhaustive-enumeration paragraph above) to
 *      always be exactly 3 whenever this handler runs, this had zero
 *      *observable* behavioral effect (the "always menu list, box branch
 *      dead" conclusion was accidentally still correct) but was the wrong
 *      constant on its own terms - fixed to match retail exactly.
 *  11) `ScaleBoxAboutCenterAndDraw` copied its `HubRect` argument
 *      (`*(HubRect*)srcBox`) lazily, right where the copy was first used
 *      inside the function - retail's real disasm performs this exact
 *      24-byte raw copy (6 plain `lwz`/`stw` word pairs, NOT paired-single)
 *      much EARLIER, immediately on entering `DrawPulsingTitleBox`, before
 *      even computing the pulse angle/scale. Restructured: the copy now
 *      happens at the top of `DrawPulsingTitleBox` itself, and
 *      `ScaleBoxAboutCenterAndDraw` takes an already-materialized
 *      `HubRect *` instead of copying internally. This one fix alone
 *      closed the single largest remaining chunk of the gap (~8 points of
 *      fuzzy%) - every one of this box's 3 real inlined call sites had
 *      been affected.
 *  12) `DrawLoadingScreenBackground`'s (phase 0) `step` local
 *      (`item->initialized` used as an internal 0-14 counter) was BOTH
 *      cached across 3 separate checks (retail re-reads
 *      `item->initialized` fresh at each one - same "never cache" pattern
 *      as elsewhere in this file) AND, separately, its very first check
 *      (`step < 5` gating `MaybeDrawFullscreenGradientQuad`) had an
 *      INVERTED condition - confirmed via the branch target address
 *      (retail's `blt` jumps straight to the 2nd check's own first
 *      instruction, i.e. it SKIPS the call when step<5): the real
 *      condition is `step >= 5`, meaning the gradient quad only draws
 *      during the LATER half of the loading sequence, not the earlier
 *      half. Both fixed (removed the cached local entirely, flipped the
 *      condition).
 *  13) The per-tick update loop's own `phase = item->phase;` local, after
 *      being used once to index `handlers[phase]`, was reused again for
 *      the `result != phase` comparison and the `item->prevPhase = phase`
 *      store - retail re-reads `item->phase` fresh for BOTH of those,
 *      never reusing the earlier handler-table-index read. Fixed (index
 *      lookup still uses the cached read, since retail does too; the
 *      comparison/store now read `item->phase` directly). Also changed
 *      `phase`'s own declared type from `s32` to `u8` - retail's `phase !=
 *      6` check (a separate, later re-read of `item->phase`) uses
 *      `cmplwi` (unsigned); the `s32` declaration made ours compile
 *      `cmpwi` (signed) for that same otherwise-identical comparison.
 *  14) `DrawMainMenuBackground` (phase 3) computed its
 *      `item->initialized == 0` branch condition fresh at the branch
 *      point, right before choosing between the pulsing box and the menu
 *      list - retail's real disasm instead reads+reduces
 *      `item->initialized` to a plain 0/1 flag (a `neg/or/srwi`
 *      boolean-reduction sequence) immediately on ENTERING this function,
 *      BEFORE even calling `DrawSharedHubBackground`, keeping that flag
 *      alive in its own saved register across the intervening call. This
 *      is the opposite of this file's usual "never cache" rule, confirmed
 *      here specifically by the exact boolean-reduction instruction
 *      sequence appearing at function entry rather than at the branch
 *      point. Fixed by hoisting the flag computation to the top.
 *  15) `item->frameCopyPending` (HubItem.h +0x8) was declared a plain
 *      `s32` flag, with both its real callees (fn_800BEC88/ForwardToDrainMessageQueue)
 *      invoked on `&item->frameCopyPending` (address-of) per a PRIOR,
 *      never-independently-reverified same-project claim. Real
 *      ground-truth disasm at both call sites shows a single `lwz`
 *      loading the field's own VALUE (immediately reused unclobbered for
 *      the following `bl`, matching every sibling struct's
 *      `frameCopyPendingPtr` field/calling convention - CourseSelectState.h/
 *      HolePreviewState.h/SaveSlotSelectState.h), never an `addi` address
 *      computation. Retyped the field to `s32 *frameCopyPendingPtr` and
 *      both call sites to pass it directly (74.32% -> 74.73%).
 *
 * Remaining ~25% gap after all of the above: (a) the same systematic
 * 1-register-shift described above, now also affecting the newer code;
 * (b) `DrawOptionsBackground`'s early-return guard clause
 * (`MaybeDrawSoundOptionsMenu` + return) compiles as the NEAR/fall-through
 * path with the main background+menu-list body pushed out as a far
 * branch target, while retail's real layout is the reverse (main body
 * near, the rare early-return call pushed to the far end, right before
 * phase 8 begins) - tried several equivalent restatements (inverted
 * condition, removing the early `return` in favor of a plain if/else,
 * matching bodies) and NONE changed MWCC's chosen layout at all, so
 * whatever heuristic controls this specific choice isn't reachable from
 * simple source restructuring; (c) `DrawMenuItemIcon`/`DrawMenuItemBox`'s
 * own `base + 0x38 + offset` address computation sometimes chains through
 * a scratch register instead of recomputing directly from the persistent
 * `base` register retail always uses - tried hoisting a `u8 *row = base +
 * 0x38;` local, which is DIRECTLY CONFIRMED HARMFUL, not neutral: it pushed
 * these two helpers over MWCC's `-inline auto` complexity threshold,
 * un-inlining them into real separate `bl`s and collapsing the compiled
 * function from 2892 down to 1656 bytes (52.2% fuzzy) - reverted
 * immediately. Neither (b) nor (c) responded to any source-level technique
 * tried this pass; a real permuter run isn't possible here (this file has
 * a raw inline `asm{}` block embedded in `ScaleBoxAboutCenterAndDraw`,
 * which decomp-permuter's parser can't handle at all - see
 * kero_permuter_inline_asm_limitation memory).
 */
void MaybeUpdateLoadingScreenState(s32 tickCount) {
    HubPhaseHandler *handlers = (HubPhaseHandler *) g_hubTransitionHandlers;
    f32 delta = (g_use60HzUpdate == 0) ? lbl_8029CC10 : lbl_8029CC14;
    HubItem *item = lbl_8029C098;
    u8 *base = (u8 *) handlers;
    s32 i;
    u8 phase;

    {
        f32 promptScale = item->promptScale;
        if (promptScale > lbl_8029CC18) {
            item->promptScale = promptScale - lbl_8029CC18;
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
        result = handlers[phase](item, (PadSlot *) g_padStatus, delta);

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
        if (phase != HUB_PHASE_FIRST_BOOT) {
            if (item->xHeld != 0) {
                if (item->helpOverlayHandle == NULL) {
                    s32 mask = (phase == HUB_PHASE_OPTIONS_MENU) ? 6 : 0;
                    s32 growAmount = fn_800B9B10(9);
                    item->helpOverlayHandle = SetupHubTransitionHintWidget(mask, -1, growAmount);
                }
            } else if (item->helpOverlayHandle != NULL) {
                ReleasePadTriggerPopupRecord(item->helpOverlayHandle);
                item->helpOverlayHandle = NULL;
            }
        }

        fn_800BB594(((PadSlot *) g_padStatus)->trg, delta);
        UpdateActivePadTriggerPopupRecords(((PadSlot *) g_padStatus)->trg, delta);

        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            AdvanceScreenFadeOverlay(&g_screenFadeOverlay, delta);
        }
        if (g_fadeState.phase != 0) {
            UpdateFadeState(&g_fadeState, delta);
        }
    }

    MaybeResetTextWindows();
    SetTextRenderState();

    phase = item->phase;
    switch (phase) {
    case HUB_PHASE_LOAD_SEQUENCE:
        DrawLoadingScreenBackground(item, base);
        break;
    case HUB_PHASE_TITLE_SCREEN:
        DrawTitleScreenBackground(item, base);
        break;
    case HUB_PHASE_MAIN_MENU:
        DrawMainMenuBackground(item, base);
        break;
    case HUB_PHASE_OPTIONS_MENU:
        DrawOptionsBackground(item, base);
        break;
    /* Real disasm's jump-table entries resolve to case bodies laid out in
     * this exact order (0, 2, 3, 4, 8, 5) - case 8's tiny body (just an
     * addi/addi/bl) physically sits BETWEEN case 4's and case 5's, not
     * after case 5 in source numeric order - so the switch's own case
     * order here matches retail's real source order, not ascending value
     * order. */
    case HUB_PHASE_LANGUAGE_SETTING:
        DrawLanguageSelectBackground(item);
        break;
    case HUB_PHASE_AWAIT_SAVE_SLOT_SELECT_LOAD:
        DrawAwaitSaveSlotSelectLoadBackground(item, base);
        break;
    default:
        break;
    }

    DrawActiveWidgetRecords();
    fn_800BC8B8();

    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 0);
    if (item->frameCopyPendingPtr != NULL) {
        fn_800BEC88(item->frameCopyPendingPtr);
        if (item->textRenderPending != 0) {
            MaybeInitTextRenderState(item->textRenderPending);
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

    if (item->frameCopyPendingPtr != NULL) {
        ForwardToDrainMessageQueue(item->frameCopyPendingPtr);
    }
}
