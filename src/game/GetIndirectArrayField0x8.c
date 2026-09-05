#include <dolphin/types.h>

extern u8 *lbl_8029C17C;

/**
 * @note Address: 0x800B9A98
 * @note Size: 0x14
 *
 * TRUE 100% (raw_bytes_match-confirmed) - stale NonMatching claim; this
 * exact stride/offset shape was never actually part of the
 * [[kero_indexed_load_store_plateau]] lwzx-vs-immediate-offset residual,
 * retail itself uses lwzx here. Returns `index`'th element (stride 0xC)
 * of the array pointed to by lbl_8029C17C, own +8 s32 field. Real
 * struct/field names unconfirmed.
 */
s32 MaybeGetIndirectArrayField0x8(s32 index) {
    return *(s32 *) (lbl_8029C17C + index * 0xC + 8);
}
