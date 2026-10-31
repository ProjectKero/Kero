#include <dolphin/types.h>
#include "game/SaveSlotState.h"
#include "game/SetUnlockFlag.h"
#include "game/BitArray.h"

/**
 * @note Address: 0x800CECD4
 * @note Size: 0x120
 * @note Match: 100%
 *
 * Sets bit `flag` of the active save slot's clipUnlocks bits. If the bit is
 * already set this is a no-op; otherwise it sets the bit and raises
 * clipNotice (the world hub's "Got a new clip!" popup). Clip 7 is
 * only unlocked once clips 0-6 all are.
 */
void SetUnlockFlag(s32 flag) {
    SaveSlotData *slot = g_currentSaveSlot;
    s32 byteIndex = flag >> 3;
    s32 mask = BIT_ARRAY_MASK(flag);

    if (flag == CLIP_UNLOCK_MASK_20) {
        s32 i;
        for (i = 0; i < 7; i++) {
            if (!BIT_ARRAY_TEST(slot->clipUnlocks, i)) {
                return;
            }
        }
    }

    if (!(slot->clipUnlocks[byteIndex] & mask)) {
        slot->clipUnlocks[byteIndex] |= mask;
        slot->clipNotice = 1;
    }
}
