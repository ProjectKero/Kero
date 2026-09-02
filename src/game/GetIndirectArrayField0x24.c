#include <dolphin/types.h>

/**
 * @note Address: 0x8006DC5C
 * @note Size: 0x10
 *
 * NonMatching: real logic 100% correct - same lwzx-vs-immediate-offset
 * optimizer-choice residual as MaybeGetArrayElementField0xC (see
 * [[kero_indexed_load_store_plateau]] memory), not chased (recurs even
 * with a power-of-2 stride and a separately-computed element address).
 * Returns `(base + index * 4)`'s own +0x24 s32 field - an accessor
 * into an array of 4-byte-stride elements (likely an array of
 * pointers, given the stride). Real struct/field names unconfirmed.
 */
s32 MaybeGetIndirectArrayField0x24(u8 *base, s32 index) {
    u8 *elem = base + index * 4;
    return *(s32 *) (elem + 0x24);
}
