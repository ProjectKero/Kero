#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"

/**
 * @note Address: 0x8012CCFC
 * @note Size: 0x64
 *
 * TRUE 100% via ground-truth disasm. Allocates a `count*0x80+0x10`-
 * byte buffer via GameHeapAlloc, zeroes it, and on success stores
 * `count` at offset 4 (not 0, unlike its siblings) - same family as
 * game/AllocCountedArray.c at a 0x80-byte stride, and the same r30/r31
 * register tie-break fixed by routing the GameHeapAlloc call through
 * a local static-inline wrapper (found via decomp-permuter). Only one
 * direct `bl` caller found (0x800AD92C), not yet identified.
 */
static inline void *AllocFromGameHeap(s32 size) {
    return GameHeapAlloc(size);
}

void *MaybeAllocCounted128ByteArray(s32 count) {
    s32 size = (count << 7) + 0x10;
    void *buf = AllocFromGameHeap(size);

    if (buf != NULL) {
        memset(buf, 0, size);
        *(s32 *) ((u8 *) buf + 4) = count;
    }
    return buf;
}
