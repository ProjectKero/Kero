#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"
#include "game/AllocCounted48ByteArray.h"

/**
 * @note Address: 0x8013BB58
 * @note Size: 0x64
 *
 * TRUE 100% via ground-truth disasm. Allocates a `count*0x30+0x88`-
 * byte buffer via GameHeapAlloc, zeroes it, and on success stores
 * `count` at offset 0 - same shape as
 * game/AllocCountedArray.c/AllocCountedWordArray.c/
 * AllocCounted64ByteArray.c at a 0x30-byte stride. The r30/r31
 * register tie-break is fixed by routing the GameHeapAlloc call
 * through a local static-inline wrapper (found via decomp-permuter);
 * the wrapper returns `s32 *` (matching `buf`'s own type) so the
 * pointer-type conversion happens inside the wrapper, not via an
 * extra `mr` at the call site. Sole caller is
 * game/InitActorManager.c (`InitActorManager(0x80)`, was
 * fn_800AD8F8 at 0x800AD97C) - stored at g_actorManager+0x60
 * (released via fn_8013BA7C in game/MaybeResetActorManager.c).
 */
static inline s32 *AllocFromGameHeap(s32 size) {
    return GameHeapAlloc(size);
}

s32 *MaybeAllocCounted48ByteArray(s32 count) {
    s32 size = count * 0x30 + 0x88;
    s32 *buf = AllocFromGameHeap(size);

    if (buf != NULL) {
        memset(buf, 0, size);
        *buf = count;
    }
    return buf;
}
