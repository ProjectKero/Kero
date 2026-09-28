#include <dolphin/types.h>
#include "game/SaveSlotSelectState.h"
#include "game/ProbeCardStatus.h"


/**
 * @note Address: 0x8009E03C
 * @note Size: 0x88
 * @note Match: 100% (fuzzy)
 *
 * If `arg1`'s own +0x8 flags word has either of bits 0x200/0x100 set,
 * clears `messageKind`, sets `saveResult` to 2, and
 * returns 0 early. Otherwise calls ProbeCardStatus(arg0, 0); if the result
 * differs from the cached `cardStatus` and is one of 1/2/3, sets
 * `messageKind` to 1 and returns 1 (does NOT update `cardStatus`). Returns
 * -1 otherwise. The 1/2/3 range check needs to be written as a `switch`
 * (matching retail's real 3-compare-then-explicit-branch shape) rather
 * than a logically equivalent if-chain, which MWCC instead collapses
 * into a shorter 2-compare form.
 */
s32 fn_8009E03C(SaveSlotSelectState *arg0, void *arg1) {
    u8 *b = (u8 *) arg1;
    s32 newState;

    if (*(s32 *) (b + 8) & 0x300) {
        arg0->messageKind = 0;
        arg0->saveResult = 2;
        return 0;
    }
    newState = ProbeCardStatus(arg0, 0);
    if (arg0->cardStatus != newState) {
        switch (newState) {
        case 1:
        case 2:
        case 3:
            arg0->messageKind = 1;
            return 1;
        }
    }
    return -1;
}
