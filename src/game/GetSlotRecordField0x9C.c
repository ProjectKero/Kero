#include <dolphin/types.h>
#include <game/SlotRecord.h>

/**
 * @note Address: 0x8011D954
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Real struct-array subscript (see game/SlotRecord.h): getter for
 * `index`'th element's own +0x9C byte field.
 */
u8 MaybeGetSlotRecordField0x9C(s32 index) {
    return g_slotRecords[index].field0x9C;
}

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
    return g_slotRecords[index].field0x90;
}

/**
 * @note Address: 0x8011D97C
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Real struct-array subscript (see game/SlotRecord.h): getter for
 * `index`'th element's own +0x70 u16 field.
 */
u16 MaybeGetSlotRecordField0x70(s32 index) {
    return g_slotRecords[index].field0x70;
}

/**
 * @note Address: 0x8011D990
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Real struct-array subscript (see game/SlotRecord.h): setter for
 * `index`'th element's own +0xA0 byte field.
 */
void MaybeSetSlotRecordField0xA0(s32 index, s8 value) {
    g_slotRecords[index].field0xA0 = value;
}
