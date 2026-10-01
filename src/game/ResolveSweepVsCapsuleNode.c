#include <dolphin/types.h>
#include <math.h>
#include "game/FastSqrt.h"
#include "game/CollisionNode.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/Scene.h"
#include "game/SweepQueryContext.h"
#include "game/PsVec.h"

#include "game/Vec3NormalizeH.h"

extern const f32 kSegmentIntersectZero; /* 0.0f */
extern const f32 lbl_8029ED70; /* Y-band padding constant, unconfirmed real value */
extern const f32 lbl_8029ED80; /* step-up "overlap must exceed this" threshold, unconfirmed real value */

/* already landed as Vec3NormalizeH (game/Vec3NormalizeH.c): normalizes a
 * Vec3 in place, void return - but every caller in this cluster (see also
 * game/OpSpawnActorFromDirectionVector.c) reuses the pre-normalize magnitude retail leaves
 * sitting in f1 right before the real `blr`, hence the `f32`-returning
 * extern here instead of the real `void` signature. */

/* still undecompiled: 3D distance sqrt(x^2+y^2+z^2) via rsqrte+Newton-
 * Raphson refine, then *lenSq to recover sqrt - see game/ResolveCircleOverlapXZ.c. */

/**
 * @note Address: 0x800B4A04
 * @note Size: 0x334
 * @note Match: 88.66% (fuzzy)
 *
 * Per-candidate sweep-vs-capsule collision resolve, one of the 3 shape
 * tests game/ResolveActorSweepCollision.c's driver dispatches into (sibling of
 * game/TestSweepVsFacePlaneAndPolygonWithThreshold.c's face/polygon test and game/ResolveSweepVsQuadFootprint.c). `self`
 * is the same octree/shape "node" struct family as game/FindNearestSteppableNodeY.c/
 * game/QueryCollisionTreeRange.c (flags @0x10, shapeIndex @0x14, heightBot @0x24,
 * heightTop @0x30, position Vec3 @0x38/0x3c/0x40); `other` is the moving
 * actor's own sweep record (facing/velocity direction Vec3 @0x10/0x14/
 * 0x18, running best-time-of-impact accumulator @0xc, "which node hit"
 * pointer @0x8, previous position Vec3 @0x28/0x2c/0x30, current position
 * Vec3 @0x34/0x38/0x3c, contact-point output Vec3 @0x154/0x158/0x15c -
 * same accumulator convention as TestSweepVsFacePlaneAndPolygonWithThreshold.c's `record->0xc`).
 *
 * 1. Early-out unless `other`'s current Y overlaps `self`'s
 *    [heightBot, heightTop] band (plus `farg1` padding) - same style of
 *    band test as ResolveCircleOverlapXZ.c's Y check.
 * 2. Looks up `self`'s shape (`g_scene->shapeTable->entries[self->
 *    shapeIndex].shape`) and tests the ground-plane
 *    (Y=0) delta from `self` to `other`'s current position against it via
 *    the now-landed game/ComputeDistanceHelpers.c's ComputeXZDistance,
 *    compared directly against the shape's own radius field
 *    (`shape->radius`) plus `farg0` (`threshold`) at THIS call site -
 *    CORRECTED a real bug found while landing that dependency: an earlier
 *    pass's guess had passed the shape as a 2nd argument (as if the
 *    radius gating happened INSIDE the callee); ground-truth disasm of
 *    ComputeXZDistance's own body proves it's a real 1-arg pure length
 *    function (r4 never read) - the radius comparison has always
 *    genuinely happened here, at the call site, not inside the callee.
 * 3. If `canStepUp` is set and `self`'s flags have bit 0x100 (a "steppable"
 *    flag, matching the same bit tested by other functions in this
 *    cluster), and `other` is close enough to `self`'s top to step onto
 *    it, nudges `other`'s Y up onto the ledge, re-derives the cached
 *    `delta0` (other's position minus the querying object's position) and
 *    returns 0 (a "step up instead of colliding" escape).
 * 4. Otherwise, takes the Y-flattened direction `delta0`, normalizes it
 *    (NormalizeVec3 doubles as the pre-normalize magnitude, see
 *    game/OpSpawnActorFromDirectionVector.c), rejects the offset from
 *    `other`'s previous position to `self` against it to get the
 *    perpendicular distance, and solves the swept-circle half-chord against
 *    `shape->radius + threshold`. The along-track coordinate for the chord
 *    is measured from `other`'s CURRENT position. On improving the running
 *    best fraction it commits: `winnerNode`, and the contact point on the
 *    capsule's surface (the XZ offset from `self` to `other`, rescaled to
 *    the padded radius, around `self`'s position).
 *
 * NonMatching: the paired-single structure follows retail (SubVec/SubVecXZ/
 * RejectVec/DotVec/ScaleVec); the remaining gap is stack layout and
 * register numbering of the temporaries.
 */
