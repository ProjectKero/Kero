#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"
#include "game/thp/ThpPlayer.h"


/**
 * @note Address: 0x800BF040
 * @note Size: 0x68
 * @note Match: 100.00% (fuzzy)
 *
 * Allocates a 0x2C-byte block via GameHeapAlloc, zeroes it, and on success
 * stores ThpPlayerInit(1) (still auto-blob passthrough, not independently
 * landed - itself allocates a large 0x4200-byte buffer) at +0xC and the
 * default screen dimensions 640/480 at +0x24/+0x28.
 */
void *MaybeAllocViewportState(void) {
    void *ctx = GameHeapAlloc(0x2C);

    if (ctx != NULL) {
        memset(ctx, 0, 0x2C);
        *(s32 *) ctx = 0;
        *(s32 *) ((u8 *) ctx + 0xC) = (s32) ThpPlayerInit(1);
        *(s32 *) ((u8 *) ctx + 0x24) = 0x280;
        *(s32 *) ((u8 *) ctx + 0x28) = 0x1E0;
    }
    return ctx;
}
