#include <dolphin/types.h>
#include <dolphin/pad.h>
#include "game/MainMenuState.h"
#include "game/HubItem.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawGradientQuad.h"
#include "game/RenderPipelineState.h"
#include "game/AdvanceGrowState.h"
#include "game/DrawOffsetQuad.h"
#include "game/LanguageSelectMenuDraw.h"
#include "game/MaybeInitTextRenderState.h"
#include "game/SoundOptionsMenuDraw.h"
#include "game/GetStride0xCArrayElementAddress.h"
#include "game/MaybeSin.h"
#include "game/UpdateFadeState.h"
#include "game/fn_800A5E64.h"
#include "game/fn_800BB32C.h"
#include "game/fn_800BB594.h"
#include "game/fn_800BC618.h"
#include "game/fn_800BC8B8.h"
#include "game/fn_800BC998.h"
#include "game/fn_800BEC88.h"
#include "game/fn_800BFC14.h"
#include "game/fn_8013F0F0.h"
#include "game/sweep_800BEC50.h"

extern f32 g_menuCursorScaleMax;
extern f32 g_menuCursorScaleMin;
extern f32 g_menuHighlightScaleSpeed;

extern f32 lbl_8029CBE4; /* 0.5f - box-center-average constant, also used by game/MainMenuState.c's own grow/shrink clamp */
extern f32 lbl_8029CBFC; /* 0.05f - the title/press-start pulse's amplitude */
extern f32 lbl_8029CC10; /* 1/30 - per-tick delta seconds when lbl_8029C06C==0 */
extern f32 lbl_8029CC14; /* 1/60 - per-tick delta seconds when lbl_8029C06C!=0 */
extern f32 lbl_8029CC18; /* 24*pi - promptScale's own wraparound period (24 whole periods of sin(2x)) */

extern s32 lbl_8029C06C;
extern HubItem *lbl_8029C098; /* the single shared hub item pointer, see game/HubItem.h for the full struct writeup and game/HubTransitionEntry.c's own comment */
extern u8 lbl_80262520[0xC]; /* generic progress-bar/growth widget, shared across several phases (see game/HubTransitionAwaitMovieState.c) */
extern u8 lbl_802624E0;      /* generic fade-widget enable byte, shared likewise */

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

extern PadSlot *UpdatePadSystem(s32 port);
extern void MaybeResetTextWindows(void);
extern void MaybeSetTextRenderState(void);
 /* not yet independently landed */
extern void MaybeRestoreRenderState(void);
extern void MaybeFinishFrameCopy(void);
#include "game/fn_8013FD1C.h"

extern void BindTextTexture(s32 index);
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
 * yet - used here as the direct source of the title-screen pulse. */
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
 * and submits it as a single quad via fn_800A5E64. Shared by exactly 3 real
 * call sites (phase 2/title-prompt, phase 3/main-menu's one-shot entry
 * pose, phase 5/movie-wait's "came from the title screen" case) - all 3
 * are byte-identical in retail's own disasm (down to the stack-slot
 * offsets differing only by frame layout), strongly indicating retail
 * itself had this as one small helper, inlined at each call site under
 * -O4 auto-inline.
 */
static void ScaleBoxAboutCenterAndDraw(void *srcBox, f32 scale) {
    HubRect box = *(HubRect *) srcBox;
    f32 centerX = lbl_8029CBE4 * (box.x0 + box.x1);
    f32 centerY = lbl_8029CBE4 * (box.y0 + box.y1);

    box.x0 = (box.x0 - centerX) * scale + centerX;
    box.y0 = (box.y0 - centerY) * scale + centerY;
    box.x1 = (box.x1 - centerX) * scale + centerX;
    box.y1 = (box.y1 - centerY) * scale + centerY;

    fn_800A5E64(&box, g_menuCursorScaleMax);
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
static void DrawPulsingTitleBox(HubItem *item, void *box) {
    f32 angle = g_menuHighlightScaleSpeed * item->promptScale;
    f32 scale = lbl_8029CBFC * MaybeSin(angle) + g_menuCursorScaleMax;

    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 4, 0); /* blend mode 4 - alpha-blended, unlike the opaque backgrounds below (always mode 3) */
    MaybeSetTevStageParam(0, 0xd, 1, 1, 3, 0xe);
    MaybeFlushChannelState();
    ScaleBoxAboutCenterAndDraw(box, scale);
}

