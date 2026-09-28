#include <dolphin/types.h>
#include "game/SaveSlotSelectState.h"
#include "game/sweep_data/UpdateSaveCardMountPhase.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/GetCardWorkerResult.h"
#include "game/CardWorkerJobs.h"

/**
 * @note Address: 0x8009EC90
 * @note Size: 0xF8
 * @note Match: 100% (fuzzy)
 *
 * Save-screen state (GAME_STATE_SAVE_SCREEN)'s own sub-state handler -
 * real caller: UpdateSaveScreenState (game/UpdateSaveScreenState.c),
 * entry 5 of its own 15-entry `g_saveScreenStateHandlers`
 * function-pointer dispatch table (indexed by `state->phase`, called
 * `(state, pad, dt)` - `pad`/`dt` unused here). One-time init (guarded
 * by the byte flag at `state->subStep`) calls
 * `SubmitCardMountJob(0, state+0x2D49E0)` to mount the memory card
 * into a work area embedded in this save-screen state, then every tick
 * dispatches on `GetCardWorkerResult()`'s result (the mount job's
 * own cached CARD_RESULT_* completion code) to pick the next sub-state
 * (`state->messageKind`, or `state->cardMounted` for the 0 case) and a return
 * status code.
 */
s32 UpdateSaveCardMountPhase(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    s32 result;

    if (state->subStep == 0) {
        SubmitCardMountJob(0, state->workArea);
        state->subStep = 1;
    }

    result = GetCardWorkerResult();
    switch (result) {
    case 0:
        state->cardMounted = 1;
        return 6;

    case -13:
    case -6:
        state->messageKind = 2;
        return 0xA;

    case -3:
        state->messageKind = 1;
        return 0xC;

    case -2:
        state->messageKind = 5;
        return 0xC;

    case -5:
    case -128:
        state->messageKind = 4;
        return 0xC;

    default:
        return -1;
    }
}
