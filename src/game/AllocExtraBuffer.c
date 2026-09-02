#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"
#include "game/AllocExtraBuffer.h"

/**
 * @note Address: 0x8012A2EC
 * @note Size: 0x8C
 *
 * Generic "(re)allocate ctx's extra data buffer" helper: frees any
 * existing buffer at ctx+0x74 first (unless ctx+0x10's top bit 0x80000000
 * is set, a "borrowed, don't free" flag), then allocates a fresh
 * `size`-byte buffer via GameHeapAlloc, zeroes it, stores it back at
 * ctx+0x74, and updates ctx+0x10's low 31 bits to `flags` (clearing the
 * borrowed-flag bit in the process). Returns the new buffer. Used by
 * both game/AllocActor.c (per-type "extra data") and
 * game/InitRenderSlotFromTemplate.c (its own 0x180-byte body) - a
 * shared primitive across at least 2 different object systems, not
 * actor-specific. Confirmed via ground-truth disasm
 * (build/GKREB2/asm/auto_01_801282E4_text.s) - the GameHeapFree call is
 * a real 1-arg call (the old buffer pointer) even though it reads as
 * 0-arg from m2c alone (K&R dead-register mismatch, see
 * kero_no_kr_functions memory). TRUE 100% match, 35/35 instructions -
 * needed the memset's source pointer to be freshly re-read from
 * ctx+0x74 rather than reusing the just-allocated local (the "always
 * re-fetch a nested pointer field" tell, see
 * kero_dont_cache_pointer_fields memory).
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
