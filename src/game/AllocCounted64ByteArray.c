#include <dolphin/types.h>
#include <string.h>
#include "m2c_macros.h"
#include "game/GameHeap.h"
#include "game/AllocCounted64ByteArray.h"
#include "game/fn_8012DD0C.h"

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

/**
 * @note Address: 0x8012DD0C
 * @note Size: 0x38
 *
 * TRUE 100%. If *arg1 is non-zero, clears arg0+0x150 and forwards to
 * fn_8012DD44(arg0, *arg1) (still undecompiled, 0x8012DD44). Confirmed
 * via ground-truth disasm that fn_8012DD44's real 1st parameter is arg0
 * itself (forwarded through in r3, never touched after entry) and its
 * 2nd parameter is *arg1 (r4) - m2c's naive single-u32-arg guess put
 * *arg1 in r3 instead, a genuine register mismatch (not a display
 * artifact - confirmed by direct disasm of both the retail DOL bytes
 * and this compile's own .o, since objdiff-cli's side-by-side display
 * is not reliably positional/register-accurate here). Real struct/field
 * names unconfirmed. Confirmed caller: game/fn_800ACD78.c, which passes
 * its own `am+0x5C` field (the same stream-buffer pointer forwarded to
 * MaybeClearStreamBuffer) as `arg1`. Address-contiguous with
 * MaybeAllocCounted64ByteArray above, fused into this file.
 */
M2C_UNK fn_8012DD44(void *, u32);

void fn_8012DD0C(void *arg0, u32 *arg1) {
    if (*arg1 != 0U) {
        M2C_FIELD(arg0, s32 *, 0x150) = 0;
        fn_8012DD44(arg0, *arg1);
    }
}
