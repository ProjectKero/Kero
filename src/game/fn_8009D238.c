#include <dolphin/types.h>
#include "game/SaveSlotSelectState.h"
#include "game/GetCardWorkerResult.h"
#include "game/CardWorkerJobs.h"

extern u8 g_saveDataBuffer[0x418];

/**
 * @note Address: 0x8009D238
 * @note Size: 0xFC
 * @note Match: 100% (fuzzy)
 *
 * First-time init (`subStep` guard byte): masks `flags` with 0xFFF0FFC0,
 * resets the card/slot bookkeeping bytes and `foundFileLength`, zeros a s16
 * +0x18 field inside each of g_saveDataBuffer's 4
 * save-slot records (+0x18/+0x118/+0x218/+0x318), and calls
 * SubmitCardUnmountJob(0) if `cardMounted` is set. Afterward, if it is still set,
 * reads GetCardWorkerResult and either clears `cardMounted` (result in [-1,1)) or
 * calls SubmitCardUnmountJob(0) again (result outside that range, or == -3) -
 * result == -1 does neither. Returns -1 if `cardMounted` is set, else 1.
 * Function name unconfirmed.
 */
s32 fn_8009D238(SaveSlotSelectState *arg0) {
    s32 temp_r3;
    s32 var_r3;

    if (arg0->subStep == 0) {
        arg0->flags &= 0xFFF0FFC0;
        arg0->recordCount = 0;
        arg0->unk69 = 0;
        arg0->cardStatus = 0;
        *(s16 *) (g_saveDataBuffer + 0x318) = 0;
        *(s16 *) (g_saveDataBuffer + 0x218) = 0;
        *(s16 *) (g_saveDataBuffer + 0x118) = 0;
        *(s16 *) (g_saveDataBuffer + 0x18) = 0;
        arg0->cursor = 0;
        arg0->newSaveFile = 1;
        arg0->unk6E = 1;
        arg0->savedSlotCount = 0;
        arg0->foundFileLength = 0;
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
    var_r3 = 1;
    if (arg0->cardMounted != 0) {
        var_r3 = -1;
    }
    return var_r3;
}
