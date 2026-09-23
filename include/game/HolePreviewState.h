#ifndef _GAME_HOLEPREVIEWSTATE
#define _GAME_HOLEPREVIEWSTATE

#include <dolphin/types.h>
#include "game/GameSystem.h"

/* Real per-frame state for GAME_STATE_HOLE_PREVIEW (19) - the "<World> /
 * Hole N" aerial course-layout map shown between holes (see
 * include/game/GameState.h's own enum comment for the real screenshot
 * evidence and the 13->14->19->20 VS-mode chain this state sits in).
 * Allocated/freed as a single GameHeapAlloc'd blob pointed to by the real
 * global `lbl_8029C1A0` (see game/OSInternalStateGap1a.c's own placeholder
 * `u8 lbl_8029C1A0[0x8]` reservation and game/HolePreviewState.c's already-
 * landed `MaybeExitHolePreviewState`, which frees it) - `MaybeInitHolePreviewState`
 * itself (0x800C6708, the function that actually allocates it and would
 * confirm its real total size) is NOT decompiled yet, so only the fields
 * touched by MaybeUpdateHolePreviewState/MaybeUpdateHolePreviewLogic below
 * are named; total struct size is unconfirmed. */
typedef struct HolePreviewState {
    PadSlot *pads[4];    /* 0x00: this catch-up-tick's 4 cached PadSlot pointers, refreshed every tick (same shape as VsArenaSetupState.pads/CharacterSelectState.pads) */
    u8 pad10[0x14 - 0x10]; /* 0x10: unconfirmed */
    s32 stickXAccum;     /* 0x14: pad 0's accumulated horizontal stick tilt (deadzone-integrated, wraps at +-500 by +-200 - same idiom as VsArenaSetupState.stickXAccum) */
    s32 stickYAccum;     /* 0x18: pad 0's accumulated vertical stick tilt */
    f32 timer;           /* 0x1C: counts down by a fixed 1/30s tick each catch-up frame; crossing below 0.0 re-targets AND re-arms itself (see MaybeUpdateHolePreviewLogic) */
    u8 frameCounter;     /* 0x20: incremented once per catch-up tick, real consumer not confirmed here */
    u8 useRandomRetarget; /* 0x21: alternates the timer's own re-arm value between a deterministic MTRandom-seeded curve and a plain MTRandomSmall() coin-flip */
    u8 mode;             /* 0x22: the real "mode" byte include/game/GameState.h's own enum comment already documented from the byte-relocation scan - a 2-choice (0/1) cursor moved by up/down, PLUS 2 internal-only sentinel values (2/3) MaybeUpdateHolePreviewLogic itself can set as a deferred/pending action */
    u8 xHeld;            /* 0x23: 1 while PAD_BUTTON_X is held on pad 0 this tick - gates whether MaybeUpdateHolePreviewState draws the aerial map overlay at all */
    u8 pendingAction;    /* 0x24: 0 = normal per-frame draw; nonzero = a one-shot deferred action MaybeUpdateHolePreviewLogic queued (world-not-yet-cleared/tutorial-gate cases) - makes MaybeUpdateHolePreviewState take its alternate (AdvanceHolePreviewPendingAction per-catch-up-tick) branch next call instead of the normal map draw */
    u8 promptPhase;      /* 0x25: AdvanceHolePreviewPendingAction's own 4-phase sub-state counter (0=arm, 1=alloc+create message text window, 2=wait for close then dispatch the real followup, 3+=done) - see that function's own header comment */
    u8 pad26[0x28 - 0x26]; /* 0x26-0x27: unconfirmed */
    s32 *frameCopyPendingPtr; /* 0x28: nonzero -> MaybeUpdateHolePreviewState calls fn_800BEC88(this) then, later, passes this SAME pointer to ForwardToDrainMessageQueue (real `s32*` signature per game/sweep_800BEC50.h, same shape as game/HubTransitionUpdate.c's own `&item->frameCopyPending` caller) */
    u32 needsInitTextRenderState; /* 0x2C: nonzero -> MaybeUpdateHolePreviewState calls MaybeInitTextRenderState(this) this frame (really a TextWindowState*, game/MaybeInitTextRenderState.c, stored generically) */
    u8 fadeA[8];         /* 0x30: opaque fade-counter blob passed to FadeUpPicwickOverlay (increment-and-ceiling-clamp)/FadeDownPicwickOverlay (decrement-and-floor-clamp) - real internal shape unconfirmed, size taken from the 0x30/0x38 stride */
    u8 fadeB[8];         /* 0x38: the OTHER of the same pair - whichever of fadeA/fadeB is NOT the current `mode`'s own panel fades in while the other fades out (a crossfade between the 2 mode choices' own UI panels) */
} HolePreviewState;

