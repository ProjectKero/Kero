#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"
#include "game/AllocExtraBuffer.h"

/**
 * @note Address: 0x8012A2EC
 * @note Size: 0x8C
 * @note Match: 100% (fuzzy)
 *
 * Generic "(re)allocate ctx's extra data buffer" helper: frees any
 * existing buffer at ctx+0x74 first (unless ctx+0x10's top bit
 * 0x80000000 is set, a "borrowed, don't free" flag), then allocates a
 * fresh `size`-byte buffer via GameHeapAlloc, zeroes it, stores it
 * back at ctx+0x74, and updates ctx+0x10's low 31 bits to `flags`
 * (clearing the borrowed-flag bit in the process). Returns the new
 * buffer.
 */
void *AllocExtraBuffer(void *ctx, s32 size, s32 flags) {
    void *old = *(void **) ((u8 *) ctx + 0x74);

    if (old != NULL && (*(u32 *) ((u8 *) ctx + 0x10) & 0x80000000) == 0) {
        GameHeapFree(old);
    }

    *(void **) ((u8 *) ctx + 0x74) = GameHeapAlloc(size);
    memset(*(void **) ((u8 *) ctx + 0x74), 0, size);

    *(u32 *) ((u8 *) ctx + 0x10) = (*(u32 *) ((u8 *) ctx + 0x10) & 0x7FFFFFFF) | (u32) flags;

    return *(void **) ((u8 *) ctx + 0x74);
}
