#include <dolphin/types.h>
#include "game/LookupSlotRecordFreelistNode.h"

/**
 * @note Address: 0x8010A1D8
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Returns -1 if `voiceIdx` isn't found as a key in LookupSlotRecordFreelistNode's own
 * `lbl_8029C664` sorted list (see game/LookupSlotRecordFreelistNode.c, landed and
 * confirmed real 1-arg), else returns `voiceIdx` unchanged. `voiceIdx`
 * is forwarded to LookupSlotRecordFreelistNode explicitly - previously called as
 * `LookupSlotRecordFreelistNode()` against a stale 0-arg guess, which happened to compile
 * to identical bytes only because `voiceIdx` already sat untouched in
 * r3 (a genuine dead pass-through, not a real 0-arg call).
 */
s32 GetValidVoiceIndex(s32 voiceIdx) {
    if ((u32) (LookupSlotRecordFreelistNode(voiceIdx) + 0x10000) == 0xFFFF) {
        return -1;
    }
    return voiceIdx;
}
