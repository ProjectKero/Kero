#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"

/**
 * @note Address: 0x80135184
 * @note Size: 0x64
 *
 * Confirmed via ground-truth disasm (matches m2c's translation once
 * the real memset(ptr, 0, size) argument order is fixed). The final
 * store is a real `sth` (16-bit), but `count` itself must stay s32 -
 * declaring it s16 makes MWCC insert an `extsh` before the `mulli`
 * that retail doesn't have, since retail's own multiply operates on
 * the raw incoming register with no sign-extension. Allocates a
 * `count*0x42C+0x530`-byte buffer via GameHeapAlloc, zeroes it, and on
 * success stores `count` at offset 0x52E - same family as
 * game/AllocCountedArray.c at a much larger 0x42C-byte stride, and
 * (once `count` was fixed to s32) the same accepted size/buf register
 * tie-break plateau. Only one direct `bl` caller found (0x800AD970),
 * not yet identified.
 */
void *MaybeAllocCounted1068ByteArray(s32 count) {
    s32 size = count * 0x42C + 0x530;
    void *buf = GameHeapAlloc(size);

    if (buf != NULL) {
        memset(buf, 0, size);
        *(s16 *) ((u8 *) buf + 0x52E) = count;
    }
    return buf;
}
