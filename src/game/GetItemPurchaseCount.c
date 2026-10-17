#include <dolphin/types.h>
#include "game/GetItemPurchaseCount.h"
#include "game/SaveSlotState.h"

/**
 * @note Address: 0x8006E3DC
 * @note Size: 0x64
 * @note Match: 100%
 */
s32 GetItemPurchaseCount(SaveSlotData *save, s32 item) {
    s32 count = save->itemCounts[item];
    s32 i;

    for (i = 0; i < 5; i++) {
        if (save->stockedItems[i] == item + 1) {
            count++;
        }
    }
    return count;
}
