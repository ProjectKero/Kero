#include <dolphin/types.h>

/**
 * @note Address: 0x800CA1DC
 * @note Size: 0x70
 *
 * Classic AABB-vs-AABB overlap test: `box1` is 6 contiguous floats
 * (min.x/y/z then max.x/y/z); `otherMin`/`otherMax` are the other
 * box's min/max corners. Returns 1 if box1's min is within
 * `otherMax` and box1's max is within `otherMin` on all 3 axes (i.e.
 * the boxes overlap), 0 otherwise. Sibling of the MaybeTestAabbAgainstFrustum/
 * TestPointWithinScaledRadiusOfAabb AABB-cluster functions. Real struct/field names
 * unconfirmed; no caller found yet (0x800CA150's own `bl` target,
 * not yet identified itself). TRUE 100% via raw_bytes_match - needed
 * all 6 axis checks expressed as a single `||`-chained failure
 * condition (matching retail's single shared "return 0" jump target)
 * rather than a `&&`-chained success condition (which instead compiled
 * `<=`/`>=` into extra `cror`+`mfcr` flag-combining instructions).
 */
s32 CheckAabbOverlap(f32 *box1, f32 *otherMin, f32 *otherMax) {
    if (box1[0] > otherMax[0] || box1[1] > otherMax[1] || box1[2] > otherMax[2] ||
        box1[3] < otherMin[0] || box1[4] < otherMin[1] || box1[5] < otherMin[2]) {
        return 0;
    }
    return 1;
}
