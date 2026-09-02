#include <dolphin/types.h>

extern u8 *lbl_8029C6B4;

typedef struct {
    u8 pad[0x90];
    u8 field0x90;
    u8 pad2[0xF4 - 0x90 - 1];
} SlotRecord;

/**
 * @note Address: 0x8011D968
 * @note Size: 0x14
 *
 * true 100% - struct-array-subscript cast avoids the
 * indexed_load_store_plateau codegen. Same shape as
 * MaybeGetSlotRecordField0x9C (game/GetSlotRecordField0x9C.c), offset
 * +0x90 instead. Sole bl caller at 0x80114140, not yet identified.
 */
u8 MaybeGetSlotRecordField0x90(s32 index) {
    SlotRecord *records = (SlotRecord *) lbl_8029C6B4;
    return records[index].field0x90;
}