/* The shared opaque background-quad pair every phase 2/3/4/5 draw case
 * below starts with - 2 of the 5 title%s.cat sub-images MaybeHubTransitionEntry
 * (game/HubTransitionEntry.c) registers into the hub item's own texture-
 * cache entries at +0x78/+0x84 (their real bound-index sub-fields sit 8
 * bytes further in, +0x80/+0x8c, confirmed via game/SoundOptionsMenuDraw.c's
 * own identical +0x90/+0x98 pattern for the 5th slot) - i.e. THIS is the
 * real title-screen background render, shared by every hub-phase screen
 * that shows it (title prompt, main menu, options, movie-wait), not
 * exclusive to any one of them. */
static void DrawSharedHubBackground(HubItem *item) {
    BindTextTexture(item->entries[2].boundIndex);
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 3, 0);
    MaybeSetTevStageParam(0, 0xd, 1, 1, 3, 0xe);
    MaybeFlushChannelState();
    DrawQuad((TexturedRect *) g_hubTransitionHandlers + 0x28, 0x64);

    BindTextTexture(item->entries[3].boundIndex);
    MaybeFlushChannelState();
    DrawQuad((TexturedRect *) g_hubTransitionHandlers + 0x38, 0x64);
}

/* One of the interactive main menu's 3 items (0/1/2) - the icon graphic
 * itself (DrawQuadOffsetY, see game/DrawOffsetQuad.c) picked from a
 * highlighted/dim row pair (+0x20/+0x30 within the 3-row-tall icon atlas
 * at g_hubTransitionHandlers+0x38) based on whether `cursor==index`, then
 * shifted down by `index*0x20` to reach that item's own row. */
static void DrawMenuItemIcon(s32 cursor, s32 index) {
    s32 selected = (cursor == index);
    DrawQuadOffsetY((TexturedRect *) (g_hubTransitionHandlers + 0x38 + (selected ? 3 : 2) * 0x10), 0x64, index * 0x20);
}

/* The same item's own highlight/selection box, a separate decorative quad
 * (a different row pair per item, `4+2*index` vs `+1` when selected). */
static void DrawMenuItemBox(s32 cursor, s32 index) {
    s32 selected = (cursor == index);
    DrawQuad((TexturedRect *) g_hubTransitionHandlers + 0x38 + (selected + 4 + 2 * index) * 0x10, 0x32);
}

/* The interactive 3-item cursor list itself - shared verbatim by phase 3
 * (the main menu) and phase 5 (movie-wait, when it was entered from the
 * main menu rather than the title screen - see DrawMovieWaitBackground). */
static void DrawMenuItemList(s32 cursor) {
    DrawQuad((TexturedRect *) g_hubTransitionHandlers + 0x48, 0x64);
    DrawMenuItemIcon(cursor, 0);
    DrawMenuItemIcon(cursor, 1);
    DrawMenuItemIcon(cursor, 2);
    DrawMenuItemBox(cursor, 0);
    DrawMenuItemBox(cursor, 1);
    DrawMenuItemBox(cursor, 2);
}

/* Phase 0 (MaybeRunHubTransitionLoadSequence) draw case - the genuine
 * asset-streaming loading screen, crossfading between 2 OTHER title%s.cat
 * sub-images (+0x60/+0x6c, i.e. their bound-index sub-fields at +0x68/+0x74 -
 * disjoint from the +0x78/+0x84 pair every later phase's background uses)
 * keyed by the SAME 0-14 step counter phase 0's own update handler
 * advances (MainMenuState.initialized, offset 0x2 - reused here as the
 * loading sequence's own internal step, not an "initialized" flag). */
