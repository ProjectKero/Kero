#include <dolphin/types.h>

extern u8 *lbl_8029C6B4;

/**
 * @note Address: 0x8011D990
 * @note Size: 0x14
 *
 * NonMatching: same residual class as MaybeSetSlotRecordField0x1C
 * (see that file's own comment), not chased. Setter for `index`'th
 * element (stride 0xF4) of the array pointed to by lbl_8029C6B4, own
 * +0xA0 byte field. 2 direct bl callers found, neither yet identified.
 */
void MaybeSetSlotRecordField0xA0(s32 index, s8 value) {
    *(s8 *) (lbl_8029C6B4 + index * 0xF4 + 0xA0) = value;
}
