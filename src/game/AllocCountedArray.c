#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"
#include "game/AllocCountedArray.h"

/**
 * @note Address: 0x800A6378
 * @note Size: 0x64
 *
 * Allocates a `count*0x60+0xC`-byte buffer via GameHeapAlloc, zeroes
 * the whole thing, and (on success) stores `count` at offset 0 -
 * looks like a generic "counted array of 0x60-byte elements, 0xC-byte
 * header" allocator (a 0x60-byte element stride shows up elsewhere in
 * this project's render-slot/actor clusters, but not independently
 * confirmed here). TRUE 100% via ground-truth disasm. Calling
 * GameHeapAlloc directly makes MWCC swap `size`/`buf` into the
 * opposite saved registers from retail (r30/r31 tie-break); routing
 * the call through the local AllocFromGameHeap wrapper reproduces
 * retail's exact register assignment. Sole caller is
 * game/InitActorManager.c's own actor-manager constructor
 * (`InitActorManager`, was fn_800AD8F8) - stored at g_actorManager+0x58,
 * released via fn_800A636C in game/MaybeResetActorManager.c. Real
 * purpose/element type still not confirmed, hence the Maybe prefix.
 */
static inline void *AllocFromGameHeap(s32 size) {
    return GameHeapAlloc(size);
}

void *MaybeAllocCountedArray(s32 count) {
    s32 size = count * 0x60 + 0xC;
    void *buf = AllocFromGameHeap(size);

    if (buf != NULL) {
        memset(buf, 0, size);
        *(s32 *) buf = count;
    }

    return buf;
}
