#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"
#include "game/AllocCounted1068ByteArray.h"

/**
 * @note Address: 0x80135184
 * @note Size: 0x64
 * @note Match: 100% (fuzzy)
 *
 * Allocates a `count*0x42C+0x530`-byte buffer via GameHeapAlloc,
 * zeroes it, and on success stores `count` at offset 0x52E.
 */
static inline void *AllocFromGameHeap(s32 size) {
    return GameHeapAlloc(size);
}

void *MaybeAllocCounted1068ByteArray(s32 count) {
    s32 size = count * 0x42C + 0x530;
    void *buf = AllocFromGameHeap(size);

    if (buf != NULL) {
        memset(buf, 0, size);
        *(s16 *) ((u8 *) buf + 0x52E) = count;
    }
    return buf;
}
