#include <dolphin/types.h>
#include "game/sweep_data/fn_8009E868.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/ProbeCardStatus.h"
#include "game/PadTriggerPopup.h"
#include "game/ShowSaveScreenMessage.h"
#include "game/MemoryCardConfirmPopup.h"

/**
 * @note Address: 0x8009E868
 * @note Size: 0x104
 * @note Match: 100% (fuzzy)
 *
 * Save-screen state (GAME_STATE_SAVE_SCREEN)'s own sub-state handler -
 * real caller: UpdateSaveScreenState (game/UpdateSaveScreenState.c),
 * entry 8 of its own 15-entry `g_saveScreenStateHandlers`
 * function-pointer dispatch table (indexed by `state->phase`, called
 * `(state, pad, dt)` - `pad`/`dt` unused here).
 *
 * One-time init (guarded by the byte flag at `state->subStep`): calls
 * `ShowSaveScreenMessage(state, 0x11)`, opens/starts something via
 * `OpenMemoryCardConfirmPopupAt(0x1B3, 0x154, 0)` caching its handle into `state->popup`.
 *
 * Every tick: polls `ProbeCardStatus(state, 0)` - result 3 also sets
 * `state->messageKind` to 1; results 2/3/anything>=4/negative all set the
 * return value to 1, results 0/1 leave it at -1. If still -1,
 * additionally polls `GetPadTriggerPopupResult(state->popup, &result)`: a nonzero
 * poll result with a zero `result` sets the return value to 0xB, a
 * nonzero `result` sets it to 0 and clears `state->saveResult`. Once the
 * return value is no longer -1, sets bit 0x4 on `state->widget`'s
 * flags, closes the handle via `ReleasePadTriggerPopupRecord(state->popup)`,
 * and clears `state->popup`.
 */
s32 fn_8009E868(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    s32 result;
    s32 pollResult;

    result = -1;

    if (state->subStep == 0) {
        ShowSaveScreenMessage(state, 0x11);
        state->popup = OpenMemoryCardConfirmPopupAt(0x1B3, 0x154, 0);
        state->subStep = 1;
    }

    switch (ProbeCardStatus(state, 0)) {
    case 0:
    case 1:
        break;

    case 3:
        state->messageKind = 1;
        /* fallthrough */
    default:
        result = 1;
        break;
    }

    if (result == -1 && GetPadTriggerPopupResult(state->popup, &pollResult) != 0) {
        if (pollResult == 0) {
            result = 0xB;
        } else {
            result = 0;
            state->saveResult = 0;
        }
    }

    if (result != -1) {
        state->widget->flags |= 4;
        ReleasePadTriggerPopupRecord(state->popup);
        state->popup = NULL;
    }

    return result;
}
