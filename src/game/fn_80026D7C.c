#include <dolphin/types.h>
#include "game/fn_80026D7C.h"
#include "game/SaveSlotState.h"
#include "game/MaybeSetUnlockFlag.h"

/**
 * @note Address: 0x80026D7C
 * @note Size: 0xB0
 * @note Match: 100% (fuzzy)
 *
 * Sets bit `a & 7` of byte `g_currentSaveSlot[(a>>3)+0x32]` (a Bottle
 * Cap unlock bitmask), no-op if already set. On a newly-unlocked cap,
 * also marks the save dirty (+0x6E), increments the +0xF8 milestone
 * counter (capped at 30), and fires MaybeSetUnlockFlag(1)/(4)/(6) on
 * crossing 10/20/30 caps unlocked.
 */
void fn_80026D7C(s32 a) {
    s32 mask;
    u8 *snd = (u8 *) g_currentSaveSlot;

    {
        u8 byteVal = snd[(a >> 3) + 0x32];
        mask = 1 << (a & 7);

        if (byteVal & mask) {
            return;
        }
        snd[(a >> 3) + 0x32] |= mask;
    }

    *((u8 *) g_currentSaveSlot + 0x6E) = 1;

    if (((SaveSlotData *) g_currentSaveSlot)->bottleCapMilestoneCount >= 0x1E) {
        return;
    }
    (((SaveSlotData *) g_currentSaveSlot)->bottleCapMilestoneCount)++;

    if (((SaveSlotData *) g_currentSaveSlot)->bottleCapMilestoneCount >= 0xA) {
        MaybeSetUnlockFlag(1);
    }
    if (((SaveSlotData *) g_currentSaveSlot)->bottleCapMilestoneCount >= 0x14) {
        MaybeSetUnlockFlag(4);
    }
    if (((SaveSlotData *) g_currentSaveSlot)->bottleCapMilestoneCount >= 0x1E) {
        MaybeSetUnlockFlag(6);
    }
}
