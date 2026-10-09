#ifndef GAME_HOLEPREVIEWSTATECLUSTER_H
#define GAME_HOLEPREVIEWSTATECLUSTER_H

#include <dolphin/types.h>
#include "game/TextWindow.h"
#include "game/Movie.h"
#include "game/GameSystem.h"
#include "game/GameSystem_2.h"
#include "game/OverlayFade.h"
#include "game/HolePreviewState.h"

/* GAME_STATE_HOLE_PREVIEW (19)'s real per-frame update - see
 * include/game/GameState.h's own enum comment for the full evidence this
 * pass confirmed (real address 0x800C5ABC, size 0x3A0). Called by MainLoop
 * as `update(elapsedFrames, &g_gameStates[19])` per the project's standard
 * `void(s32, void*)` MainLoop update-dispatch shape (the 2nd argument is
 * dead here - never read). */
void UpdateHolePreviewState(s32 elapsedFrames);

/* Real address 0x800C5E5C, size 0x224 - the "not ready yet" one-shot
 * deferred-action state machine UpdateHolePreviewState runs once
 * per catch-up tick while state->pendingAction is nonzero, instead of
 * the normal per-frame draw path. See game/AdvanceHolePreviewPendingAction.c's
 * own header comment for the full phase-by-phase writeup. `pad`/`dt` are
 * read by neither of this project's confirmed call sites (always
 * `g_padStatus`/the fixed 1/30s tick constant) - real per-tick purpose
 * unconfirmed, flagged honestly rather than dropped from the signature. */
s32 AdvanceHolePreviewPendingAction(HolePreviewState *state, PadSlot *pad, f32 dt);

/* The real per-catch-up-tick pad/state-machine driver behind
 * UpdateHolePreviewState (was fn_800C6080, real address 0x800C6080,
 * size 0x438) - see that function's own header comment and
 * include/game/GameState.h's enum entry for the full evidence trail. This
 * is the ONLY place in the whole retail binary that stores literal 20
 * (GAME_STATE_VS_ARENA) into g_nextGameStateIndex (mode 1's confirm
 * branch below), confirming GAME_STATE_HOLE_PREVIEW as the real forward
 * trigger into VS Mode's per-hole re-setup. Runs `catchUpFrames` times
 * (the standard 30Hz-vs-60Hz catch-up idiom this project's other per-
 * frame update loops already use - see VsArenaSetupState/
 * PlanetSelectState's own identical `for (i=0;i<elapsedFrames;i++)`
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
 *     otherwise requests GAME_STATE_WORLD_HUB (3).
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
 * ticks the scene via TickChampionSceneFrame. */
void UpdateHolePreviewLogic(HolePreviewState *state, s32 catchUpFrames);

/* Real address 0x800C64B8, size 0x214 - GAME_STATE_HOLE_PREVIEW (19)'s
 * "mode panel" content draw, called every normal-path frame by
 * UpdateHolePreviewState once frame updates aren't suspended. See
 * game/DrawHolePreviewModeSelector.c's own header comment for the full
 * draw-order writeup. */
void DrawHolePreviewModeSelector(HolePreviewState *state);

void ExitHolePreviewState(void);
void InitHolePreviewState(void);

#endif
