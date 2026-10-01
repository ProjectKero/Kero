#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/CollisionNode.h"
#include "game/TransformPoint.h"
#include "game/Scene.h"
#include "game/TestPointWithinScaledRadiusOfAabb.h"


/**
 * @note Address: 0x800B5B54
 * @note Size: 0x10C
 * @note Match: 92.96% (fuzzy)
 *
 * `a`'s shape's radius, scaled by `a->scale.x`, is the test radius. Computes a
 * world position via `TransformPoint(&pos, a+0x38, c)` (`c` forwarded
 * straight through - dead here otherwise, per DrawItemListSetup.c/
 * RenderSlotItems.c's confirmed 3-arg TransformPoint signature), then for
 * each of pos.x/y/z clamps against `b`'s min corner (+0x0/+0x4/+0x8) and
 * max corner (+0xc/+0x10/+0x14) - classic point-to-AABB clamped squared
 * distance - and returns whether the accumulated squared distance is
 * within radius^2. Sibling of SegmentHitsPlane (same previously-
 * unclaimed 33-function cluster, same kSegmentIntersectZero constant, here reused
 * by retail as both the axis-clamp threshold and the sum accumulator's
 * initial value - kept as the same extern rather than a literal to stay
 * byte-faithful regardless of its exact value). NonMatching: prologue/
 * frame shape and overall control flow are exact (confirmed via full
 * instruction diff), but the running-sum accumulator lands in a
 * different register than retail chose for the axis-2/3 fmadds target,
 * needing an extra `fmr` retail doesn't have - a register-allocation
 * tie-break, not a logic gap. Tried a short decomp-permuter search
 * (best score 1585 vs base 2105, ~5 min unattended); every "improved"
 * candidate it found actually drops or duplicates a real `sum +=` update
 * (a correctness-breaking mutation the difflib-based scorer can't see -
 * see kero_permuter_setup memory's AcquireResourceSlot precedent for the
 * same false-positive mechanism), so none are safe to port back. Real
 * logic/operand roles fully confirmed via disasm cross-check. Re-ran
 * longer (~3200 iterations, -j 8, GC/2.7 + `-use_lmw_stmw on`) after the
 * CollisionNode struct conversion - same pattern held, best score 1855
 * vs base 2140, still no zero-score/safe candidate found.
 */
s32 TestPointWithinScaledRadiusOfAabb(CollisionNode *a1, Vec *b, Mtx44 c) {
    f32 *box = &b->x;
    ShapeTable *table = g_scene->shapeTable;
    u16 idx = a1->shapeIndex;
    ShapeRecord *shape = table->entries[idx].shape;
    f32 radius = shape->radius;
    f32 pos[3];
    f32 sum;
    f32 d;

    radius *= a1->scale.x;
    TransformPoint(pos, &a1->pos, c);

    sum = kSegmentIntersectZero;

    d = pos[0] - box[0];
    if (d < kSegmentIntersectZero || (d = pos[0] - box[3], d > kSegmentIntersectZero)) {
        sum = d * d + sum;
    }

    d = pos[1] - box[1];
    if (d < kSegmentIntersectZero || (d = pos[1] - box[4], d > kSegmentIntersectZero)) {
        sum = d * d + sum;
    }

    d = pos[2] - box[2];
    if (d < kSegmentIntersectZero || (d = pos[2] - box[5], d > kSegmentIntersectZero)) {
        sum = d * d + sum;
    }

    if (sum >= radius * radius) {
        return 0;
    }
    return 1;
}
