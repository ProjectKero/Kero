#include <dolphin/types.h>
#include <string.h>
#include "game/FreeRenderSlotWeightBlendData.h"
#include "game/FreeIndexedElementArray.h"
#include "game/GameHeap.h"

extern const f32 kFltMax; /* FLT_MAX - AABB min-reset constant, see game/PrecomputeWeightBlendSlots.c's own comment */
extern const f32 kNegFltMax; /* -FLT_MAX - AABB max-reset constant, see game/PrecomputeWeightBlendSlots.c's own comment */

/**
 * @note Address: 0x800AA6A8
 * @note Size: 0x124
 * @note Match: 100% (fuzzy)
 *
 * Real state-teardown/free helper for the SAME render-slot weight-blend
 * struct game/PrecomputeWeightBlendSlots.c builds and game/DrawWeightBlendedColorAttributes.c draws from
 * (shared `kFltMax`/`kNegFltMax` AABB-reset constants confirm the link).
 * No-ops on a NULL `actor`. Frees 8 fixed IndexedElementArray fields
 * (+0x374/+0x380/+0x384/+0x388/+0x38c/+0x390/+0x394/+0x398) plus a
 * variable-count array of them (0x1c-byte stride starting at `actor`
 * itself, field +0x3b8 each, count at +0x39c), memsets the leading
 * 0xAA0 bytes to 0, resets the AABB fields at +0x20/+0x24/+0x28 to
 * FLT_MAX and +0x2c/+0x30/+0x34 to -FLT_MAX, then frees `actor` itself
 * via GameHeapFree.
 */
void FreeRenderSlotWeightBlendData(void *actor) {
    s32 i;
    u8 *elem;
    u8 *a;

    if ((a = (u8 *) actor) != NULL) {
        if (*(void **) (a + 0x374) != NULL) {
            MaybeFreeIndexedElementArray(*(void **) (a + 0x374));
        }
        if (*(void **) (a + 0x380) != NULL) {
            MaybeFreeIndexedElementArray(*(void **) (a + 0x380));
        }
        if (*(void **) (a + 0x384) != NULL) {
            MaybeFreeIndexedElementArray(*(void **) (a + 0x384));
        }
        if (*(void **) (a + 0x388) != NULL) {
            MaybeFreeIndexedElementArray(*(void **) (a + 0x388));
        }
        if (*(void **) (a + 0x38C) != NULL) {
            MaybeFreeIndexedElementArray(*(void **) (a + 0x38C));
        }
        if (*(void **) (a + 0x390) != NULL) {
            MaybeFreeIndexedElementArray(*(void **) (a + 0x390));
        }
        if (*(void **) (a + 0x394) != NULL) {
            MaybeFreeIndexedElementArray(*(void **) (a + 0x394));
        }
        if (*(void **) (a + 0x398) != NULL) {
            MaybeFreeIndexedElementArray(*(void **) (a + 0x398));
        }

        for (i = 0, elem = a; i < *(s32 *) (a + 0x39C); elem += 0x1C, i++) {
            if (*(void **) (elem + 0x3B8) != NULL) {
                MaybeFreeIndexedElementArray(*(void **) (elem + 0x3B8));
            }
        }

        memset(a, 0, 0xAA0);
        {
            f32 negMax = kNegFltMax;
            f32 max = kFltMax;

            *(f32 *) (a + 0x20) = max;
            *(f32 *) (a + 0x24) = max;
            *(f32 *) (a + 0x28) = max;
            *(f32 *) (a + 0x2C) = negMax;
            *(f32 *) (a + 0x30) = negMax;
            *(f32 *) (a + 0x34) = negMax;
        }
        GameHeapFree(a);
    }
}
