#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/MaybeSetScreenFadeOverlayThresholds.h"
#include "game/CardWorkerJobs.h"
#include "game/MaybeStopCardWorkerThread.h"
#include "game/MaybeGetConfigField0x30.h"

extern void *g_actorManager;

extern s32 kSaveScreenFadeColorStart[4]; /* {0,0,0,0} - confirmed via direct DOL byte read */
extern s32 kSaveScreenFadeColorEnd[4]; /* {0,0,0,1.0f} - confirmed via direct DOL byte read */
extern f32 lbl_8029EB38; /* MaybeSetScreenFadeOverlayThresholds's own trailing e/f args - real role not confirmed */
extern f32 lbl_8029EB4C;

extern u8 g_screenFadeOverlay[0xA0];
extern void SetScreenFadeOverlayEasingType(void *overlay, s32 easingType); /* no shared header exists project-wide for this one yet */
/* MaybeSubmitCardUnmountJob(0)/MaybeStopCardWorkerThread(0) (was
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
 *
 * Movie state (GAME_STATE_SAVE_SCREEN)'s own "wait for playback to finish,
 * then fade to black and transition" sub-state handler - real caller:
 * MaybeUpdateSaveScreenState (game/MaybeUpdateSaveScreenState.c), entries 3 and 4
 * of its own 15-entry `g_saveScreenStateHandlers` function-pointer dispatch table
 * (indexed by `state->unk0`, called `(state, pad, dt)` - `pad`/`dt`
 * unused here, kept for signature consistency with sibling entries per
 * kero_dispatch_table_signature_consistency; all 14 distinct entries of
 * the table are now landed, see game/MaybeUpdateSaveScreenState.c's own
 * top comment for the full list). Uses the SAME
 * shared `g_screenFadeOverlay` lerped-RGBA-color/GX_QUADS-draw mechanism
 * CharacterSelectState.c's own MaybeCharacterSelectConfirmPhase already
 * established (see kero_lbl_80262520_grow_widget_mechanism memory for
 * the full traced MaybeSetScreenFadeOverlayThresholds->MaybeDrawScreenFadeOverlay->MaybeLerpScreenFadeOverlay chain), with
 * real confirmed data kSaveScreenFadeColorStart{0,0,0,0} ->
 * kSaveScreenFadeColorEnd{0,0,0,1.0f}: a fade TO black, the reverse of
 * game/MaybeInitLoadingScreenState.c's own fade FROM black. `state`'s
 * own `+0x6C` byte gates an actual movie-playback wait
 * (MaybeGetConfigField0x30 polls completion); the final transition
 * branches on `g_actorManager->unk44->unk18` (0 vs 1) to pick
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
s32 fn_8009EF48(void *state, PadSlot *pad, f32 dt) {
    void *actor = *(void **) ((u8 *) g_actorManager + 0x44);
    u8 *overlay = g_screenFadeOverlay;

    if (*(u8 *) ((u8 *) state + 2) == 0) {
        s32 thresholdsA[4] __attribute__((aligned(16)));
        s32 thresholdsB[4] __attribute__((aligned(16)));

        thresholdsA[0] = kSaveScreenFadeColorStart[0];
        thresholdsA[1] = kSaveScreenFadeColorStart[1];
        thresholdsA[2] = kSaveScreenFadeColorStart[2];
        thresholdsA[3] = kSaveScreenFadeColorStart[3];
        thresholdsB[0] = kSaveScreenFadeColorEnd[0];
        thresholdsB[1] = kSaveScreenFadeColorEnd[1];
        thresholdsB[2] = kSaveScreenFadeColorEnd[2];
        thresholdsB[3] = kSaveScreenFadeColorEnd[3];

        MaybeSetScreenFadeOverlayThresholds(overlay, 2, thresholdsA, thresholdsB,
            kSaveScreenFadeColorEnd[2], kSaveScreenFadeColorEnd[1], kSaveScreenFadeColorEnd[0], kSaveScreenFadeColorEnd,
            lbl_8029EB38, lbl_8029EB4C);
        SetScreenFadeOverlayEasingType(overlay, 1);

        if (*(u8 *) ((u8 *) state + 0x6C) != 0) {
            MaybeSubmitCardUnmountJob(0);
        } else {
            MaybeStopCardWorkerThread(0);
        }

        *(u8 *) ((u8 *) state + 2) = 1;
    }

    if (*(u8 *) ((u8 *) state + 0x6C) != 0) {
        if (MaybeGetConfigField0x30() != 0) {
            return -1;
        }
        *(u8 *) ((u8 *) state + 0x6C) = 0;
        MaybeStopCardWorkerThread(0);
    }

    if (*(f32 *) (overlay + 4) >= *(f32 *) (overlay + 8)) {
        if (MaybeGetConfigField0x30() != 0) {
            if (*(s32 *) ((u8 *) actor + 0x18) == 1) {
                g_nextGameStateIndex = 0;
                g_gameStateFlags |= 0x1000;
            } else {
                g_gameStateFlags |= 0x1000;
                g_nextGameStateIndex = g_prevGameStateIndex;
            }
        }
    }

    return -1;
}
