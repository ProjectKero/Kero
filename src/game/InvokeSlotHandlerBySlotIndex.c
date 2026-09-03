#include <dolphin/types.h>
#include <game/SlotRecord.h>

extern void fn_801181BC(SlotRecord *record);

/**
 * @note Address: 0x8011DEF0
 * @note Size: 0x2C
 *
 * Converts a slot index into a `g_slotRecords[]` element and forwards it
 * to fn_801181BC (address-contiguous with, and immediately following,
 * the confirmed MaybeUnlinkTaskFromChannelList at 0x8011815C - not yet
 * independently decompiled/named). Same shape as the sibling
 * Thunk_8011DDF4 (game/UnlinkTaskFromChannelListBySlotIndex.c)
 * immediately preceding it in retail. True 100%. Graduated out of the
 * sweep pile.
 */
void Thunk_8011DEF0(s32 slotIndex) {
    fn_801181BC(&g_slotRecords[slotIndex]);
}
