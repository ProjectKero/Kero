#include <dolphin/types.h>

/* per-dominant-axis "other two axes" index table - see game/fn_800B30A0.c
 * for the confirmed real bytes/layout, reused identically here. */
extern u8 lbl_8029BDB8[8];
extern const f32 kSegmentIntersectEpsilon; /* small positive epsilon, 1e-7f */
extern const f32 kSegmentIntersectZero; /* 0.0f */

/**
 * @note Address: 0x800B3D4C
 * @note Size: 0x244
 *
 * Called once per face-record by game/fn_800B3C44.c's loop as
 * `fn_800B3D4C(record, header, arrBase, normalPtr)` (fn_800B3C44's own
 * `cur`/`node` cursors, passed in swapped roles compared to
 * fn_800B2F74.c/fn_800B30A0.c's calling convention - here the SECOND
 * argument is the vertex-list header and the FOURTH is the face
 * normal). Otherwise an exact structural twin of game/fn_800B30A0.c:
 * same segment(posA->posB)-vs-face-plane band test (here `record+0xb8`/
 * `record+0xc4` instead of fn_800B30A0's `record+0x28`/`record+0x34` -
 * the two threshold tests are also emitted in the opposite order, not a
 * real difference) followed by the same dominant-axis-drop 2D point-in-
 * polygon test, writing its "remaining sweep" output to `record+0xa0`
 * instead of fn_800B30A0's `record+0x10` (matching fn_800B3C44.c's own
 * delta-output field). See game/fn_800B30A0.c's doc comment for the
 * full algorithm writeup - not repeated here.
 *
 * Real struct/field names beyond the confirmed offsets are unconfirmed.
 * NonMatching: real logic and control flow confirmed correct via full
 * instruction cross-check against ground-truth disasm. Written as plain
 * scalar C rather than retail's paired-single sequence (same tradeoff
 * as fn_800B30A0.c/fn_800B76C8.c), so no byte-match is attempted.
 */
s32 fn_800B3D4C(void *record, void *header, void *arrBase, void *normalPtr) {
    u8 *rec1 = (u8 *) record;
    u8 *hdr1 = (u8 *) header;
    u8 *arr = (u8 *) arrBase;
    f32 *normal = (f32 *) normalPtr;
    u16 count = *(u16 *) hdr1;
    u16 *idxArr = (u16 *) (hdr1 + 2);
    f32 *vtx0 = (f32 *) (arr + idxArr[0] * 0xc);
    f32 *posA = (f32 *) (rec1 + 0xb8);
    f32 *posB = (f32 *) (rec1 + 0xc4);
    f32 threshold = *(f32 *) (rec1 + 4);
    f32 dotA, dotB;
    f32 hit[3];
    f32 ax, ay, az;
    s32 axis, axisA, axisB;
    f32 prevX, prevY;
    u16 lastIdx;
    f32 *lastVtx;
    s32 i;

    dotA = (posA[0] - vtx0[0]) * normal[0] + (posA[1] - vtx0[1]) * normal[1] +
           (posA[2] - vtx0[2]) * normal[2];
    if (dotA < -threshold) {
        return 0;
    }

    dotB = (posB[0] - vtx0[0]) * normal[0] + (posB[1] - vtx0[1]) * normal[1] +
           (posB[2] - vtx0[2]) * normal[2];
    if (dotB > threshold) {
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
        *(f32 *) (rec1 + 0xa0) = normal[0] * scale;
        *(f32 *) (rec1 + 0xa4) = normal[1] * scale;
        *(f32 *) (rec1 + 0xa8) = normal[2] * scale;
    }

    return 1;
}
