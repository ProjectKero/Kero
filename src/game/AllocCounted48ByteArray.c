#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"

/**
 * @note Address: 0x8013BB58
 * @note Size: 0x64
 *
 * Confirmed via ground-truth disasm (matches m2c's translation once
 * the real memset(ptr, 0, size) argument order is fixed). Allocates a
 * `count*0x30+0x88`-byte buffer via GameHeapAlloc, zeroes it, and on
 * success stores `count` at offset 0 - same shape as
 * game/AllocCountedArray.c/AllocCountedWordArray.c/
 * AllocCounted64ByteArray.c at a 0x30-byte stride, and the same
 * accepted size/buf register tie-break plateau. Only one direct `bl`
 * caller found (0x800AD97C), not yet identified.
 */
s32 *MaybeAllocCounted48ByteArray(s32 count) {
    s32 size = count * 0x30 + 0x88;
    s32 *buf = GameHeapAlloc(size);

    if (buf != NULL) {
        memset(buf, 0, size);
        *buf = count;
    }
    return buf;
}
