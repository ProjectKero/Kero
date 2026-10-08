#include <dolphin/types.h>
#include <game/KeroVM.h>
#include <game/GameState.h>
#include "game/GetItemPurchaseCount.h"
#include "game/OpGetLastThrownItem.h"
#include "game/SaveSlotState.h"
#include "game/OpAddItemToInventory.h"
#include "game/OpGivePlayerItem.h"


/**
 * @note Address: 0x8002A9B4
 * @note Size: 0x140
 * @note Match: 99.31% (fuzzy)
 *
 * Gives player stack[-2] item stack[-1] (item + 1; 0 does nothing): puts
 * it in the player's first empty stockedItems slot, first capping the save
 * slot's count of it at 99 minus the matches among itemCounts[0..4]. With
 * no level loaded, or with all five slots full and the player's character
 * 0, adds one to the save slot's count instead (up to 99).
 *
 * The add-one block is OpAddItemToInventory's body duplicated inline at
 * both spots, as in retail; calling it would emit a bl.
 *
 * NonMatching: retail keeps the item-count loop as a ctr loop and reads
 * the slots with register-indexed loads.
 */
void OpGivePlayerItem(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 itemId = argStack[-1];

    if (itemId == 0) {
        return;
    }

    if (g_levelData == NULL) {
        /* OpAddItemToInventory's body, inlined by hand (retail re-tests itemId). */
        SaveSlotData *state = g_currentSaveSlot;
        if (itemId == 0) {
            return;
        }
        if (GetItemPurchaseCount(state, itemId - 1) < 0x63) {
            state->itemCounts[itemId - 1]++;
        }
    } else {
        SaveSlotData *state = g_currentSaveSlot;
        s32 i;
        s32 count;
        PlayerState *player = &g_levelData->playerStates[argStack[-2]];

        /* Retail counts matches in itemCounts[0..4], not in stockedItems. */
        for (i = count = 0; i < 5; i++) {
            if (state->itemCounts[i] == itemId) {
                count++;
            }
        }

        for (i = 0; i < 5; i++) {
            if (player->stockedItems[i] == 0) {
                if (GetItemPurchaseCount(state, itemId - 1) > 0x63 - count) {
                    state->itemCounts[itemId - 1] = 0x63 - count;
                }
                player->stockedItems[i] = (u8) itemId;
                return;
            }
        }

        if (player->character == 0) {
            if (itemId == 0) {
                return;
            }
            if (GetItemPurchaseCount(state, itemId - 1) < 0x63) {
                state->itemCounts[itemId - 1]++;
            }
        }
    }
}

/**
 * @note Address: 0x8002AAF4
 * @note Size: 0x60
 * @note Match: 100% (fuzzy)
 *
 * Adds one of item stack[-1] (item + 1; 0 does nothing) to the save slot's
 * itemCounts, unless GetItemPurchaseCount already gives 99.
 */
void OpAddItemToInventory(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    SaveSlotData *state = g_currentSaveSlot;
    s32 index = argStack[-1];

    if (index != 0) {
        if (GetItemPurchaseCount(state, index - 1) < 0x63) {
            state->itemCounts[index - 1]++;
        }
    }
}

/**
 * @note Address: 0x8002AB54
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Returns the stocked item player stack[-1] threw last
 * (stockedItems[thrownCount - 1]), or 0 before any throw.
 */
void OpGetLastThrownItem(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    LevelData *level = g_levelData;
    u8 thrownCount = level->playerStates[stack[-1]].thrownCount;

    if ((s32) thrownCount == 0) {
        dest->result = 0;
    } else {
        dest->result = level->playerStates[stack[-1]].stockedItems[thrownCount - 1];
    }
}
