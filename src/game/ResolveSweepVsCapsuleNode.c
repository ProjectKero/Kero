#include <dolphin/types.h>
#include <math.h>
#include "game/CollisionNode.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/ActorManager.h"
#include "game/SweepQueryContext.h"

/* fn_80140E6C's real, canonical body (game/Vec3NormalizeH.c) is declared
 * void - it computes a magnitude into f1 without an explicit C `return`,
 * so its real "result" is a leftover FPU register value read only by
 * callers that treat the call expression as f32 (same leftover-register
 * idiom as this project's other dead-register/leftover-value cases).
 * Kept local (f32-returning) rather than the shared void header, which
 * this call site's own `mag = fn_80140E6C(dir)` genuinely depends on. */
extern f32 fn_80140E6C(void *dir);

extern const f32 kSegmentIntersectZero; /* 0.0f */
extern f32 lbl_8029ED70; /* Y-band padding constant, unconfirmed real value */
extern f32 lbl_8029ED80; /* step-up "overlap must exceed this" threshold, unconfirmed real value */

/* not independently landed - real signature/behavior unconfirmed. Called
 * here as (deltaInOut, shapeEntry): `deltaInOut` is pre-filled with the
 * XZ delta from `self`'s position to `other`'s position (Y left 0.0f) and
 * `shapeEntry` is a `g_actorManager->0x4c[self->0x14]` table entry; the
 * real return value is some distance used against the shape's own radius
 * field (`shapeData->0x1c`). Same "unclear signature" situation already
 * documented for fn_8012C5C4/TestCollisionNodeAabbOverlap in game/QueryCollisionTreeRange.c. */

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
 * @note Match: 44.2% (fuzzy)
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
 * 2. Looks up `self`'s shape entry (`g_actorManager->0x4c[self->
 *    shapeIndex]`, an 8-byte-stride table) and tests the ground-plane
 *    (Y=0) delta from `self` to `other`'s current position against it via
 *    the now-landed game/ComputeDistanceHelpers.c's ComputeXZDistance,
 *    compared directly against the shape's own radius field
 *    (`shapeData->0x1c`) plus `farg0` (`threshold`) at THIS call site -
 *    CORRECTED a real bug found while landing that dependency: an earlier
 *    pass's guess had passed `shapeEntry` as a 2nd argument (as if the
 *    radius gating happened INSIDE the callee); ground-truth disasm of
 *    ComputeXZDistance's own body proves it's a real 1-arg pure length
 *    function (r4 never read) - the radius comparison has always
 *    genuinely happened here, at the call site, not inside the callee.
 * 3. If `arg2` is set and `self`'s flags have bit 0x100 (a "steppable"
 *    flag, matching the same bit tested by other functions in this
 *    cluster), and `other` is close enough to `self`'s top to step onto
 *    it, nudges `other`'s Y up onto the ledge and returns 0 (a "step up
 *    instead of colliding" escape) rather than resolving a real hit.
 * 4. Otherwise, projects the ground-plane delta from `self` to `other`'s
 *    *previous* position onto `other`'s own (normalized, Y-flattened)
 *    facing/velocity direction - `fn_80140E6C` doubles as both the
 *    normalize and, via its documented leftover-register convention (see
 *    game/OpSpawnActorFromDirectionVector.c), the pre-normalize magnitude of that direction -
 *    then measures the perpendicular residual via ComputeDistance3D and solves
 *    the standard swept-circle-vs-point "half-chord" for how far along
 *    that direction the shape's radius is crossed, giving a
 *    time-of-impact fraction. Committed (`other->0xc` updated, `other->
 *    0x8` set to `self`, contact point written to `other->0x154.../
 *    0x15c`) only if it improves the running best value, mirroring
 *    TestSweepVsFacePlaneAndPolygonWithThreshold.c's own accumulator pattern.
 *
 * `self` is now a real `CollisionNode *` (see include/game/CollisionNode.h);
 * `other` is now the shared `SweepQueryContext *` (see
 * include/game/SweepQueryContext.h) for its confirmed fields
 * (winnerNode/bestFraction/srcPoints[0..1]/contactPoint) - `other+0x10`
 * (facing/velocity direction) is kept as a raw `rec` offset cast rather
 * than `ctx->delta0`, since this call site's real usage (a read-only
 * pre-normalized direction input) doesn't match that field's own
 * documented semantic elsewhere in the cluster ("other-self" delta,
 * re-derived every retry) - same struct offset, unconfirmed whether it's
 * really the same logical field or a different scratch use at this
 * particular call site; left unconverted rather than guess. The final
 * contact-point write-back formula is best-effort - see the inline
 * comments at each site. NonMatching: written as plain scalar C
 * (incl. `sqrtf` in place of retail's inline rsqrte+Newton-Raphson
 * refine, same tradeoff as game/Vec3NormalizeH.c's own callers), no
 * byte-match attempted given the inherent paired-single/scalar rewrite
 * gap (ComputeXZDistance/ComputeDistance3D are both now landed but not
 * themselves byte-matched - see their own file's doc comment).
 *
 * Improved 34.7% -> 44.2% fuzzy via 3 confirmed register-tiebreak levers
 * (int register usage is now byte-identical to retail: r28-r31), all
 * verified against ground-truth disasm: (1) `self->pos.x`/`pos.z` are read
 * fresh at every use site instead of cached into locals (3 independent
 * fresh reads each in retail); (2) `self->pos.y`/`rec->0x38` (otherY) are
 * ALSO re-read fresh in the step-up branch rather than reusing the early-
 * cached values from the initial Y-band check; (3) `shapeData` (the
 * pointer) is computed before the `ComputeXZDistance` call as retail does,
 * but the actual radius FIELD READ is deferred until after that call,
 * matching retail's real instruction order exactly (`lwz r31,0x8(r4)`
 * before the `bl`, `lfs f0,0x1c(r31)` after it). The remaining ~200-byte
 * size gap (612 vs retail's 820) is the paired-single-vs-scalar structural
 * difference already documented above, not a register-order residual.
 */
s32 ResolveSweepVsCapsuleNode(void *self, void *other, s32 canStepUp, f32 threshold, f32 yPad) {
    CollisionNode *nodeSelf = (CollisionNode *) self;
    SweepQueryContext *ctx = (SweepQueryContext *) other;
    u8 *rec = (u8 *) other;
    f32 otherY = ctx->srcPoints[1].y;
    f32 selfY = nodeSelf->pos.y;
    f32 delta1[3];
    void *shapeEntry;
    void *shapeData;
    f32 radius;

    if ((lbl_8029ED70 + otherY) > (selfY + nodeSelf->extentMax.y) ||
        (otherY + yPad) < (selfY + nodeSelf->extentMin.y)) {
        return 0;
    }

    /* shapeEntry/shapeData deliberately computed here, BEFORE the
     * ComputeXZDistance call below, but the actual radius VALUE is
     * deliberately read AFTER that call instead - retail keeps only the
     * shapeData POINTER (not yet dereferenced) live across the call
     * (confirmed via disasm: `lwz r31, 0x8(r4)` happens before `bl
     * ComputeXZDistance`, but `lfs f0, 0x1c(r31)` - the actual radius
     * field read - happens after it). */
    shapeEntry = (u8 *) ((u8 *) g_actorManager->shapeTable) +
                 (nodeSelf->shapeIndex * 8);
    shapeData = *(void **) ((u8 *) shapeEntry + 8);

    /* selfX/selfZ deliberately re-read fresh here (not cached) - retail
     * re-loads self->pos.x/pos.z from memory at every use site rather than
     * keeping them live across this function's many calls (confirmed via
     * disasm: 3 independent fresh reads each of self->0x38/self->0x40). */
    delta1[0] = ctx->srcPoints[1].x - nodeSelf->pos.x;
    delta1[1] = kSegmentIntersectZero;
    delta1[2] = ctx->srcPoints[1].z - nodeSelf->pos.z;

    {
        f32 dist = ComputeXZDistance(delta1);

        radius = *(f32 *) ((u8 *) shapeData + 0x1c) + threshold;
        if (dist >= radius) {
            return 0;
        }
    }

    if (canStepUp != 0 && (nodeSelf->flags & 0x100)) {
        /* selfY/otherY deliberately re-read fresh here too (not reusing the
         * earlier locals) - retail re-loads both self->pos.y and rec->0x38
         * again at this exact point (confirmed via disasm), same "always
         * re-read, never cache across this stretch" pattern as selfX/selfZ
         * above. */
        f32 freshOtherY = ctx->srcPoints[1].y;
        f32 overlap = (nodeSelf->pos.y + nodeSelf->extentMax.y) - freshOtherY;

        if (overlap < lbl_8029ED80) {
            ctx->srcPoints[1].y = freshOtherY + overlap;
            return 0;
        }
    }

    {
        f32 delta2[3];
        f32 dir[3];
        f32 mag;
        f32 proj;
        f32 perp[3];
        f32 perpDist;
        f32 chordHalf;
        f32 t;

        delta2[0] = nodeSelf->pos.x - ctx->srcPoints[0].x;
        delta2[1] = kSegmentIntersectZero;
        delta2[2] = nodeSelf->pos.z - ctx->srcPoints[0].z;

        dir[0] = *(f32 *) (rec + 0x10);
        dir[1] = kSegmentIntersectZero;
        dir[2] = *(f32 *) (rec + 0x18);
        mag = fn_80140E6C(dir);

        proj = delta2[0] * dir[0] + delta2[2] * dir[2];
        perp[0] = delta2[0] - dir[0] * proj;
        perp[1] = kSegmentIntersectZero;
        perp[2] = delta2[2] - dir[2] * proj;
        perpDist = ComputeDistance3D(perp);

        chordHalf = sqrtf(radius * radius - perpDist * perpDist);
        t = (chordHalf - proj) / mag;

        if (t < ctx->bestFraction) {
            ctx->bestFraction = t;
            ctx->winnerNode = self;
            ctx->contactPoint.x = nodeSelf->pos.x + delta1[0];
            ctx->contactPoint.y = ctx->srcPoints[1].y;
            ctx->contactPoint.z = nodeSelf->pos.z + delta1[2];
            return 1;
        }
    }

    return 0;
}
