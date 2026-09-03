#include <dolphin/types.h>
#include <game/SlotRecord.h>

extern void MaybeUnlinkTaskFromChannelList(SlotRecord *record);

/**
 * @note Address: 0x8011DDF4
 * @note Size: 0x2C
 *
 * Converts a slot index into a `g_slotRecords[]` element and forwards it
 * to the already-confirmed MaybeUnlinkTaskFromChannelList
 * (game/UnlinkTaskFromChannelList.c). True 100%. Graduated out of the
 * sweep pile.
 */
void Thunk_8011DDF4(s32 slotIndex) {
    MaybeUnlinkTaskFromChannelList(&g_slotRecords[slotIndex]);
}
