#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"
#include "game/AllocCountedArray.h"

/**
 * @note Address: 0x800A6378
 * @note Size: 0x64
 * @note Match: 100% (fuzzy)
 *
 * Allocates a `count*0x60+0xC`-byte buffer via GameHeapAlloc, zeroes
 * the whole thing, and on success stores `count` at offset 0.
 */
static inline void *AllocFromGameHeap(s32 size) {
    return GameHeapAlloc(size);
}

void *MaybeAllocCountedArray(s32 count) {
    s32 size = count * 0x60 + 0xC;
    void *buf = AllocFromGameHeap(size);

    if (buf != NULL) {
        memset(buf, 0, size);
        *(s32 *) buf = count;
    }

    return buf;
}
