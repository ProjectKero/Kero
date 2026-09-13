#include <dolphin/types.h>
#include "game/CollisionNode.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/TransformPoints.h"
#include "game/ActorManager.h"

extern ActorManager *g_actorManager;
extern f32 lbl_8029ED70; /* Y-band padding constant - see game/ResolveSweepVsCapsuleNode.c/game/ResolveSweepVsQuadFootprint.c */
extern f32 lbl_8029ED78; /* likely -1.0f - real disasm uses it as a sign-flip multiplier making the bottom-cap plane test algebraically symmetric to the top-cap test (see this file's own comment); not independently confirmed */
extern const f32 kSegmentIntersectZero;
extern const f32 kSegmentIntersectOne;
extern const f32 kSegmentIntersectEpsilon;

/**
 * @note Address: 0x800B66E0
 * @note Size: 0x32C
 *
 * Tests a segment (`record`'s own cached `self`/`other` positions,
 * `posA`/`posB` - see game/ResolveActorSweepCollision.c's own doc
 * comment for this shared `record`/`sweep` layout) against `node`'s own
 * capsule shape (a vertical cylinder with 2 flat disk caps at local
 * Y=`extentMax.y` (top) and Y=`extentMin.y` (bottom), radius from the
 * same `g_actorManager->0x4c` shape table lookup used throughout this
 * cluster). Dispatched from game/TestPointVsCollisionNode.c's own
 * type-3 (capsule) case.
 *
 * Builds `node`'s world-to-local matrix (BuildNodeWorldToLocalMtx) and transforms the
 * cached segment endpoints into `record+0xb8`/`record+0xc4` (posA/posB,
 * now in `node`-local space - X/Z distances below are relative to the
 * capsule's own central axis at local X=Z=0).
 *
 * Early-out: rejects immediately if both endpoints sit entirely above
 * the top cap's own padded Y-band (`extentMax.y - lbl_8029ED70`) or
 * entirely below the bottom cap (`extentMin.y`).
 *
 * Two near-identical ray-vs-plane tests follow (real disasm confirms
 * these are algebraically equivalent to a clean closed-form parametric
 * plane intersection, `t = (planeY - posA.y) / segDelta.y`, once
 * `lbl_8029ED78`'s role as a sign-flip constant is accounted for - the
 * paired-single form m2c can't decode was not chased byte-for-byte,
 * only its closed-form result):
 *   - top cap: only attempted if the segment moves downward
 *     (`segDelta.y <= 0`, i.e. can approach the top disk from above).
 *     Computes `t = (extentMax.y - posA.y) / segDelta.y`; if strictly
 *     inside (0,1), computes the hit point `posA + segDelta*t` and
 *     accepts if its local X/Z magnitude is within the capsule's own
 *     `radius + threshold`.
 *   - bottom cap: same idiom, only attempted if `segDelta.y >= 0`
 *     (moving upward), against `extentMin.y`.
 * If neither cap test commits, falls back to a direct "is `posB` itself
 * already inside the capsule" test: `posB`'s full 3D distance from the
 * local origin under `radius + threshold`, AND `posB.y` strictly inside
 * `(extentMin.y, extentMax.y)`.
 *
 * Real struct/field names beyond the confirmed offsets are unconfirmed.
 * NonMatching first pass, written as scalar C rather than retail's real
 * paired-single instruction selection (m2c can't decode it and this
 * function's own control flow/closed-form math needed working out from
 * disasm first) - control flow and the closed-form math for every branch
 * confirmed via full instruction cross-check against ground-truth disasm.
 * Found and fixed a real bug while landing this: game/TestPointVsCollisionNode.c's
 * own local `record` scratch buffer was undersized (0x1c bytes) for what
 * this function actually writes into it (posA/posB at +0xb8..+0xcf) -
 * widened there to fix a genuine stack-buffer overrun.
 *
 * Improved 34.3% -> 43.1% fuzzy (int register usage now byte-identical:
 * only r30/r31, matching retail exactly) via 2 confirmed register-tiebreak
 * levers: (1) `threshold`/`topBand` are read fresh AFTER the
 * BuildNodeWorldToLocalMtx/TransformPoints setup calls, not cached into
 * locals before them (retail reads them at that exact point too - caching
 * earlier forces extra callee-saved registers to survive the calls, which
 * retail's own compiled code never does); (2) `posA`/`posB` are addressed
 * directly as `record`-relative immediate offsets at every use site
 * instead of through separate pointer locals - confirmed via disasm that
 * retail never holds a persistent posA/posB pointer register anywhere in
 * the real compiled function. The remaining gap is the same paired-single-
 * vs-scalar structural difference noted above (target 812 bytes vs our
 * 552 - a real, not just register-order, size difference).
 */
