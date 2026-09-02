#include <dolphin/types.h>

extern u8 *lbl_8029C6B4;

typedef struct {
    u8 pad[0xA0];
    s8 field0xA0;
    u8 pad2[0xF4 - 0xA0 - 1];
} SlotRecord;

/**
 * @note Address: 0x8011D990
 * @note Size: 0x14
 *
 * true 100% - struct-array-subscript cast avoids the
 * indexed_load_store_plateau codegen. Setter for `index`'th element
 * (stride 0xF4) of the array pointed to by lbl_8029C6B4, own +0xA0
 * byte field. 2 direct bl callers found, neither yet identified.
 */
void MaybeSetSlotRecordField0xA0(s32 index, s8 value) {
    SlotRecord *records = (SlotRecord *) lbl_8029C6B4;
    records[index].field0xA0 = value;
}
