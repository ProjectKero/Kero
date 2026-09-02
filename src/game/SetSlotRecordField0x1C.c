#include <dolphin/types.h>

extern u8 *lbl_8029C6B4;

/**
 * @note Address: 0x8011D570
 * @note Size: 0x14
 *
 * NonMatching: real logic 100% correct (confirmed via ground-truth
 * disasm). Retail computes the element address (base+index*0xF4+0x1C)
 * into one register then uses a plain immediate-offset `stw`; this
 * compile instead folds the constant field offset into an indexed
 * `stwx` - the same optimizer-choice class as
 * MaybeGetArrayElementField0xC (game/GetArrayElementField0xC.c), not
 * chased (tried both combined and separately-computed element-address
 * forms, and both a u8*-typed and s32-typed base, none changed the
 * chosen instruction). Setter for `index`'th element (stride 0xF4) of
 * the array pointed to by lbl_8029C6B4, own +0x1C s32 field. Part of a
 * small cluster of accessors into the same 0xF4-byte record (see
 * siblings GetSlotRecordField0x9C.c/0x90.c/0x70.c/
 * SetSlotRecordField0xA0.c, all landed with the same residual). 5
 * direct bl callers found, none yet identified. Real struct/field
 * names unconfirmed.
 */
void MaybeSetSlotRecordField0x1C(s32 index, s32 value) {
    *(s32 *) (lbl_8029C6B4 + index * 0xF4 + 0x1C) = value;
}
