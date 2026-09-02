#include <dolphin/types.h>

extern u8 *lbl_8029C6B4;

typedef struct {
    u8 pad[0x70];
    u16 field0x70;
    u8 pad2[0xF4 - 0x70 - 2];
} SlotRecord;

/**
 * @note Address: 0x8011D97C
 * @note Size: 0x14
 *
 * true 100% - struct-array-subscript cast avoids the
 * indexed_load_store_plateau codegen. Getter for `index`'th element
 * (stride 0xF4) of the array pointed to by lbl_8029C6B4, own +0x70
 * u16 field. Sole bl caller at 0x801140B8, not yet identified.
 */
u16 MaybeGetSlotRecordField0x70(s32 index) {
    SlotRecord *records = (SlotRecord *) lbl_8029C6B4;
    return records[index].field0x70;
}
