#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"

/**
 * @note Address: 0x8012DCA8
 * @note Size: 0x64
 *
 * Confirmed via ground-truth disasm (matches m2c's translation once
 * the real memset(ptr, 0, size) argument order is fixed). Allocates a
 * `count*0x40+8`-byte buffer via GameHeapAlloc, zeroes it, and on
 * success stores `count` at offset 0 - same shape as
 * game/AllocCountedArray.c/AllocCountedWordArray.c at a 0x40-byte
 * stride, and the same accepted size/buf register tie-break plateau
 * (retail: size in r30/buf in r31; this compile: opposite pairing).
 * Only one direct `bl` caller found (0x800AD95C), not yet identified.
 */
s32 *MaybeAllocCounted64ByteArray(s32 count) {
    s32 size = (count << 6) + 8;
    s32 *buf = GameHeapAlloc(size);

    if (buf != NULL) {
        memset(buf, 0, size);
        *buf = count;
    }
    return buf;
}
