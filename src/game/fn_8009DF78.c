#include <dolphin/types.h>
#include "game/ProbeCardStatus.h"
#include "game/CardWorkerJobs.h"
#include "game/GetCardWorkerResult.h"


/**
 * @note Address: 0x8009DF78
 * @note Size: 0xC4
 * @note Match: 100% (fuzzy)
 *
 * First-time-init of arg0's own `subStep` guard byte (calls
 * SubmitCardUnmountJob(0) if `cardMounted` is set), then a `cardMounted` flag
 * clear/re-arm gated by GetCardWorkerResult, then polls ProbeCardStatus(arg0,
 * 0) and updates the cached `cardStatus` byte, returning 1 only when the new
 * status is 1 or 2. Function name unconfirmed. The
 * 1/2 range check needs the explicit `case 3: default: goto fail;` switch arm
 * (not just `case 1: case 2: return 1;` alone) to reproduce retail's real
 * 2-instruction upper-bound check.
 */
s32 fn_8009DF78(SaveSlotSelectState *arg0) {
    s32 newState;

    if (arg0->subStep == 0) {
        if (arg0->cardMounted != 0) {
            SubmitCardUnmountJob(0);
        }
        arg0->subStep = 1;
    }
    if (arg0->cardMounted != 0) {
        if (GetCardWorkerResult() == 0) {
            arg0->cardMounted = 0;
            goto poll;
        }
        return -1;
    }
poll:
    newState = ProbeCardStatus(arg0, 0);
    if (newState == 0) {
        goto fail;
    }
    if (arg0->cardStatus == newState) {
        goto fail;
    }
    arg0->cardStatus = (u8) newState;
    switch (newState) {
    case 3:
    default:
        goto fail;
    case 1:
    case 2:
        return 1;
    }
fail:
    return -1;
}
