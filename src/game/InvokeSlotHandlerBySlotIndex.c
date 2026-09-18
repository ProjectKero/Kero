#include <dolphin/types.h>
#include <game/SlotRecord.h>
#include "game/fn_801181BC.h"


/**
 * @note Address: 0x8011DEF0
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Converts a slot index into a `g_slotRecords[]` element and forwards
 * it to fn_801181BC (address-contiguous with, and immediately
 * following, the confirmed MaybeUnlinkTaskFromChannelList at
 * 0x8011815C - not yet independently decompiled/named). Same shape
 * as the sibling UnlinkTaskFromChannelListBySlotIndex
 * (game/UnlinkTaskFromChannelListBySlotIndex.c) immediately preceding
 * it in retail.
 */
void InvokeSlotHandlerBySlotIndex(s32 slotIndex) {
    fn_801181BC(&g_slotRecords[slotIndex]);
}
