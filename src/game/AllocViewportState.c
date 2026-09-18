#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"
#include "game/fn_8007C38C.h"


/**
 * @note Address: 0x800BF040
 * @note Size: 0x68
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (matches m2c's translation once
 * the real memset(ptr, 0, size) argument order is fixed). Allocates a
 * 0x2C-byte block via GameHeapAlloc, zeroes it, and on success stores
 * fn_8007C38C(1) (still auto-blob passthrough, not independently
 * landed - itself allocates a large 0x4200-byte buffer) at +0xC and
 * the default screen dimensions 640/480 at +0x24/+0x28. 5 direct `bl`
 * callers found, none yet identified. Real struct/field names
 * unconfirmed.
 */
void *MaybeAllocViewportState(void) {
    void *ctx = GameHeapAlloc(0x2C);

    if (ctx != NULL) {
        memset(ctx, 0, 0x2C);
        *(s32 *) ctx = 0;
        *(s32 *) ((u8 *) ctx + 0xC) = fn_8007C38C(1);
        *(s32 *) ((u8 *) ctx + 0x24) = 0x280;
        *(s32 *) ((u8 *) ctx + 0x28) = 0x1E0;
    }
    return ctx;
}
