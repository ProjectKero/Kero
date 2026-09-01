#include <dolphin/types.h>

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
