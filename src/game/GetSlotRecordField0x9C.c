#include <dolphin/types.h>
#include <game/SlotRecord.h>

/**
 * @note Address: 0x8011D954
 * @note Size: 0x14
 *
 * true 100% - real struct-array subscript (see game/SlotRecord.h).
 * Getter for `index`'th element's own +0x9C byte field. Sole bl caller
 * at 0x801144AC, not yet identified.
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
 *
 * true 100% - real struct-array subscript (see game/SlotRecord.h).
 * Getter for `index`'th element's own +0x70 u16 field. Sole bl caller
 * at 0x801140B8, not yet identified.
 */
u16 MaybeGetSlotRecordField0x70(s32 index) {
    return g_slotRecords[index].field0x70;
}

/**
 * @note Address: 0x8011D990
 * @note Size: 0x14
 *
 * true 100% - real struct-array subscript (see game/SlotRecord.h).
 * Setter for `index`'th element's own +0xA0 byte field. 2 direct bl
 * callers found, neither yet identified.
 */
void MaybeSetSlotRecordField0xA0(s32 index, s8 value) {
    g_slotRecords[index].field0xA0 = value;
}
