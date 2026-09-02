#include <dolphin/types.h>

extern u8 *lbl_8029C6B4;

/**
 * @note Address: 0x8011D954
 * @note Size: 0x14
 *
 * NonMatching: real logic 100% correct - same lwzx-vs-immediate-offset
 * optimizer-choice residual as MaybeSetSlotRecordField0x1C (see that
 * file's own comment), not chased. Getter for `index`'th element
 * (stride 0xF4) of the array pointed to by lbl_8029C6B4, own +0x9C
 * byte field. Sole bl caller at 0x801144AC, not yet identified.
 */
u8 MaybeGetSlotRecordField0x9C(s32 index) {
    return *(u8 *) (lbl_8029C6B4 + index * 0xF4 + 0x9C);
}
