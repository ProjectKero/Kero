#include <dolphin/types.h>

/**
 * @note Address: 0x8006DC5C
 * @note Size: 0x10
 *
 * true 100% - re-derived as (index+9)'s own element (base+index*4+0x24
 * == base+(index+9)*4+0, remainder 0) so a plain s32 array subscript
 * can be used, avoiding the indexed_load_store_plateau codegen.
 * Returns `(base + index * 4)`'s own +0x24 s32 field - an accessor
 * into an array of 4-byte-stride elements (likely an array of
 * pointers, given the stride). Real struct/field names unconfirmed.
 */
s32 MaybeGetIndirectArrayField0x24(u8 *base, s32 index) {
    s32 *elems = (s32 *) base;
    return elems[index + 9];
}
