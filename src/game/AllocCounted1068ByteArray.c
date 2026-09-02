#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"

/**
 * @note Address: 0x80135184
 * @note Size: 0x64
 *
 * TRUE 100% via ground-truth disasm. The final store is a real `sth`
 * (16-bit), but `count` itself must stay s32 - declaring it s16 makes
 * MWCC insert an `extsh` before the `mulli` that retail doesn't have,
 * since retail's own multiply operates on the raw incoming register
 * with no sign-extension. Allocates a `count*0x42C+0x530`-byte buffer
 * via GameHeapAlloc, zeroes it, and on success stores `count` at
 * offset 0x52E - same family as game/AllocCountedArray.c at a much
 * larger 0x42C-byte stride, and the same r30/r31 register tie-break
 * fixed by routing the GameHeapAlloc call through a local
 * static-inline wrapper (found via decomp-permuter). Only one direct
 * `bl` caller found (0x800AD970), not yet identified.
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
