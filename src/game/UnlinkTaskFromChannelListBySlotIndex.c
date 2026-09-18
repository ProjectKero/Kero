#include <dolphin/types.h>
#include <game/SlotRecord.h>
#include "game/UnlinkTaskFromChannelList.h"


/**
 * @note Address: 0x8011DDF4
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Converts a slot index into a `g_slotRecords[]` element and forwards
 * it to MaybeUnlinkTaskFromChannelList
 * (game/UnlinkTaskFromChannelList.c).
 */
void UnlinkTaskFromChannelListBySlotIndex(s32 slotIndex) {
    MaybeUnlinkTaskFromChannelList(&g_slotRecords[slotIndex]);
}
