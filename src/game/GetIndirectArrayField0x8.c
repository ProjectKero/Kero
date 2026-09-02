#include <dolphin/types.h>

extern u8 *lbl_8029C17C;

/**
 * @note Address: 0x800B9A98
 * @note Size: 0x14
 *
 * NonMatching: real logic 100% correct (confirmed via ground-truth
 * disasm) - same lwzx-vs-immediate-offset optimizer-choice residual
 * as MaybeGetArrayElementField0xC (see
 * [[kero_indexed_load_store_plateau]] memory), not chased. Returns
 * `index`'th element (stride 0xC) of the array pointed to by
 * lbl_8029C17C, own +8 s32 field. Real struct/field names
 * unconfirmed.
 */
s32 MaybeGetIndirectArrayField0x8(s32 index) {
    return *(s32 *) (lbl_8029C17C + index * 0xC + 8);
}
