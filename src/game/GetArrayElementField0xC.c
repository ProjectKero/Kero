#include <dolphin/types.h>

/**
 * @note Address: 0x8012A4F8
 * @note Size: 0x10
 *
 * NonMatching: real logic 100% correct - retail computes the element
 * address (base + index*8) into its own register before a plain
 * lwz #0xC, this compile instead folds the +0xC into the index
 * computation and uses an indexed lwzx load - tried restructuring the
 * C to force separate computation, MWCC still folds it, not chased
 * further. Returns the s32 at `(base + index * 8)`'s own +0xC field -
 * an accessor into an array of 8-byte-stride elements. 7 direct bl
 * callers found, widely scattered, none yet identified. Real
 * struct/field names unconfirmed.
 */
s32 MaybeGetArrayElementField0xC(u8 *base, s32 index) {
    return *(s32 *) (base + index * 8 + 0xC);
}
