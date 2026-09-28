#include <dolphin/types.h>
#include "game/SaveSlotSelectState.h"
#include "game/InitConfigDependentState.h"
#include "game/GetCardWorkerResult.h"
#include "game/CardWorkerJobs.h"

/**
 * @note Address: 0x8009EE6C
 * @note Size: 0xDC
 * @note Match: 100% (fuzzy)
 *
 * First-time init of a state block (`subStep` guard): resets
 * several flag/counter bytes and clears bits 16..19 of `flags`, then
 * (if `cardMounted` is set) calls SubmitCardUnmountJob(0). Afterward,
 * if `cardMounted` is still set, reads GetCardWorkerResult() and
 * either clears `cardMounted` (result in [-1,1)) or calls
 * SubmitCardUnmountJob(0) again (result outside that range, or
 * == -3) - result == -1 does neither. Returns -1 if `cardMounted` is set,
 * else 2.
 */
s32 InitConfigDependentState(SaveSlotSelectState *arg0) {
    s32 temp_r3;
    s32 var_r3;

    if (arg0->subStep == 0) {
        arg0->flags &= 0xFFF0FFFF;
        arg0->recordCount = 0;
        arg0->unk69 = 0;
        arg0->cardStatus = 0;
        arg0->cursor = 0;
        arg0->newSaveFile = 1;
        arg0->unk6E = 1;
        arg0->savedSlotCount = 0;
        arg0->messageKind = 0;
        if (arg0->cardMounted != 0) {
            SubmitCardUnmountJob(0);
        }
        arg0->subStep = 1;
    }
    if (arg0->cardMounted != 0) {
        temp_r3 = GetCardWorkerResult();
        if (temp_r3 != -1) {
            if (temp_r3 < -1) {
                if (temp_r3 == -3) {
                    goto block_10;
                }
                goto block_11;
            }
            if (temp_r3 < 1) {
block_10:
                arg0->cardMounted = 0;
            } else {
block_11:
                SubmitCardUnmountJob(0);
            }
        }
    }
    var_r3 = 2;
    if (arg0->cardMounted != 0) {
        var_r3 = -1;
    }
    return var_r3;
}
