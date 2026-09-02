#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"

/**
 * @note Address: 0x8012A5C4
 * @note Size: 0x64
 *
 * TRUE 100% via ground-truth disasm. Allocates a `count*8+8`-byte
 * buffer via GameHeapAlloc, zeroes it, and on success stores `count`
 * at offset 0 - an 8-byte-stride counted-array allocator, same shape
 * as game/AllocCountedArray.c (0x60-byte stride) at a different
 * stride. The r30/r31 register tie-break is fixed by routing the
 * GameHeapAlloc call through a local static-inline wrapper (found via
 * decomp-permuter); the wrapper must return `s32 *` (matching `buf`'s
 * own type) rather than `void *`, otherwise MWCC inserts an extra
 * `mr` through r0 to perform the pointer-type conversion at the call
 * site instead of inside the wrapper. Only one direct `bl` caller
 * found (0x800AD938), not yet identified.
 */
static inline s32 *AllocFromGameHeap(s32 size) {
    return GameHeapAlloc(size);
}

s32 *MaybeAllocCountedWordArray(s32 count) {
    s32 size = count * 8 + 8;
    s32 *buf = AllocFromGameHeap(size);

    if (buf != NULL) {
        memset(buf, 0, size);
        *buf = count;
    }
    return buf;
}
