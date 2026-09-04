#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"
#include "game/AllocCounted64ByteArray.h"

/**
 * @note Address: 0x8012DCA8
 * @note Size: 0x64
 *
 * TRUE 100% via ground-truth disasm. Allocates a `count*0x40+8`-byte
 * buffer via GameHeapAlloc, zeroes it, and on success stores `count`
 * at offset 0 - same shape as
 * game/AllocCountedArray.c/AllocCountedWordArray.c at a 0x40-byte
 * stride. The r30/r31 register tie-break is fixed by routing the
 * GameHeapAlloc call through a local static-inline wrapper (found via
 * decomp-permuter); the wrapper returns `s32 *` (matching `buf`'s own
 * type) so the pointer-type conversion happens inside the wrapper,
 * not via an extra `mr` at the call site. Sole caller is
 * game/InitActorManager.c (`InitActorManager(0x200)`, was
 * fn_800AD8F8 at 0x800AD95C) - stored at g_actorManager+0x54
 * (released via fn_8012DC34 in game/MaybeResetActorManager.c).
 */
static inline s32 *AllocFromGameHeap(s32 size) {
    return GameHeapAlloc(size);
}

s32 *MaybeAllocCounted64ByteArray(s32 count) {
    s32 size = (count << 6) + 8;
    s32 *buf = AllocFromGameHeap(size);

    if (buf != NULL) {
        memset(buf, 0, size);
        *buf = count;
    }
    return buf;
}
