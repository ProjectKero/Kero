#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/ClipFocusSegmentToBox.h"
#include "game/ComputeTriangleNormal.h"
#include "game/LerpVec3.h"
#include "game/PsVec.h"

extern const f32 kMtxColumnZero;     /* 0.0f */
extern const f32 kMtxHomogeneousOne; /* 1.0f */

/* The corners of each face of a box as BuildAabbCorners orders them. */
u8 g_boxFaceCorners[6][4] = {
    { 0, 1, 2, 3 }, { 7, 6, 5, 4 }, { 0, 4, 5, 1 }, { 1, 5, 6, 2 }, { 2, 6, 7, 3 }, { 3, 7, 4, 0 },
};

/**
 * @note Address: 0x801282E4
 * @note Size: 0x284
 * @note Match: 97.89% (fuzzy)
 *
 * Tests whether the box with the 8 corners `corners` hides the view's
 * focus node: returns 0 when part of the eye-to-focus segment lies inside
 * the box, -1 otherwise. The box is out when none of its first 6 corners
 * is on the eye side of the focus plane; otherwise the segment is clipped
 * against each face's plane in turn and the box is out as soon as the
 * segment lies wholly outside one. `focusActive` is not read.
 *
 * The second clip, meant to move the segment's start, tests the start's
 * side twice and never runs.
 *
 * NonMatching: register numbering only (retail keeps the corner test's
 * 0.0f in f0 and the corner dot products in f1/f5; this build shifts those
 * floats up a register or two).
 */
s32 ClipFocusSegmentToBox(Vec *corners, s32 focusActive, SceneViewFocus *focus) {
    Vec start;
    Vec end;
    Vec normal;
    s32 i;

    AddVec(&end, &focus->dir, &focus->eye);
    start.x = focus->eye.x;
    start.y = focus->eye.y;
    start.z = focus->eye.z;
    for (i = 0; i < 6; i++) {
        if (focus->plane.d + DotVec(&corners[i], &focus->plane.normal) >= kMtxColumnZero) {
            break;
        }
    }
    if (i >= 6) {
        return -1;
    }

    for (i = 0; i < 6; i++) {
        Vec *p0 = &corners[g_boxFaceCorners[i][0]];
        f32 d;
        f32 startDot;
        f32 endDot;
        BOOL startIn;
        BOOL endIn;
        f32 t;

        ComputeTriangleNormal(&normal, &corners[g_boxFaceCorners[i][2]], &corners[g_boxFaceCorners[i][1]], p0);
        d = -DotVec(&normal, p0);
        startDot = DotVec(&start, &normal);
        startIn = d + startDot >= kMtxColumnZero;
        endDot = DotVec(&end, &normal);
        endIn = d + endDot >= kMtxColumnZero;
        if (!startIn && !endIn) {
            break;
        }
        t = (d + startDot) / (startDot - endDot);
        if (startIn && !endIn) {
            LerpVec3(&end, &start, &end, t);
        }
        if (!startIn && startIn) {
            LerpVec3(&start, &start, &end, kMtxHomogeneousOne - t);
        }
    }
    if (i >= 6) {
        return 0;
    }
    return -1;
}
