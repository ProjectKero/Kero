#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"
#include "game/AllocCounted48ByteArray.h"

/**
 * @note Address: 0x8013BB58
 * @note Size: 0x64
 * @note Match: 100% (fuzzy)
 *
 * Allocates a `count*0x30+0x88`-byte buffer via GameHeapAlloc, zeroes
 * it, and on success stores `count` at offset 0.
 */
static inline s32 *AllocFromGameHeap(s32 size) {
    return GameHeapAlloc(size);
}

s32 *MaybeAllocCounted48ByteArray(s32 count) {
    s32 size = count * 0x30 + 0x88;
    s32 *buf = AllocFromGameHeap(size);

    if (buf != NULL) {
        memset(buf, 0, size);
        *buf = count;
    }
    return buf;
}
