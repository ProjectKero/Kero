#include <dolphin/types.h>
#include "game/ComputeTriangleNormal.h"

extern u8 lbl_8029BDB8[8]; /* per-dominant-axis "other two axes" index table - see game/TestSweepVsFacePlaneAndPolygon.c's own comment */
extern const f32 kSegmentIntersectEpsilon;   /* small positive epsilon, 1e-7f */
extern const f32 kSegmentIntersectZero;   /* 0.0f */
extern f32 lbl_8029ED68;   /* small positive epsilon, front-face cull threshold */

/* real signature/purpose unconfirmed - not independently landed. Computes a
 * face normal (cross product) from 3 vertex pointers into `outNormal`. */

/**
 * @note Address: 0x800B2AEC
 * @note Size: 0x2CC
 *
 * Part of the same previously-unclaimed 33-function cluster. Called by
 * game/TestSweepVsSkinnedMeshEntry.c as `TestSweepVsFaceWithComputedNormal(a, cur, arrBase)` per sub-record.
 * `cur` is a face header: u16 vertex count @0, u16 vertex-index array @2
 * into `arrBase`'s 0xc-stride record array - same layout as
 * game/TestSweepVsFacePlaneAndPolygon.c's own `node`/`arrBase`, except here the face normal
 * isn't passed in - it's computed fresh from the face's first 3 listed
 * vertices via the now-landed game/ComputeTriangleNormal.c (a real
 * cross-product-from-3-points + normalize helper).
 *
 * `a` is the same shared struct as game/fn_800B3C44.c/TestSweepVsFacePlaneAndPolygonAlt.c/
 * game/TestSweepVsSkinnedMeshEntry.c (`a->4` = margin/threshold, `a->0xb8`/`a->0xc4` = the
 * 2 points game/TestSweepVsSkinnedMeshEntry.c's own TransformPoints call transformed into it,
 * `a->0xa0` = a "remaining sweep" output vector, same convention as
 * game/TestSweepVsFacePlaneAndPolygon.c's `record->0x10`). Tests `a->0xb8` against the new
 * face plane with a fixed epsilon front-face cull (reject if
 * dot(a->0xb8 - vtx0, normal) < lbl_8029ED68), then `a->0xc4` against
 * `a->4`'s margin (reject if dot(a->0xc4 - vtx0, normal) > margin) - same
 * 2-point plane-band test as game/TestSweepVsFacePlaneAndPolygon.c's dotB/dotA, just against
 * a fixed epsilon instead of a per-record threshold for the first point.
 * Sweeps `a->0xc4` back along the normal onto the plane (`hit`), then runs
 * the identical dominant-axis-drop 2D point-in-polygon test against the
 * face's vertex list as game/TestSweepVsFacePlaneAndPolygon.c/TestSweepVsFacePlaneAndPolygonAlt.c (same axis-table
 * lookup, same cross-product winding test). On full success, writes
 * `normal * (margin - dot2)` to `a->0xa0`/`a->0xa8` and returns 1.
 *
 * Real struct/field names beyond the confirmed offsets are unconfirmed.
 * NonMatching: game/ComputeTriangleNormal.c is now landed but not yet
 * byte-matched itself (see its own doc comment), so no byte-match
 * attempted here either. Real logic and control flow confirmed correct via
 * full instruction cross-check against ground-truth disasm (every branch
 * condition, field offset, and the 3-term paired-single dot-product idiom,
 * same as game/fn_800B27CC.c/TestSweepVsFacePlaneAndPolygon.c's own use of it - verified by
 * hand). This rewrite uses plain scalar C for the dot products/vector math
 * rather than retail's paired-single instruction sequence (same tradeoff
 * as game/TestSweepVsFacePlaneAndPolygon.c/TestPointInsideConvexFaceRegion.c), so it does not attempt byte-for-
 * byte instruction match - not chased further given the size of the
 * remaining unclaimed cluster.
 */
s32 TestSweepVsFaceWithComputedNormal(void *a, void *cur, void *arrBase) {
    u8 *a1 = (u8 *) a;
    u8 *arr = (u8 *) arrBase;
    u16 *c = (u16 *) cur;
    u16 count = c[0];
    u16 *idxArr = c + 1;
    f32 *v0 = (f32 *) (arr + idxArr[0] * 0xc);
    f32 *v1 = (f32 *) (arr + idxArr[1] * 0xc);
    f32 *v2 = (f32 *) (arr + idxArr[2] * 0xc);
    f32 normal[3];
    f32 *p1 = (f32 *) (a1 + 0xb8);
    f32 *p2 = (f32 *) (a1 + 0xc4);
    f32 margin = *(f32 *) (a1 + 4);
    f32 dot1, dot2;
    f32 hit[3];
    f32 ax, ay, az;
    s32 axis, axisA, axisB;
    f32 prevX, prevY;
    u16 lastIdx;
    f32 *lastVtx;
    s32 i;

    ComputeTriangleNormal(normal, v0, v1, v2);

    dot1 = (p1[0] - v0[0]) * normal[0] + (p1[1] - v0[1]) * normal[1] +
           (p1[2] - v0[2]) * normal[2];
    if (dot1 < lbl_8029ED68) {
        return 0;
    }

    dot2 = (p2[0] - v0[0]) * normal[0] + (p2[1] - v0[1]) * normal[1] +
           (p2[2] - v0[2]) * normal[2];
    if (dot2 > margin) {
        return 0;
    }

    hit[0] = p2[0] - dot2 * normal[0];
    hit[1] = p2[1] - dot2 * normal[1];
    hit[2] = p2[2] - dot2 * normal[2];

    ax = (normal[0] < 0.0f) ? -normal[0] : normal[0];
    ay = (normal[1] < 0.0f) ? -normal[1] : normal[1];
    az = (normal[2] < 0.0f) ? -normal[2] : normal[2];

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

    lastIdx = idxArr[count - 1];
    lastVtx = (f32 *) (arr + lastIdx * 0xc);
    prevX = lastVtx[axisB];
    prevY = lastVtx[axisA];

    for (i = 0; i < count; i++) {
        f32 *vtx = (f32 *) (arr + idxArr[i] * 0xc);
        f32 curX = vtx[axisB];
        f32 curY = vtx[axisA];
        f32 cross = (curX - prevX) * (hit[axisA] - prevY) -
                    (curY - prevY) * (hit[axisB] - prevX);

        if (cross > kSegmentIntersectEpsilon) {
            return 0;
        }

        prevX = curX;
        prevY = curY;
    }

    {
        f32 scale = margin - dot2;
        *(f32 *) (a1 + 0xa0) = normal[0] * scale;
        *(f32 *) (a1 + 0xa4) = normal[1] * scale;
        *(f32 *) (a1 + 0xa8) = normal[2] * scale;
    }

    return 1;
}
