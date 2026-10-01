#include <dolphin/types.h>

#include "game/PsVec.h"
#include "game/SweepQueryContext.h"
#include "game/fabsf.h"

/* per-dominant-axis "other two axes" index table - see game/TestSweepVsFacePlaneAndPolygon.c
 * for the confirmed real bytes/layout, reused identically here. */
extern u8 lbl_8029BDB8[8];
extern const f32 kSegmentIntersectEpsilon; /* small positive epsilon, 1e-7f */
extern const f32 kSegmentIntersectZero; /* 0.0f */

typedef struct AxisPair {
    f32 b;
    f32 a;
} AxisPair;

/**
 * @note Address: 0x800B3D4C
 * @note Size: 0x244
 * @note Match: 79.86% (fuzzy)
 *
 * Called once per face-record by game/fn_800B3C44.c's loop as
 * `TestSweepVsFacePlaneAndPolygonAlt(record, header, arrBase, normalPtr)` (fn_800B3C44's own
 * `cur`/`node` cursors, passed in swapped roles compared to
 * AccumulateSweepAgainstFaceRecordList.c/TestSweepVsFacePlaneAndPolygon.c's calling convention - here the SECOND
 * argument is the vertex-list header and the FOURTH is the face
 * normal). Otherwise an exact structural twin of game/TestSweepVsFacePlaneAndPolygon.c:
 * same segment(posA->posB)-vs-face-plane band test (here `record+0xb8`/
 * `record+0xc4` instead of TestSweepVsFacePlaneAndPolygon's `record+0x28`/`record+0x34` -
 * the two threshold tests are also emitted in the opposite order, not a
 * real difference) followed by the same dominant-axis-drop 2D point-in-
 * polygon test, writing its "remaining sweep" output to `record+0xa0`
 * instead of TestSweepVsFacePlaneAndPolygon's `record+0x10` (matching fn_800B3C44.c's own
 * delta-output field). See game/TestSweepVsFacePlaneAndPolygon.c's doc comment for the
 * full algorithm writeup - not repeated here.
 *
 * Real struct/field names beyond the confirmed offsets are unconfirmed.
 *
 * Same body as TestSweepVsFacePlaneAndPolygon, written with the PsVec helpers;
 * the two dot tests run in the other order here (posA against -threshold,
 * then posB against +threshold), and the first vertex is looked up again for
 * the second test, as retail does. NonMatching: the remaining gap is register
 * allocation.
 */
s32 TestSweepVsFacePlaneAndPolygonAlt(void *record, void *node, void *arrBase, void *cur) {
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

    threshold = ctx->threshold;
    SubVec(&delta, &ctx->transformedPoints[0], v0);
    dotA = DotVec(&delta, (Vec *) normal);
    if (dotA < -threshold) {
        return 0;
    }

    SubVec(&delta, &ctx->transformedPoints[1], (Vec *) (arr + idxArr[0] * 0xc));
    dotB = DotVec(&delta, (Vec *) normal);
    if (dotB > ctx->threshold) {
        return 0;
    }

    ScaleAddVec(&hit, (Vec *) normal, -dotB, &ctx->transformedPoints[1]);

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
        ScaleVec(&ctx->delta, (Vec *) normal, ctx->threshold - dotB);
        return 1;
    }
    return 0;
}
