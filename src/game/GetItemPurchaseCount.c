#include <dolphin/types.h>
#include "game/GetItemPurchaseCount.h"
#include "game/SaveSlotState.h"

/**
 * @note Address: 0x8006E3DC
 * @note Size: 0x64
 * @note Match: 76% (6 of 25 instructions differ)
 *
 * Previously fully-unclaimed. Several real call sites project-wide,
 * always as `GetItemPurchaseCount(g_currentSaveSlot, itemId - 1)` (or an
 * equivalent 0-based `index`), checking the result against the
 * purchase cap `0x63` (99) - see game/ShopMenuGrid.c and
 * game/ActorEventHandlerCluster_8002A9B4.c's own OpIncrementSoundCategoryCounter
 * (whose own doc comment already independently confirms
 * `state[index+0x1D]++` is the SAME physical byte this function reads
 * as its own base counter at `state[index+0x1E]` - the off-by-one
 * between the two matches the `index`-vs-`itemId` (`index+1`)
 * relationship at each caller).
 *
 * Returns `state[index+0x1E]` (the item's own per-item counter/quantity
 * byte - a variable-length array indexed by 0-based item index,
 * starting right after the 5 fixed slot-type bytes below) PLUS the
 * number of the 5 FIXED bytes at `state+0x19..0x1D` that equal
 * `index+1` (a small, separate 5-slot "reservation" array - project
 * likely a shop cart holding up to 5 concurrently-selected item types,
 * each stored as a 1-based item ID) - i.e. total apparent quantity
 * including any of this item's own type currently held in the 5
 * reservation slots but not yet confirmed into the main per-item
 * counter.
 *
 * Remaining 6-instruction residual is a register-role swap on the first
 * comparison of each unrolled iteration (retail keeps the loaded slot
 * byte in r5 and the computed `target` in r0; this compiles with the
 * two swapped) - a pure register-allocation tiebreak, not chased
 * further given the size.
 */
s32 GetItemPurchaseCount(SaveSlotData *save, s32 item) {
    s32 target = item + 1;
    s32 count = save->itemCounts[item];

    if (target == save->stockedItems[0]) {
        count++;
    }
    if (target == save->stockedItems[1]) {
        count++;
    }
    if (target == save->stockedItems[2]) {
        count++;
    }
    if (target == save->stockedItems[3]) {
        count++;
    }
    if (target == save->stockedItems[4]) {
        count++;
    }

    return count;
}
