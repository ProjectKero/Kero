#include <dolphin/types.h>
#include "game/SaveSlotSelectState.h"
#include "game/PlayUISound.h"
#include "game/ProbeCardStatus.h"


/**
 * @note Address: 0x8009ED88
 * @note Size: 0xE4
 * @note Match: 100% (fuzzy)
 *
 * One-time-init clears `recordCount`, `unk69` and `cardStatus` (guarded
 * by `subStep`). If `arg1`'s own +0x8 flags word has
 * bit 0x200 set, plays UI sound 0x17B, clears `saveResult`, and
 * returns 0 early. Otherwise calls ProbeCardStatus(arg0, 0); if the result
 * differs from the cached `cardStatus`, updates it and (for result
 * 1/2/3 only) sets `messageKind` to 0/5/1 respectively, returning
 * 5 only for the result==1 case (else -1). `result` must stay
 * declared/initialized before `b` to match retail's register assignment.
 */
s32 fn_8009ED88(SaveSlotSelectState *arg0, void *arg1) {
    s32 result = -1;
    u8 *b = (u8 *) arg1;
    s32 newState;

    if (arg0->subStep == 0) {
        arg0->recordCount = 0;
        arg0->unk69 = 0;
        arg0->cardStatus = 0;
        arg0->subStep = 1;
    }
    if (*(s32 *) (b + 8) & 0x200) {
        PlayUISound(0x17b);
        arg0->saveResult = 0;
        return 0;
    }
    newState = ProbeCardStatus(arg0, 0);
    if (arg0->cardStatus != newState) {
        arg0->cardStatus = (u8) newState;
        switch (newState) {
        case 1:
            result = 5;
            arg0->messageKind = 0;
            break;
        case 3:
            arg0->messageKind = 1;
            break;
        case 2:
            arg0->messageKind = 5;
            break;
        }
    }
    return result;
}