s32 TestSegmentVsCapsuleNode(void *record, void *node) {
    CollisionNode *n = (CollisionNode *) node;
    u8 *rec = (u8 *) record;
    u8 mtx[0x40] __attribute__((aligned(16)));
    f32 threshold;
    f32 topBand;
    f32 radiusPlusThresh;
    f32 segDelta[3];

    BuildNodeWorldToLocalMtx(mtx, node);
    TransformPoints(mtx, rec + 0xb8, rec + 0x28, 2);

    /* threshold/topBand deliberately read fresh here, AFTER the 2 setup
     * calls above (not cached before them), and posA/posB deliberately
     * addressed directly off `rec` at every use rather than through a
     * separate pointer local - retail reads/addresses this way too
     * (confirmed via disasm: no persistent posA/posB pointer register
     * exists anywhere in the real compiled function, every access is a
     * `record`-relative immediate offset). A cached pointer/value local
     * here would force extra callee-saved registers to survive the 2
     * calls above, which retail's own compiled code doesn't do. */
    threshold = *(f32 *) (rec + 4);
    topBand = n->extentMax.y - lbl_8029ED70;

    if (((*(f32 *) (rec + 0xc8) - threshold) > topBand && (*(f32 *) (rec + 0xbc) - threshold) > topBand) ||
        ((*(f32 *) (rec + 0xc8) + threshold) < n->extentMin.y && (*(f32 *) (rec + 0xbc) + threshold) < n->extentMin.y)) {
        return 0;
    }

    {
        u8 *table = (u8 *) g_actorManager->shapeTable;
        u8 *entry = table + n->shapeIndex * 8;
        void *shapeData = *(void **) (entry + 8);
        radiusPlusThresh = *(f32 *) ((u8 *) shapeData + 0x1c) + threshold;
    }

    segDelta[0] = *(f32 *) (rec + 0xc4) - *(f32 *) (rec + 0xb8);
    segDelta[1] = *(f32 *) (rec + 0xc8) - *(f32 *) (rec + 0xbc);
    segDelta[2] = *(f32 *) (rec + 0xcc) - *(f32 *) (rec + 0xc0);

    if (!(segDelta[1] > kSegmentIntersectZero) &&
        !((segDelta[1] < kSegmentIntersectZero ? -segDelta[1] : segDelta[1]) < kSegmentIntersectEpsilon)) {
        f32 t = (n->extentMax.y - *(f32 *) (rec + 0xbc)) / segDelta[1];

        if (t > kSegmentIntersectZero && t < kSegmentIntersectOne) {
            f32 hitX = *(f32 *) (rec + 0xb8) + segDelta[0] * t;
            f32 hitZ = *(f32 *) (rec + 0xc0) + segDelta[2] * t;

            if ((hitX * hitX + hitZ * hitZ) < (radiusPlusThresh * radiusPlusThresh)) {
                return 1;
            }
        }
    }

    if (!(segDelta[1] < kSegmentIntersectZero) &&
        !((segDelta[1] < kSegmentIntersectZero ? -segDelta[1] : segDelta[1]) < kSegmentIntersectEpsilon)) {
        f32 t = (n->extentMin.y - *(f32 *) (rec + 0xbc)) / segDelta[1];

        if (t > kSegmentIntersectZero && t < kSegmentIntersectOne) {
            f32 hitX = *(f32 *) (rec + 0xb8) + segDelta[0] * t;
            f32 hitZ = *(f32 *) (rec + 0xc0) + segDelta[2] * t;

            if ((hitX * hitX + hitZ * hitZ) < (radiusPlusThresh * radiusPlusThresh)) {
                return 1;
            }
        }
    }

    {
        f32 posBx = *(f32 *) (rec + 0xc4);
        f32 posBy = *(f32 *) (rec + 0xc8);
        f32 posBz = *(f32 *) (rec + 0xcc);

        if ((posBx * posBx + posBy * posBy + posBz * posBz) < (radiusPlusThresh * radiusPlusThresh)) {
            if (posBy < n->extentMax.y && posBy > n->extentMin.y) {
                return 1;
            }
        }
    }

    return 0;
}
