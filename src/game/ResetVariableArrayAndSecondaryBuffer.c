#include <dolphin/types.h>
#include "game/GameHeap.h"
#include "game/ResetVariableArrayAndSecondaryBuffer.h"

/**
 * @note Address: 0x8012AC68
 * @note Size: 0xC0
 * @note Match: 100% (fuzzy)
 *
 * Teardown/reset helper for a small header owning a variable-length
 * array plus a secondary buffer (real struct/field names unconfirmed).
 * If the own +0xc field (a heap pointer) is non-NULL, walks a 0x60-byte-
 * stride array of `*(u16 *)(own+0xa)` entries, zeroing each entry's own
 * +0/+2 (u16) and +4/+8/+0x50 (s32) sub-fields - +0x50 is written twice
 * in a row - then frees the array via GameHeapFree. If the own +0x14
 * field (a second, independent heap pointer) is non-NULL, frees it too
 * and clears it. Unconditionally resets +0x2/+0xa/+0xc/+0x10 to 0.
 *
 * Confirmed callers: game/PoolNodeReleaseHook.c's type-4 pool-node
 * teardown case (`ResetVariableArrayAndSecondaryBuffer(sub + 0x30)`), and
 * a second call site at 0x8013bae4 inside game/ResetRenderSlotLookupTable.c
 * (`ResetVariableArrayAndSecondaryBuffer(node + 0x10)` per "slow" bucket
 * node, see that file's own doc comment).
 */
static inline u8 *GetVariableArrayEntry(u8 *base, s32 index) {
    return base + index * 0x60;
}

void ResetVariableArrayAndSecondaryBuffer(void *arg0) {
    u8 *p = (u8 *) arg0;
    u8 *entry;
    s32 i;

    if (*(void **) (p + 0xc) != NULL) {
        for (i = 0; i < *(u16 *) (p + 0xa); i++) {
            entry = GetVariableArrayEntry(*(u8 **) (p + 0xc), i);
            *(u16 *) (entry + 2) = 0;
            *(s32 *) (entry + 0x50) = 0;
            *(u16 *) (entry + 0) = 0;
            *(s32 *) (entry + 4) = 0;
            *(s32 *) (entry + 8) = 0;
            *(s32 *) (entry + 0x50) = 0;
        }
        GameHeapFree(*(void **) (p + 0xc));
    }

    if (*(void **) (p + 0x14) != NULL) {
        GameHeapFree(*(void **) (p + 0x14));
        *(void **) (p + 0x14) = NULL;
    }

    *(u16 *) (p + 0xa) = 0;
    *(void **) (p + 0xc) = NULL;
    *(u16 *) (p + 2) = 0;
    *(s32 *) (p + 0x10) = 0;
}
