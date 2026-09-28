#include <dolphin/types.h>
#include "game/sweep_data/fn_8009DE74.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/ProbeCardStatus.h"
#include "game/PadTriggerPopup.h"
#include "game/ShowSaveScreenMessage.h"
#include "game/MemoryCardConfirmPopup.h"

/**
 * @note Address: 0x8009DE74
 * @note Size: 0x104
 * @note Match: 100% (fuzzy)
 *
 * Save-screen state (GAME_STATE_SAVE_SCREEN)'s own sub-state handler -
 * real caller: UpdateSaveScreenState (game/UpdateSaveScreenState.c),
 * entry 14 of its own 15-entry `g_saveScreenStateHandlers`
 * function-pointer dispatch table (indexed by `state->phase`, called
 * `(state, pad, dt)` - `pad`/`dt` unused here). One-time init calling
 * `ShowSaveScreenMessage(state, 0xF)` / `OpenMemoryCardConfirmPopupAt(0x1B3, 0x154, 0)`,
 * then polls `ProbeCardStatus(state, 0)` (case 3 additionally sets `messageKind`),
 * then `GetPadTriggerPopupResult` (translating its poll result to 0xB/0/-1), and on
 * completion hides `state->widget` (flags bit 4) and closes `state->popup`
 * via `ReleasePadTriggerPopupRecord`.
 */
s32 fn_8009DE74(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    s32 result;
    s32 pollResult;

    result = -1;

    if (state->subStep == 0) {
        ShowSaveScreenMessage(state, 0xF);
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
