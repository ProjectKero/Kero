#include <dolphin/types.h>
#include "game/sweep_data/fn_8009E0C4.h"
#include <string.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/GetCardWorkerResult.h"
#include "game/ProbeCardStatus.h"
#include "game/PadTriggerPopup.h"
#include "game/ShowSaveScreenMessage.h"
#include "game/CardWorkerJobs.h"
#include "game/MemoryCardConfirmPopup.h"

extern char kRibbitKingSaveMagic[0xB]; /* "RibbitKing\0" - see game/ValidateSaveRecordMagicChecksum.c's own top comment for the
                                         * full identification of this save-record validation magic string. */

/**
 * @note Address: 0x8009E0C4
 * @note Size: 0x224
 * @note Match: 100% (fuzzy)
 *
 * Save-screen state (GAME_STATE_SAVE_SCREEN)'s own sub-state handler - real caller:
 * UpdateSaveScreenState (game/UpdateSaveScreenState.c), entry 9 of its own
 * 15-entry `g_saveScreenStateHandlers` function-pointer dispatch table (indexed by
 * `state->phase`, called `(state, pad, dt)` - `pad`/`dt` unused here, kept for
 * signature consistency with sibling entries per
 * kero_dispatch_table_signature_consistency). Unlike its siblings,
 * `state->subStep` here is a genuine 4-value sub-phase index (0-3), not just a
 * one-time-init boolean flag:
 *  - phase 0: scans the first `state->recordCount` `state->records` for one
 *    whose file name equals `kRibbitKingSaveMagic`
 *    ("RibbitKing\0", see game/ValidateSaveRecordMagicChecksum.c's own top comment) - if none
 *    found, returns 1 immediately; on a match, opens/starts something via
 *    `ShowSaveScreenMessage(state, 3)`/`OpenMemoryCardConfirmPopupAt(0x1B3, 0x154, 1)` (the SAME
 *    "open" pair game/fn_8009E2E8.c/game/fn_8009E868.c already use, just
 *    different trailing constants), caches the handle into `state->popup`,
 *    and advances to phase 1.
 *  - phase 1: polls `ProbeCardStatus(state, 0)` (same family as
 *    game/fn_8009ED88.c/game/fn_8009E03C.c/game/fn_8009E2E8.c/
 *    game/fn_8009E868.c); a result outside `[0,2)` sets the return value to
 *    1. If still unset, also polls `GetPadTriggerPopupResult(state->popup, &result)`: a
 *    nonzero poll result with a zero `result` advances `state->subStep` to the
 *    next phase, a nonzero `result` sets the return value to 0 and clears
 *    `state->saveResult`. Closes the handle (same widget-hide +
 *    `ReleasePadTriggerPopupRecord` + clear `popup` sequence as game/fn_8009E868.c) unless
 *    the return value is still unset AND the phase just advanced to 1
 *    (i.e. keeps the handle open only while transitioning phase 0->1 with
 *    nothing else to report yet).
 *  - phase 2: the SAME magic-string scan loop as phase 0 (a real retail
 *    code duplication, not a shared helper - see
 *    kero_branch_duplication_pattern memory) - not found sets the return
 *    value to 1; found calls `SubmitCardDeleteJob(0, record->fileNo)` and
 *    advances `state->subStep` to the next phase.
 *  - phase 3: dispatches on `GetCardWorkerResult()`'s result - -1
 *    leaves the return value unset, -5 sets it to 0xC (`state->messageKind`=0xD),
 *    0 sets `state->messageKind` to 0 and the return value to 1, anything else
 *    just sets the return value to 1.
 *  - any other `state->subStep` value (4+): no-op, returns -1 (unset).
 */
s32 fn_8009E0C4(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    s32 result;
    s32 pollResult;
    s32 pollResult2;
    s32 index;

    result = -1;

    switch (state->subStep) {
    case 0: {
        index = 0;
        while (index < state->recordCount) {
            if (strcmp(state->records[index].stat.fileName, kRibbitKingSaveMagic) == 0) {
                break;
            }
            index += 1;
        }

        if (index >= state->recordCount) {
            return 1;
        }

        ShowSaveScreenMessage(state, 3);
        state->popup = OpenMemoryCardConfirmPopupAt(0x1B3, 0x154, 1);
        state->subStep = 1;
        break;
    }

    case 1:
        pollResult = ProbeCardStatus(state, 0);
        if (pollResult >= 2 || pollResult < 0) {
            result = 1;
        }

        if (result == -1 && GetPadTriggerPopupResult(state->popup, &pollResult2) != 0) {
            if (pollResult2 == 0) {
                state->subStep += 1;
            } else {
                result = 0;
                state->saveResult = 0;
            }
        }

        if (result != -1 || state->subStep != 1) {
            state->widget->flags |= 4;
            ReleasePadTriggerPopupRecord(state->popup);
            state->popup = NULL;
        }
        break;

    case 2: {
        index = 0;
        while (index < state->recordCount) {
            if (strcmp(state->records[index].stat.fileName, kRibbitKingSaveMagic) == 0) {
                break;
            }
            index += 1;
        }

        if (index >= state->recordCount) {
            result = 1;
        } else {
            SubmitCardDeleteJob(0, state->records[index].fileNo);
            state->subStep += 1;
        }
        break;
    }

    case 3:
        switch (GetCardWorkerResult()) {
        case -1:
            break;

        case 0:
            state->messageKind = 0;
            /* fallthrough */
        default:
            result = 1;
            break;

        case -5:
            result = 0xC;
            state->messageKind = 0xD;
            break;
        }
        break;

    default:
        break;
    }

    return result;
}