static void DrawLoadingScreenBackground(HubItem *item) {
    s32 step = item->initialized;

    if (step < 5) {
        MaybeDrawFullscreenGradientQuad(-1, -1);
    }

    if (step < 5) {
        BindTextTexture(item->entries[0].boundIndex);
    } else if (step < 10) {
        BindTextTexture(item->entries[1].boundIndex);
    }

    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 3, 0);
    MaybeSetTevStageParam(0, 0xd, 1, 1, 3, 0xe);
    MaybeFlushChannelState();

    if (step < 5) {
        DrawQuad((TexturedRect *) g_hubTransitionHandlers + 0xf0, 1);
    } else {
        DrawQuad((TexturedRect *) g_hubTransitionHandlers + 0x100, 1);
    }
}

/* Phase 2 (UpdateTitleScreenState, game/TitleScreenState.c) draw case -
 * THE REAL "PRESS START" TITLE SCREEN: the shared background pair plus the
 * continuous sinusoidal pulse box, unconditionally every single frame (no
 * one-shot gating at all, unlike phase 3's own copy of this same box
 * below) - this is the exact effect the user remembered. */
static void DrawTitleScreenBackground(HubItem *item) {
    DrawSharedHubBackground(item);
    DrawPulsingTitleBox(item, g_hubTransitionHandlers + 0xd8);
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
static void DrawMainMenuBackground(HubItem *item, s32 cursor) {
    DrawSharedHubBackground(item);

    if (item->initialized == 0) {
        DrawPulsingTitleBox(item, g_hubTransitionHandlers + 0xd8);
    } else {
        DrawMenuItemList(cursor);
    }
}

/* Phase 4 (MaybeUpdateSoundOptionsMenu, game/OptionsMenu.c) draw case - on
 * entry only, draws the shared background + pulse box (same as phase 2/3
 * above, reusing the identical 3-call pattern); every frame after that
 * defers entirely to the Options menu's own real, already-landed draw
 * routine (MaybeDrawSoundOptionsMenu, game/SoundOptionsMenuDraw.c), which
 * draws its own independent background from the shared pool's 5th slot. */
static void DrawOptionsBackground(HubItem *item) {
    if (item->initialized != 0) {
        MaybeDrawSoundOptionsMenu((OptionsMenuState *) item);
        return;
    }

    DrawSharedHubBackground(item);
    DrawPulsingTitleBox(item, g_hubTransitionHandlers + 0xd8);
}

/* Phase 5 (MaybeHubTransitionAwaitMovieState) draw case - a loading-bar-
 * then-play-movie gate. The `prevPhase == 0xa` (10) early-out below is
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
static void DrawMovieWaitBackground(HubItem *item, s32 cursor) {
    u8 prevPhase = item->prevPhase;

    if (prevPhase == 0xa) {
        return;
    }

    DrawSharedHubBackground(item);

    if (prevPhase == 2) {
        DrawPulsingTitleBox(item, g_hubTransitionHandlers + 0xd8);
    } else {
        DrawMenuItemList(cursor);
    }
}

/* Phase 8 (MaybeUpdateLanguageSettingScreen, game/OptionsLanguageSetting.c)
 * draw case - defers entirely to the already-landed, real language-select
 * widget draw routine. */
static void DrawLanguageSelectBackground(HubItem *item) {
    MaybeDrawLanguageSelectMenu(&item->languageBgEntry, &item->languageMenu);
}

/* Phases 0/2/3/4/5/8's real draw dispatch (jumptable_80166C30, a 9-entry
 * table read by MaybeUpdateLoadingScreenState below, keyed by the SAME
 * `phase` byte the update-side g_hubTransitionHandlers dispatch uses).
 * Phases 1/6/7 (and 9, out of this table's own range) draw nothing - no
 * jumptable entry does anything but fall straight through to the shared
 * tail below. */
static void DrawHubPhase(HubItem *item, s32 phase, s32 cursor) {
    switch (phase) {
    case 0:
        DrawLoadingScreenBackground(item);
        break;
    case 2:
        DrawTitleScreenBackground(item);
        break;
    case 3:
        DrawMainMenuBackground(item, cursor);
        break;
    case 4:
        DrawOptionsBackground(item);
        break;
    case 5:
        DrawMovieWaitBackground(item, cursor);
        break;
    case 8:
        DrawLanguageSelectBackground(item);
        break;
    default:
        break;
    }
}

/**
 * @note Address: 0x80024D28
 * @note Size: 0xB4C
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
 * The `xHeld`-gated `fn_800B9B10`/`fn_800BFC14`/`fn_800BC618` block (phase
 * 6 excluded, using `item->helpOverlayHandle`) is the Help message overlay
 * shown while holding X (CONFIRMED by the user directly from in-game
 * screenshots) - allocates it via the shared hint/message-box widget
 * factory `fn_800BFC14` while X is held and none is up yet, releases it via
 * `fn_800BC618` once X is released (independently confirmed real: the
 * hub's own not-yet-ported exit function, .text:0x8002599C, frees the
 * exact same field via the same `fn_800BC618` call on teardown). The
 * separate `fn_800BB594`/`fn_800BC998`/`MaybeAdvanceGrowState`/
 * `MaybeUpdateFadeState` calls right after it are a DIFFERENT,
 * still-unidentified generic growth/fade-widget update - structurally
 * confirmed via disasm but not independently understood beyond that.
 * `item`'s real type/layout (game/HubItem.h) is now fully confirmed
 * though, including its real 0x500-byte GameHeapAlloc size - see that
 * header for the complete derivation - so this field is a named struct
 * member rather than a raw offset cast even though its purpose isn't
 * further identified (same convention as game/GameState.h's own
 * `PlayerRecord` pad/field style).
 *
 * NonMatching, real logic/call-order/globals confirmed via direct disasm
 * (every branch, struct field, and call site read and cross-checked
 * against this file's own draw-side callers), not yet raw_bytes_match-
 * diffed - a function this size is not expected to be a close numeric
 * match, only a correct one.
 */
void MaybeUpdateLoadingScreenState(s32 tickCount) {
    HubPhaseHandler *handlers = (HubPhaseHandler *) g_hubTransitionHandlers;
    HubItem *item = lbl_8029C098;
    f32 delta = (lbl_8029C06C != 0) ? lbl_8029CC14 : lbl_8029CC10;
    s32 i;
    s32 phase;

    if (item->promptScale > lbl_8029CC18) {
        item->promptScale -= lbl_8029CC18;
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

        if (result >= 0 && result != phase) {
            item->prevPhase = (u8) phase;
            item->phase = (u8) result;
            item->initialized = 0;
            item->xHeld = 0;
        }

        phase = item->phase;
        if (phase != 6) {
            if (item->xHeld != 0) {
                if (item->helpOverlayHandle == NULL) {
                    s32 mask = (phase == 4) ? 6 : 0;
                    s32 growAmount = fn_800B9B10(9);
                    item->helpOverlayHandle = fn_800BFC14(mask, -1, growAmount);
                }
            } else if (item->helpOverlayHandle != NULL) {
                fn_800BC618(item->helpOverlayHandle);
                item->helpOverlayHandle = NULL;
            }
        }

        fn_800BB594(((PadSlot *) g_padStatus)->trg, delta);
        fn_800BC998(((PadSlot *) g_padStatus)->trg, delta);

        if (lbl_80262520[0] != 0) {
            MaybeAdvanceGrowState(lbl_80262520, delta);
        }
        if (lbl_802624E0 != 0) {
            MaybeUpdateFadeState(&lbl_802624E0, delta);
        }
    }

    MaybeResetTextWindows();
    MaybeSetTextRenderState();

    phase = item->phase;
    if (phase <= 8) {
        DrawHubPhase(item, phase, item->cursor);
    }

    fn_800BB32C();
    fn_800BC8B8();

    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 0);
    if (item->frameCopyPending != 0) {
        fn_800BEC88();
        if (item->textRenderPending != 0) {
            MaybeInitTextRenderState();
        }
    }
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);

    if (lbl_80262520[0] != 0) {
        fn_8013FD1C(lbl_80262520);
    }
    if (lbl_802624E0 != 0) {
        fn_8013F0F0();
    }

    MaybeRestoreRenderState();
    MaybeFinishFrameCopy();

    if (item->frameCopyPending != 0) {
        Thunk_800BEC64(&item->frameCopyPending);
    }
}
