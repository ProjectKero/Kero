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
 *
 * Save screen phases 3 and 4: fades to black (kSaveScreenFadeColorStart
 * to kSaveScreenFadeColorEnd), unmounting the memory card if it is
 * mounted (otherwise just stopping the card worker) and waiting for that
 * job. Once the fade is done and the card worker is idle it leaves the
 * save screen: to state 0 if the scripts' dialogue answer was yes, else
 * back to the previous state. `pad` and `dt` are unused.
 */
s32 WaitAndFadeSaveScreenTransition(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    ActorEventRecordManager *events = g_scene->eventRecords;

    if (state->subStep == 0) {
        AlignedColor4f colorStart;
        AlignedColor4f colorEnd;

        colorStart.c = kSaveScreenFadeColorStart;
        colorEnd.c = kSaveScreenFadeColorEnd;

        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 2, &colorStart.c, &colorEnd.c, lbl_8029EB38, lbl_8029EB4C);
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
        if (events->dialogChoice != 1) {
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = g_prevGameStateIndex;
        } else {
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = 0;
        }
    }

    return -1;
}
