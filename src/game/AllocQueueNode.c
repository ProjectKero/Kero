#include <dolphin/types.h>
#include "game/InvokeTaskCallback.h"

typedef void *(*PoolAllocFunc)(s32 ctx, s32 a, s32 size);

/**
 * @note Address: 0x8013DB00
 * @note Size: 0x84
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_8013D1CC_text.s).
 * Allocates a 0x1C-byte node from `pool`'s own allocator (a function
 * pointer at pool+0x20, called with pool's own context at pool+0x28,
 * literal 1, and size 0x1C), then initializes it if the allocation
 * succeeded: zeroes the first word, stores `a`/`b` as bytes at +0x10/+0x11
 * and `c`/`d` as words at +0x14/+0x18. True 100%.
 */
void MaybeAllocQueueNode(s8 a, s8 b, s32 c, s32 d, void *pool) {
    PoolAllocFunc alloc = *(PoolAllocFunc *) ((u8 *) pool + 0x20);
    void *node = alloc(*(s32 *) ((u8 *) pool + 0x28), 1, 0x1C);

    if (node != NULL) {
        *(s32 *) node = 0;
        *(s8 *) ((u8 *) node + 0x10) = a;
        *(s8 *) ((u8 *) node + 0x11) = b;
        *(s32 *) ((u8 *) node + 0x14) = c;
        *(s32 *) ((u8 *) node + 0x18) = d;
    }
}

typedef void (*PoolReleaseFunc)(s32 ctx, void *item);
typedef s32 (*PoolQueryFunc)(s32 a, s32 b, s32 c);

/**
 * @note Address: 0x8013DB84
 * @note Size: 0xF8
 *
 * `channel`'s own real address (0x8013DB84) sits immediately after
 * MaybeAllocQueueNode's own claim; called from fn_8013C9AC (2 call
 * sites), not yet independently landed. `pool`'s release callback
 * (pool+0x24, called with pool's own context at pool+0x28) is
 * re-fetched fresh from `pool` before every one of the 4 calls below -
 * confirmed via disasm, never cached into a local, same "always
 * re-fetch" tell as game/RenderSlotLink.c/AllocRenderSlotEntry.c. If
 * `channel`'s state (+0) is 4 or 5, releases its own +0xC item first;
 * if state is 6, calls MaybeInvokeTaskCallback(+4, pool) first. Always then resets
 * state/+0x1C/+0x20 to 0, copies +0x28 into both +0x30 and +0x34, and -
 * if a query function pointer is present at +0x38 - calls it with
 * (0,0,0) and stores the result into both +0x3C and pool+0x30. Finally
 * releases +0x28, +0x24, and `channel` itself (in that order) through
 * the pool. Confirmed via ground-truth disasm
 * (build/GKREB2/asm/auto_01_8013DB84_text.s). True 100% (raw-byte
 * verified).
 */
s32 MaybeReleaseQueueChannel(void *channel, void *pool) {
    s32 state = *(s32 *) channel;
    void *item28;

    if (state == 4 || state == 5) {
        (*(PoolReleaseFunc *) ((u8 *) pool + 0x24))(*(s32 *) ((u8 *) pool + 0x28), *(void **) ((u8 *) channel + 0xC));
    }
    if (*(s32 *) channel == 6) {
        MaybeInvokeTaskCallback(*(s32 *) ((u8 *) channel + 4), pool);
    }

    *(s32 *) channel = 0;
    *(s32 *) ((u8 *) channel + 0x1C) = 0;
    *(s32 *) ((u8 *) channel + 0x20) = 0;
    item28 = *(void **) ((u8 *) channel + 0x28);
    *(void **) ((u8 *) channel + 0x34) = item28;
    *(void **) ((u8 *) channel + 0x30) = item28;

    {
        PoolQueryFunc query = *(PoolQueryFunc *) ((u8 *) channel + 0x38);
        if (query != NULL) {
            s32 result = query(0, 0, 0);
            *(s32 *) ((u8 *) channel + 0x3C) = result;
            *(s32 *) ((u8 *) pool + 0x30) = result;
        }
    }

    (*(PoolReleaseFunc *) ((u8 *) pool + 0x24))(*(s32 *) ((u8 *) pool + 0x28), *(void **) ((u8 *) channel + 0x28));
    (*(PoolReleaseFunc *) ((u8 *) pool + 0x24))(*(s32 *) ((u8 *) pool + 0x28), *(void **) ((u8 *) channel + 0x24));
    (*(PoolReleaseFunc *) ((u8 *) pool + 0x24))(*(s32 *) ((u8 *) pool + 0x28), channel);

    return 0;
}