s32 ResolveSweepVsCapsuleNode(void *self, void *other, s32 canStepUp, f32 threshold, f32 yPad) {
    CollisionNode *nodeSelf = (CollisionNode *) self;
    SweepQueryContext *ctx = (SweepQueryContext *) other;
    f32 otherY = ctx->srcPoints[1].y;
    f32 selfY = nodeSelf->pos.y;
    f32 dist;
    Vec delta1;
    ShapeRecord *shape;

    if ((lbl_8029ED70 + otherY) > (selfY + nodeSelf->extentMax.y) ||
        (otherY + yPad) < (selfY + nodeSelf->extentMin.y)) {
        return 0;
    }

    /* The shape pointer is taken before ComputeXZDistance but its radius is
     * only read after it, as retail does. */
    shape = g_scene->shapeTable->entries[nodeSelf->shapeIndex].shape;

    SubVecXZ(&delta1, &ctx->srcPoints[1], &nodeSelf->pos);
    dist = ComputeXZDistance(&delta1.x);
    if (!(dist < shape->radius + threshold)) {
        return 0;
    }

    if (canStepUp != 0 && (nodeSelf->flags & 0x100)) {
        f32 freshOtherY = ctx->srcPoints[1].y;
        f32 overlap = (nodeSelf->pos.y + nodeSelf->extentMax.y) - freshOtherY;

        if (overlap < lbl_8029ED80) {
            ctx->srcPoints[1].y = freshOtherY + overlap;
            SubVec(&ctx->delta0, &ctx->srcPoints[1], &((CollisionNode *) ctx->self)->pos);
            return 0;
        }
    }

    {
        Vec delta2;
        Vec delta3;
        Vec dir;
        Vec projVec;
        Vec perp;
        f32 mag;
        f32 proj;
        f32 perpDist;
        f32 chordHalf;
        f32 radius;
        f32 t;

        SubVec(&delta2, &nodeSelf->pos, &ctx->srcPoints[0]);
        delta2.y = kSegmentIntersectZero;

        dir = ctx->delta0;
        dir.y = kSegmentIntersectZero;
        mag = NormalizeVec3(&dir);

        RejectVec(&perp, &projVec, &delta2, &dir);
        perpDist = ComputeDistance3D(&perp.x);

        SubVec(&delta3, &nodeSelf->pos, &ctx->srcPoints[1]);
        delta3.y = kSegmentIntersectZero;
        proj = DotVec(&delta3, &dir);

        radius = shape->radius + threshold;
        chordHalf = FastSqrt(radius * radius - perpDist * perpDist);
        t = (chordHalf - proj) / mag;

        if (t < ctx->bestFraction) {
            ctx->bestFraction = t;
            ctx->winnerNode = self;
            ScaleVec(&delta1, &delta1, (shape->radius + threshold) / dist);
            ctx->contactPoint.x = nodeSelf->pos.x + delta1.x;
            ctx->contactPoint.y = ctx->srcPoints[1].y;
            ctx->contactPoint.z = nodeSelf->pos.z + delta1.z;
            return 1;
        }
    }

    return 0;
}
