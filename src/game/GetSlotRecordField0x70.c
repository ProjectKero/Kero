#include <dolphin/types.h>

extern u8 *lbl_8029C6B4;

/**
 * @note Address: 0x8011D97C
 * @note Size: 0x14
 *
 * NonMatching: same residual class as MaybeSetSlotRecordField0x1C
 * (see that file's own comment), not chased. Getter for `index`'th
 * element (stride 0xF4) of the array pointed to by lbl_8029C6B4, own
 * +0x70 u16 field. Sole bl caller at 0x801140B8, not yet identified.
 */
u16 MaybeGetSlotRecordField0x70(s32 index) {
    return *(u16 *) (lbl_8029C6B4 + index * 0xF4 + 0x70);
}
