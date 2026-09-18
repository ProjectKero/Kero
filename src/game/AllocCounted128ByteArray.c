#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"
#include "game/AllocCounted128ByteArray.h"

/**
 * @note Address: 0x8012CCFC
 * @note Size: 0x64
 * @note Match: 100% (fuzzy)
 *
 * Allocates a `count*0x80+0x10`-byte buffer via GameHeapAlloc, zeroes
 * it, and on success stores `count` at offset 4 (unlike its siblings,
 * which store it at offset 0).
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
