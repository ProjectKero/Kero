#include <dolphin/types.h>

#include "game/PsVec.h"
#include "game/SweepQueryContext.h"
#include "game/fabsf.h"

/* per-dominant-axis "other two axes" index table, real bytes confirmed via
 * disasm of .sdata @ 0x8029BDB8: {2,1}, {0,2}, {1,0}, plus 2 trailing pad
 * bytes (size 0x8, only 6 bytes used). Index [axis][0]/[1] give the two
 * axes to project onto once `axis` (the dominant/largest-magnitude
 * component of the face normal) is dropped - standard technique for a 2D
 * point-in-polygon test on an arbitrarily-oriented 3D face. */
extern u8 lbl_8029BDB8[8];
extern const f32 kSegmentIntersectEpsilon; /* small positive epsilon, 1e-7f */
extern const f32 kSegmentIntersectZero; /* 0.0f */

typedef struct AxisPair {
    f32 b;
    f32 a;
} AxisPair;

/**
 * @note Address: 0x800B30A0
 * @note Size: 0x230
 * @note Match: 82.14% (fuzzy)
 *
 * Called once per face-record by game/AccumulateSweepAgainstFaceRecordList.c's loop as
 * `TestSweepVsFacePlaneAndPolygon(record, node, arrBase, cur)`. `record` (built by the
 * caller) carries a threshold at `+4` and two query points: `+0x28`
 * (`posA`, copied from the caller's `b->0x38`) and `+0x34` (`posB`, the
 * caller's running accumulated position `c`). `node` is a per-face
 * header: a u16 vertex count at `+0`, followed by a u16 vertex-index
 * array at `+2` (indices into `arrBase`'s 0xc-stride record array,
 * co-located with TestPointInsideConvexFaceRegion.c/fn_800B3C44.c's own arrBase). `cur` is
 * that same face's plane normal, stored as a plain 3-float Vec3 at the
 * memory AccumulateSweepAgainstFaceRecordList.c's caller-side cursor advanced to.
 *
 * Tests whether the segment from `posA` to `posB` crosses this face's
 * plane within `threshold` of the face's first listed vertex (dot(posB
 * - vtx0, normal) must not exceed +threshold; dot(posA - vtx0, normal)
 * must not fall below -threshold - a segment/plane-band overlap test),
 * then finds the segment/plane intersection point (`posB` swept back by
 * `dotB` along `normal`) and runs a classic dominant-axis-drop 2D
 * point-in-polygon test against the face's vertex list (cross-product
 * sign test between consecutive vertex-list edges and the intersection
 * point, winding-corrected by the normal's sign along its own dominant
 * axis). Returns 0 immediately on any failing test. On full success,
 * writes `normal * (threshold - dotB)` to `record->0x10` (a "remaining
 * sweep" vector AccumulateSweepAgainstFaceRecordList.c's own AccumulateRecordOutput folds
 * back into the running position) and returns 1.
 *
 * Real struct/field names beyond the confirmed offsets are unconfirmed.
 *
 * Written with the PsVec helpers (SubVec/DotVec/ScaleAddVec/ScaleVec), as
 * retail's inlined paired-single math is: both threshold dots spill their
 * delta to a stack Vec, `hit = posB - dotB * normal` is one ScaleAddVec, and
 * the final store is a ScaleVec into `record->0x10`. The edge loop keeps the
 * previous vertex's projected pair as a struct copied from the current one at
 * the top of each iteration (retail's lwz/stw pair copy). NonMatching: the
 * remaining gap is register allocation.
 */
s32 TestSweepVsFacePlaneAndPolygon(void *record, void *node, void *arrBase, void *cur) {
    SweepQueryContext *ctx = (SweepQueryContext *) record;
    u8 *arr = (u8 *) arrBase;
    u16 *face = (u16 *) node;
    u16 count = face[0];
    u16 *idxArr = face + 1;
    f32 *normal = (f32 *) cur;
    Vec *v0 = (Vec *) (arr + idxArr[0] * 0xc);
    Vec hit;
    Vec delta;
    f32 dotA, dotB, threshold;
    f32 ax, ay, az;
    s32 axis, axisA, axisB;
    AxisPair prev;
    AxisPair cur2;
    s32 inside = 1;
    s32 i;

    SubVec(&delta, &ctx->srcPoints[1], v0);
    dotB = DotVec(&delta, (Vec *) normal);
    threshold = ctx->threshold;
    if (dotB > threshold) {
        return 0;
    }

    SubVec(&delta, &ctx->srcPoints[0], v0);
    dotA = DotVec(&delta, (Vec *) normal);
    if (dotA < -threshold) {
        return 0;
    }

    ScaleAddVec(&hit, (Vec *) normal, -dotB, &ctx->srcPoints[1]);

    ax = fabsf(normal[0]);
    ay = fabsf(normal[1]);
    az = fabsf(normal[2]);

    if (ax > ay) {
        axis = (ax > az) ? 0 : 2;
    } else if (ay > az) {
        axis = 1;
    } else {
        axis = 2;
    }

    if (normal[axis] > kSegmentIntersectZero) {
        axisB = lbl_8029BDB8[axis * 2 + 0];
        axisA = lbl_8029BDB8[axis * 2 + 1];
    } else {
        axisA = lbl_8029BDB8[axis * 2 + 0];
        axisB = lbl_8029BDB8[axis * 2 + 1];
    }

    cur2.b = ((f32 *) (arr + idxArr[count - 1] * 0xc))[axisB];
    cur2.a = ((f32 *) (arr + idxArr[count - 1] * 0xc))[axisA];

    for (i = 0; i < count; i++) {
        f32 *vtx = (f32 *) (arr + idxArr[i] * 0xc);
        f32 curB = vtx[axisB];
        f32 curA = vtx[axisA];
        f32 cross;

        prev = cur2;
        cross = (curB - prev.b) * (((f32 *) &hit)[axisA] - prev.a) -
                (curA - prev.a) * (((f32 *) &hit)[axisB] - prev.b);
        cur2.b = curB;
        cur2.a = curA;

        if (cross > kSegmentIntersectEpsilon) {
            inside = 0;
            break;
        }
    }

    if (inside) {
        ScaleVec(&ctx->delta0, (Vec *) normal, ctx->threshold - dotB);
        return 1;
    }
    return 0;
}
