#include <dolphin/types.h>

extern u8 *lbl_8029C6B4;

typedef struct {
    u8 pad[0x9C];
    u8 field0x9C;
    u8 pad2[0xF4 - 0x9C - 1];
} SlotRecord;

/**
 * @note Address: 0x8011D954
 * @note Size: 0x14
 *
 * true 100% - struct-array-subscript cast avoids the
 * indexed_load_store_plateau codegen. Getter for `index`'th element
 * (stride 0xF4) of the array pointed to by lbl_8029C6B4, own +0x9C
 * byte field. Sole bl caller at 0x801144AC, not yet identified.
 */
u8 MaybeGetSlotRecordField0x9C(s32 index) {
    SlotRecord *records = (SlotRecord *) lbl_8029C6B4;
    return records[index].field0x9C;
}
