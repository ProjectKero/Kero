#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"

/**
 * @note Address: 0x8012CCFC
 * @note Size: 0x64
 *
 * Confirmed via ground-truth disasm (matches m2c's translation once
 * the real memset(ptr, 0, size) argument order is fixed). Allocates a
 * `count*0x80+0x10`-byte buffer via GameHeapAlloc, zeroes it, and on
 * success stores `count` at offset 4 (not 0, unlike its siblings) -
 * same family as game/AllocCountedArray.c at a 0x80-byte stride, and
 * the same accepted size/buf register tie-break plateau. Only one
 * direct `bl` caller found (0x800AD92C), not yet identified.
 */
void *MaybeAllocCounted128ByteArray(s32 count) {
    s32 size = (count << 7) + 0x10;
    void *buf = GameHeapAlloc(size);

    if (buf != NULL) {
        memset(buf, 0, size);
        *(s32 *) ((u8 *) buf + 4) = count;
    }
    return buf;
}
