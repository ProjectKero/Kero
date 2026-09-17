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
 *
 * Allocates a 0xAA0-byte object via GameHeapAlloc and zero-initializes
 * it, then (on success) sets its own +0x20/+0x24/+0x28 float triplet to
 * FLT_MAX and its +0x2c/+0x30/+0x34 triplet to -FLT_MAX. Those are the
 * same two offsets game/MaybeTestAabbAgainstFrustum.c's own comment identifies as this
 * object's "max"/"min" AABB corners (its `a` argument) - so this is very
 * likely that same object type's allocator, resetting the AABB to a
 * degenerate/inside-out starting box before real bounds get accumulated
 * elsewhere. Real struct/field names beyond the AABB pair are
 * unconfirmed; no caller found yet.
 *
 * NonMatching: fully correct logic/operands/registers (both float
 * constants load into the right registers, both triplets store to the
 * right offsets - confirmed via full instruction diff), but retail
 * hoists BOTH `lfs` loads to before either triplet's stores while every
 * structural variant tried here (direct extern reads, cached locals in
 * every declaration/assignment/store order, chained assignment, this
 * SetFloatTriplet helper) instead loads the 2nd constant right before
 * its own triplet's stores - a scheduling-only residual (5 real
 * differences, all past the 1st triplet). A short decomp-permuter
 * search (bounded run, stopped after ~13 min with no zero-diff result)
 * didn't find a fix either; not chased further.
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
