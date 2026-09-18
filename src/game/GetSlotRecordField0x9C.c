#include <dolphin/types.h>
#include <game/SlotRecord.h>

/**
 * @note Address: 0x8011D954
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Real struct-array subscript (see game/SlotRecord.h): getter for
 * `index`'th element's own +0x9C byte field.
 */
u8 GetSlotRecordField0x9C(s32 index) {
    return g_slotRecords[index].field0x9C;
}

/**
 * @note Address: 0x8011D968
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Real struct-array subscript (see game/SlotRecord.h). Same shape as
 * GetSlotRecordField0x9C (game/GetSlotRecordField0x9C.c), offset
 * +0x90 instead.
 */
u8 MaybeGetSlotRecordField0x90(s32 index) {
    return g_slotRecords[index].field0x90;
}

/**
 * @note Address: 0x8011D97C
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Real struct-array subscript (see game/SlotRecord.h): getter for
 * `index`'th element's own +0x70 u16 field.
 */
u16 GetSlotRecordField0x70(s32 index) {
    return g_slotRecords[index].field0x70;
}

/**
 * @note Address: 0x8011D990
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Real struct-array subscript (see game/SlotRecord.h): setter for
 * `index`'th element's own +0xA0 byte field.
 */
void SetSlotRecordField0xA0(s32 index, s8 value) {
    g_slotRecords[index].field0xA0 = value;
}
