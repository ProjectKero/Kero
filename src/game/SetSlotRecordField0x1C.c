#include <dolphin/types.h>

extern u8 *lbl_8029C6B4;

typedef struct {
    u8 pad[0x1C];
    s32 field0x1C;
    u8 pad2[0xF4 - 0x1C - 4];
} SlotRecord;

/**
 * @note Address: 0x8011D570
 * @note Size: 0x14
 *
 * true 100% - struct-array-subscript cast avoids the
 * indexed_load_store_plateau codegen (see that memory entry). Setter
 * for `index`'th element (stride 0xF4) of the array pointed to by
 * lbl_8029C6B4, own +0x1C s32 field. Part of a small cluster of
 * accessors into the same 0xF4-byte record (see siblings
 * GetSlotRecordField0x9C.c/0x90.c/0x70.c/SetSlotRecordField0xA0.c). 5
 * direct bl callers found, none yet identified. Real struct/field
 * names unconfirmed.
 */
void MaybeSetSlotRecordField0x1C(s32 index, s32 value) {
    SlotRecord *records = (SlotRecord *) lbl_8029C6B4;
    records[index].field0x1C = value;
}
