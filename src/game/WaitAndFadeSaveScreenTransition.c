#include <dolphin/types.h>
#include "game/SaveSlotSelectState.h"
#include "game/sweep_data/WaitAndFadeSaveScreenTransition.h"
#include "game/Scene.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/CardWorkerJobs.h"
#include "game/StopCardWorkerThread.h"
#include "game/GetCardWorkerResult.h"
#include "game/ScreenFadeOverlay.h"
#include "game/FadeColors.h"
#include "game/Color4f.h"


extern const f32 lbl_8029EB38; /* SetScreenFadeOverlayThresholds's own trailing e/f args - real role not confirmed */
extern const f32 lbl_8029EB4C;

#include "game/SetScreenFadeOverlayEasingType.h"
/* SubmitCardUnmountJob(0)/StopCardWorkerThread(0) (was
 * fn_800AF078/fn_800AE764 - see include/game/CardWorkerState.h for the
 * full card-worker-thread cluster): unmount channel 0's memory card and
 * tell the background card-job worker thread to exit. Reused verbatim
 * at every other g_screenFadeOverlay-completion site in the project
 * (game/GameBoot.c, game/InitConfigDependentState.c,
 * game/fn_8009D238.c, game/fn_8009DF78.c) - a generic shared "leaving
 * a card-using screen" cleanup pair, not something specific to Movie
 * state. */

/**
 * @note Address: 0x8009EF48
 * @note Size: 0x1A4
 * @note Match: 65.52% (fuzzy)
 *
 * Movie state (GAME_STATE_SAVE_SCREEN)'s own "wait for playback to finish,
 * then fade to black and transition" sub-state handler - real caller:
 * UpdateSaveScreenState (game/UpdateSaveScreenState.c), entries 3 and 4
 * of its own 15-entry `g_saveScreenStateHandlers` function-pointer dispatch table
 * (indexed by `state->phase`, called `(state, pad, dt)` - `pad`/`dt`
 * unused here, kept for signature consistency with sibling entries per
 * kero_dispatch_table_signature_consistency; all 14 distinct entries of
 * the table are now landed, see game/UpdateSaveScreenState.c's own
 * top comment for the full list). Uses the SAME
 * shared `g_screenFadeOverlay` lerped-RGBA-color/GX_QUADS-draw mechanism
 * CharacterSelectState.c's own CharacterSelectConfirmPhase already
 * established (see kero_lbl_80262520_grow_widget_mechanism memory for
 * the full traced SetScreenFadeOverlayThresholds->DrawScreenFadeOverlay->LerpScreenFadeOverlay chain), with
 * real confirmed data kSaveScreenFadeColorStart{0,0,0,0} ->
 * kSaveScreenFadeColorEnd{0,0,0,1.0f}: a fade TO black, the reverse of
 * game/InitFrontEndState.c's own fade FROM black. `state->cardMounted`
 * gates a wait for the memory card unmount
 * (GetCardWorkerResult polls completion); the final transition
 * branches on `g_scene->unk44->unk18` (0 vs 1) to pick
 * `g_prevGameStateIndex` vs a fixed `0` as the next state - real
 * meaning of that field not independently confirmed.
 *
 * NonMatching: real logic 100% confirmed (every call/global/branch
 * condition matches ground-truth disasm instruction-for-instruction,
 * just different registers). Caching `g_screenFadeOverlay`'s address into
 * its own local at function-top (used 3x total) recovered a missing
 * callee-saved register retail keeps (92->84 real word diffs, closed
 * the frame-size gap entirely) but the remainder wasn't chased further
 * given the size of this cluster - see configure.py's own comment.
 */
s32 WaitAndFadeSaveScreenTransition(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    void *actor = g_scene->eventRecords;
    ScreenFadeOverlay *overlay = &g_screenFadeOverlay;

    if (state->subStep == 0) {
        AlignedColor4f colorStart;
        AlignedColor4f colorEnd;

        colorStart.c = kSaveScreenFadeColorStart;
        colorEnd.c = kSaveScreenFadeColorEnd;

        SetScreenFadeOverlayThresholds(overlay, 2, &colorStart.c, &colorEnd.c, lbl_8029EB38, lbl_8029EB4C);
        SetScreenFadeOverlayEasingType(overlay, 1);

        if (state->cardMounted != 0) {
            SubmitCardUnmountJob(0);
        } else {
            StopCardWorkerThread(0);
        }

        state->subStep = 1;
    }

    if (state->cardMounted != 0) {
        if (GetCardWorkerResult() != 0) {
            return -1;
        }
        state->cardMounted = 0;
        StopCardWorkerThread(0);
    }

    if (overlay->elapsed >= overlay->duration) {
        if (GetCardWorkerResult() != 0) {
            if (*(s32 *) ((u8 *) actor + 0x18) == 1) {
                g_nextGameStateIndex = 0;
                g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            } else {
                g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                g_nextGameStateIndex = g_prevGameStateIndex;
            }
        }
    }

    return -1;
}