/* GAME_STATE_HOLE_PREVIEW (19)'s real per-frame update - see
 * include/game/GameState.h's own enum comment for the full evidence this
 * pass confirmed (real address 0x800C5ABC, size 0x3A0). Called by MainLoop
 * as `update(elapsedFrames, &g_gameStates[19])` per the project's standard
 * `void(s32, void*)` MainLoop update-dispatch shape (the 2nd argument is
 * dead here - never read). */
void MaybeUpdateHolePreviewState(s32 elapsedFrames);

/* The real per-catch-up-tick pad/state-machine driver behind
 * MaybeUpdateHolePreviewState (was fn_800C6080, real address 0x800C6080,
 * size 0x438) - see that function's own header comment and
 * include/game/GameState.h's enum entry for the full evidence trail. This
 * is the ONLY place in the whole retail binary that stores literal 20
 * (GAME_STATE_VS_ARENA) into g_nextGameStateIndex (mode 1's confirm
 * branch below), confirming GAME_STATE_HOLE_PREVIEW as the real forward
 * trigger into VS Mode's per-hole re-setup. Runs `catchUpFrames` times
 * (the standard 30Hz-vs-60Hz catch-up idiom this project's other per-
 * frame update loops already use - see VsArenaSetupState/
 * CharacterSelectState's own identical `for (i=0;i<elapsedFrames;i++)`
 * pad-poll shape): each tick re-reads all 4 controllers, synthesizes
 * stick-tilt "phantom d-pad" trg bits into the SAME accumulator idiom as
 * VsArenaSetupState.stickXAccum/stickYAccum, and on a fresh A-button press
 * dispatches state->mode:
 *   mode 0 (Course Select) - confirm inspects g_currentSaveSlot's own
 *     +0x42 "world cleared" bitmask (see include/game/SaveSlotState.h):
 *     if no world is cleared yet, sets state->pendingAction = 1 (nothing
 *     else world-mapped to try yet); else if the "rounds played" counter
 *     at +0x3A has hit 15 AND the tutorial-completed bit (+0x42 & 0x40)
 *     is still clear, sets state->pendingAction = 2 (nudge the tutorial);
 *     otherwise requests GAME_STATE_COURSE_SELECT (3).
 *   mode 1 (VS Arena) - confirm unconditionally requests GAME_STATE_VS_ARENA
 *     (20) - THE confirmed 19->20 edge.
 *   A fresh B press unconditionally requests nextState 11
 *     (GAME_STATE_SAVE_SLOT_SELECT) regardless of mode - RESOLVED 2026-09-05:
 *     this is the real save-slot-select screen (see that enum value's own
 *     updated comment in include/game/GameState.h), i.e. a mid-round B
 *     press quits straight back to the top-level save/profile picker.
 *   A fresh X-hold-release edge does nothing extra here (xHeld is simply
 *     re-sampled every tick by the block above; it just gates the OTHER
 *     function's map-overlay draw).
 * Every tick unconditionally re-clamps the fadeA/fadeB crossfade pair
 * toward whichever panel `mode` currently selects, advances the ambient
 * ticker (timer/frameCounter/useRandomRetarget - a randomized re-arm
 * period feeding the SAME AdvanceScreenFadeOverlay "grow state" ticker
 * Champion-mode gameplay uses on `g_screenFadeOverlay`, i.e. this screen keeps
 * background ambient animation running while the player decides), and
 * ticks the actor manager via TickChampionActorManagerFrame. */
void MaybeUpdateHolePreviewLogic(HolePreviewState *state, s32 catchUpFrames);

/* Real address 0x800C64B8, size 0x214 - GAME_STATE_HOLE_PREVIEW (19)'s
 * "mode panel" content draw, called every normal-path frame by
 * MaybeUpdateHolePreviewState once frame updates aren't suspended. See
 * game/DrawHolePreviewModeSelector.c's own header comment for the full
 * draw-order writeup. */
void DrawHolePreviewModeSelector(HolePreviewState *state);

/* Real address 0x800C5E5C, size 0x224 - the "not ready yet" one-shot
 * deferred-action state machine MaybeUpdateHolePreviewState runs once
 * per catch-up tick while state->pendingAction is nonzero, instead of
 * the normal per-frame draw path. See game/AdvanceHolePreviewPendingAction.c's
 * own header comment for the full phase-by-phase writeup. `pad`/`dt` are
 * read by neither of this project's confirmed call sites (always
 * `g_padStatus`/the fixed 1/30s tick constant) - real per-tick purpose
 * unconfirmed, flagged honestly rather than dropped from the signature. */
s32 AdvanceHolePreviewPendingAction(HolePreviewState *state, PadSlot *pad, f32 dt);

#endif
