#include <dolphin/types.h>

extern u8 *lbl_8029C6B4;

/**
 * @note Address: 0x8011D968
 * @note Size: 0x14
 *
 * NonMatching: same shape and same residual as
 * MaybeGetSlotRecordField0x9C (game/GetSlotRecordField0x9C.c), offset
 * +0x90 instead. Sole bl caller at 0x80114140, not yet identified.
 */
u8 MaybeGetSlotRecordField0x90(s32 index) {
    return *(u8 *) (lbl_8029C6B4 + index * 0xF4 + 0x90);
}
