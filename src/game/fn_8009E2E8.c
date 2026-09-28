#include <dolphin/types.h>
#include "game/ShowSaveScreenMessage.h"
#include "game/CardWorkerJobs.h"
#include "game/PadTriggerPopup.h"

#include "game/MemoryCardConfirmPopup.h"
#include "game/ProbeCardStatus.h"
#include "game/GetCardWorkerResult.h"

/**
 * @note Address: 0x8009E2E8
 * @note Size: 0x184
 * @note Match: 100% (fuzzy)
 *
 * A 4-state (`subStep`) start/poll/finish state machine, run once
 * per tick:
 *  - state 0: calls ShowSaveScreenMessage(arg0, 2), opens the confirmation
 *    popup via OpenMemoryCardConfirmPopupAt(0x1B3, 0x154, 1) into `popup`, advances to state 1.
 *  - state 1: polls ProbeCardStatus(arg0, 0) (same family as the already-
 *    landed game/fn_8009ED88.c/game/fn_8009E03C.c) - a result outside
 *    [0,2) requests an early return of 1. Also polls GetPadTriggerPopupResult(handle,
 *    &result): a 0 result advances the state byte, a nonzero result sets
 *    the return value to 0 and clears `saveResult`. Once either
 *    poll signals done (return value no longer -1) or the state byte has
 *    already advanced past 1, hides `widget` (flags bit 0x4), closes
 *    `popup` via ReleasePadTriggerPopupRecord, and clears it.
 *  - state 2: calls SubmitCardFormatJob(0), sets `messageKind` to
 *    8, advances the state byte.
 *  - state 3: reads GetCardWorkerResult() and returns 1 (clearing
 *    `messageKind`) for a result of 0 or -3, 0xC (setting it to 0xE) for any
 *    other result, or nothing (falls through, returns -1) for -1.
 * Returns -1 unless a terminal condition above set a different value.
 * Entry 10 of g_saveScreenStateHandlers; function name unconfirmed.
 */
s32 fn_8009E2E8(SaveSlotSelectState *arg0) {
    s32 result;
    s32 configResult;

    result = -1;
    switch (arg0->subStep) {
    case 0:
        ShowSaveScreenMessage(arg0, 2);
        arg0->popup = OpenMemoryCardConfirmPopupAt(0x1B3, 0x154, 1);
        arg0->subStep = 1;
        break;
    case 1: {
        s32 outResult;
        s32 state = ProbeCardStatus(arg0, 0);

        if (state >= 2 || state < 0) {
            result = 1;
        }
        if (result == -1 && GetPadTriggerPopupResult(arg0->popup, &outResult) != 0) {
            if (outResult == 0) {
                arg0->subStep += 1;
            } else {
                result = 0;
                arg0->saveResult = 0;
            }
        }
        if (result != -1 || arg0->subStep != 1) {
            arg0->widget->flags |= 4;
            ReleasePadTriggerPopupRecord(arg0->popup);
            arg0->popup = NULL;
        }
        break;
    }
    case 2:
        SubmitCardFormatJob(0);
        arg0->messageKind = 8;
        arg0->subStep += 1;
        break;
    case 3:
        configResult = GetCardWorkerResult();
        switch (configResult) {
        case -1:
            break;
        case 0:
        case -3:
            result = 1;
            arg0->messageKind = 0;
            break;
        default:
            result = 0xC;
            arg0->messageKind = 0xE;
            break;
        }
        break;
    }
    return result;
}
