#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"

/**
 * @note Address: 0x8012A5C4
 * @note Size: 0x64
 *
 * Confirmed via ground-truth disasm (matches m2c's translation once
 * the real memset(ptr, 0, size) argument order is fixed). Allocates a
 * `count*8+8`-byte buffer via GameHeapAlloc, zeroes it, and on success
 * stores `count` at offset 0 - an 8-byte-stride counted-array
 * allocator, same shape as game/AllocCountedArray.c (0x60-byte
 * stride) at a different stride - and the same known register tie-
 * break plateau: retail keeps `size` in r30/`buf` in r31, this compile
 * picks the opposite pairing. Only one direct `bl` caller found
 * (0x800AD938), not yet identified.
 */
s32 *MaybeAllocCountedWordArray(s32 count) {
    s32 size = count * 8 + 8;
    s32 *buf = GameHeapAlloc(size);

    if (buf != NULL) {
        memset(buf, 0, size);
        *buf = count;
    }
    return buf;
}
