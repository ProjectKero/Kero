#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"

extern const f32 kFltMax;  // FLT_MAX
extern const f32 kNegFltMax;  // -FLT_MAX

static inline void SetFloatTriplet(u8 *base, f32 value) {
    *(f32 *) (base + 0x0) = value;
    *(f32 *) (base + 0x4) = value;
    *(f32 *) (base + 0x8) = value;
}

/**
 * @note Address: 0x800AA7CC
 * @note Size: 0x64
 * @note Match: 100% (fuzzy)
 *
 * Allocates a 0xAA0-byte object via GameHeapAlloc and zero-initializes
 * it, then (on success) sets its own +0x20/+0x24/+0x28 float triplet to
 * FLT_MAX and its +0x2c/+0x30/+0x34 triplet to -FLT_MAX. Those are the
 * same two offsets game/MaybeTestAabbAgainstFrustum.c's own comment
 * identifies as this object's "max"/"min" AABB corners (its `a`
 * argument) - so this is very likely that same object type's allocator,
 * resetting the AABB to a degenerate/inside-out starting box before
 * real bounds get accumulated elsewhere.
 */
void *AllocAndInitAabbObject(void) {
    u8 *obj = (u8 *) GameHeapAlloc(0xaa0);

    if (obj != NULL) {
        memset(obj, 0, 0xaa0);
        SetFloatTriplet(obj + 0x20, kFltMax);
        SetFloatTriplet(obj + 0x2c, kNegFltMax);
    }
    return obj;
}
