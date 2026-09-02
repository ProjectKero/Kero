#include <dolphin/types.h>
#include <game/SlotRecord.h>

/**
 * @note Address: 0x8011D968
 * @note Size: 0x14
 *
 * true 100% - real struct-array subscript (see game/SlotRecord.h).
 * Same shape as MaybeGetSlotRecordField0x9C (game/GetSlotRecordField0x9C.c),
 * offset +0x90 instead. Sole bl caller at 0x80114140, not yet
 * identified.
 */
u8 MaybeGetSlotRecordField0x90(s32 index) {
    return lbl_8029C6B4[index].field0x90;
}
