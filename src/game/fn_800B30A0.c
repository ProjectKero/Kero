#include <dolphin/types.h>

/* per-dominant-axis "other two axes" index table, real bytes confirmed via
 * disasm of .sdata @ 0x8029BDB8: {2,1}, {0,2}, {1,0}, plus 2 trailing pad
 * bytes (size 0x8, only 6 bytes used). Index [axis][0]/[1] give the two
 * axes to project onto once `axis` (the dominant/largest-magnitude
 * component of the face normal) is dropped - standard technique for a 2D
 * point-in-polygon test on an arbitrarily-oriented 3D face. */
extern u8 lbl_8029BDB8[8];
extern const f32 kSegmentIntersectEpsilon; /* small positive epsilon, 1e-7f */
extern const f32 kSegmentIntersectZero; /* 0.0f */

/**
 * @note Address: 0x800B30A0
 * @note Size: 0x230
 *
 * Called once per face-record by game/fn_800B2F74.c's loop as
 * `fn_800B30A0(record, node, arrBase, cur)`. `record` (built by the
 * caller) carries a threshold at `+4` and two query points: `+0x28`
 * (`posA`, copied from the caller's `b->0x38`) and `+0x34` (`posB`, the
 * caller's running accumulated position `c`). `node` is a per-face
 * header: a u16 vertex count at `+0`, followed by a u16 vertex-index
 * array at `+2` (indices into `arrBase`'s 0xc-stride record array,
 * co-located with fn_800B76C8.c/fn_800B3C44.c's own arrBase). `cur` is
 * that same face's plane normal, stored as a plain 3-float Vec3 at the
 * memory fn_800B2F74.c's caller-side cursor advanced to.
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
 * sweep" vector fn_800B2F74.c's own MaybeAccumulateRecordOutput folds
 * back into the running position) and returns 1.
 *
 * Real struct/field names beyond the confirmed offsets are unconfirmed.
 * NonMatching: real logic and control flow confirmed correct via full
 * instruction cross-check against ground-truth disasm (every branch
 * condition, field offset, and the exact 3-term paired-single dot-
 * product idiom - ps_mul+ps_madd+ps_sum0, same as fn_800B27CC.c's own
 * sibling use of it - all verified by hand). This rewrite uses plain
 * scalar C for the dot products/vector math rather than retail's
 * paired-single instruction sequence (same tradeoff as fn_800B76C8.c),
 * so it does not attempt byte-for-byte instruction match - not chased
 * further given the size of the remaining unclaimed cluster.
 */
s32 fn_800B30A0(void *record, void *node, void *arrBase, void *cur) {
    u8 *rec1 = (u8 *) record;
    u8 *node1 = (u8 *) node;
    u8 *arr = (u8 *) arrBase;
    f32 *normal = (f32 *) cur;
    u16 count = *(u16 *) node1;
    u16 *idxArr = (u16 *) (node1 + 2);
    f32 *vtx0 = (f32 *) (arr + idxArr[0] * 0xc);
    f32 *posA = (f32 *) (rec1 + 0x28);
    f32 *posB = (f32 *) (rec1 + 0x34);
    f32 threshold = *(f32 *) (rec1 + 4);
    f32 dotB, dotA;
    f32 hit[3];
    f32 ax, ay, az;
    s32 axis, axisA, axisB;
    f32 prevX, prevY;
    u16 lastIdx;
    f32 *lastVtx;
    s32 i;

    dotB = (posB[0] - vtx0[0]) * normal[0] + (posB[1] - vtx0[1]) * normal[1] +
           (posB[2] - vtx0[2]) * normal[2];
    if (dotB > threshold) {
        return 0;
    }

    dotA = (posA[0] - vtx0[0]) * normal[0] + (posA[1] - vtx0[1]) * normal[1] +
           (posA[2] - vtx0[2]) * normal[2];
    if (dotA < -threshold) {
        return 0;
    }

    hit[0] = posB[0] - dotB * normal[0];
    hit[1] = posB[1] - dotB * normal[1];
    hit[2] = posB[2] - dotB * normal[2];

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
        f32 scale = threshold - dotB;
        *(f32 *) (rec1 + 0x10) = normal[0] * scale;
        *(f32 *) (rec1 + 0x14) = normal[1] * scale;
        *(f32 *) (rec1 + 0x18) = normal[2] * scale;
    }

    return 1;
}
