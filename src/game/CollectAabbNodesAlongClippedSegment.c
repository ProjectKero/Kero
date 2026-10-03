#include <dolphin/types.h>
#include "game/BuildAabbCorners.h"
#include "game/CollectAabbNodesAlongClippedSegment.h"
#include "game/Actor.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/AlignedMtx44.h"
#include "game/AccumulateCornerExtents.h"
#include "game/PsVec.h"
#include "game/SharedConstants.h"


/* module-level scratch (0x40 bytes = 4 rows of 0x10), NOT stack-local -
 * shared/persistent across calls. This function only ever writes each
 * row's trailing "d" scalar (`+0xc/+0x1c/+0x2c/+0x3c`); the first 3
 * floats of row 0 (`lbl_8024FE30[0..2]`, read back below as a plane
 * normal) are never written here, so they must already hold real,
 * presumably-static plane-normal data from elsewhere - unconfirmed. */
/* The four side planes of the clip box (x, y, z normal and distance, filled in per box). */
f32 lbl_8024FE30[16] = {
    0.0f, 0.0f, -1.0f, 0.0f,
    -1.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 1.0f, 0.0f,
    1.0f, 0.0f, 0.0f, 0.0f,
};




/**
 * @note Address: 0x800B5674
 * @note Size: 0x420
 * @note Match: 84.49% (fuzzy)
 *
 * Right after game/ResolveActorSweepCollision.c's own driver. Walks a singly-linked list
 * of shape nodes (`arg1`, each via its own `+4` "next" field), and for
 * every node whose world AABB overlaps `outList`'s own query box
 * (`outList->0x10/0x14/0x18` min, `outList->0x1c/0x20/0x24` max) AND
 * whose segment `(segA, segB)` survives a 4-pass Cyrus-Beck-style
 * plane clip, prepends the node onto `outList` (via the node's own,
 * separate `+0x1c` "output next" field - a different field than the
 * `+4` field used to walk the input list). Returns whether `outList`
 * ended up with anything in it.
 *
 * 1. Per node: re-derives its transform (`BuildNodeLocalToWorldMtx`). If flag bit
 *    `0x08000000` is set, builds its 8 world-space AABB corners via
 *    `BuildAabbCorners(node->0x20, node->0x2c, mtx)` (rotation-aware).
 *    Otherwise builds the same 8 corners directly from
 *    `node->0x20.../0x2c...` (min/max) offset by `node->0x38/0x3c/0x40`
 *    (position) with no rotation - confirmed identical corner-ordering
 *    math to game/BuildAabbCorners.c, just inlined without the matrix.
 * 2. Reduces the 8 corners to a min/max box (AccumulateCornerExtents, the
 *    paired-single ps_sel running min/max shared with ResolveNodeAabb), seeded
 *    from `lbl_8029ED5C`/`lbl_8029ED58`. Skips the node outright if this
 *    box doesn't overlap `outList`'s own query box (3-axis AABB overlap).
 * 3. On overlap, copies `segA`/`segB` into local working points and
 *    stashes the box's max-Z/max-X/min-Z/min-X into `lbl_8024FE30`'s 4
 *    rows (`+0xc/+0x1c/+0x2c/+0x3c`), then runs up to 4 passes of a
 *    plane-vs-segment clip. Retail's pass reads only row 0's normal and
 *    reuses the live max-Z value as the plane's `d` term every pass (the
 *    other three stashed values are not read here); this is preserved as
 *    observed. Each pass classifies each working point as inside/outside
 *    the plane (`d + dot(normal, point) >= 0`). Both outside -> the whole
 *    segment is rejected, exiting without counting this pass. Both inside
 *    -> counts the pass. Split -> solves the clip fraction
 *    `t = sideA / (sideA - sideB)`, replaces whichever point was outside
 *    with the lerp toward the other (x and z only), then counts the pass.
 *    Accepted only if all 4 passes were counted.
 *
 * NonMatching: the corner offsets, extents and plane dots use the PsVec
 * helpers; the remaining gap is register allocation and stack slots.
 */
s32 CollectAabbNodesAlongClippedSegment(SweepQuery *outList, Actor *listHead, f32 *segA, f32 *segB) {
    u8 *out = (u8 *) outList;
    Actor *node;
    AlignedMtx44 mtx;
    f32 corners[8][3];

    *(void **) out = NULL;

    for (node = listHead; node != NULL; node = node->next) {
        Vec boxMax;
        Vec boxMin;

        BuildNodeLocalToWorldMtx(mtx.m, node);

        if (node->flags & 0x08000000) {
            BuildAabbCorners(corners, (f32 *) &node->extentMin, (f32 *) &node->extentMax, mtx.m);
        } else {
            Vec lo;
            Vec hi;

            AddVec(&lo, &node->extentMin, &node->pos);
            AddVec(&hi, &node->extentMax, &node->pos);

            corners[0][0] = lo.x; corners[0][1] = hi.y; corners[0][2] = hi.z;
            corners[1][0] = hi.x; corners[1][1] = hi.y; corners[1][2] = hi.z;
            corners[2][0] = hi.x; corners[2][1] = hi.y; corners[2][2] = lo.z;
            corners[3][0] = lo.x; corners[3][1] = hi.y; corners[3][2] = lo.z;
            corners[4][0] = lo.x; corners[4][1] = lo.y; corners[4][2] = hi.z;
            corners[5][0] = hi.x; corners[5][1] = lo.y; corners[5][2] = hi.z;
            corners[6][0] = hi.x; corners[6][1] = lo.y; corners[6][2] = lo.z;
            corners[7][0] = lo.x; corners[7][1] = lo.y; corners[7][2] = lo.z;
        }

        boxMin.x = boxMin.y = boxMin.z = lbl_8029ED5C;
        boxMax.x = boxMax.y = boxMax.z = lbl_8029ED58;
        AccumulateCornerExtents(&corners[0][0], &boxMin.x, &boxMax.x);

        if (!(*(f32 *) (out + 0x1c) < boxMin.x) && !(*(f32 *) (out + 0x10) > boxMax.x) &&
            !(*(f32 *) (out + 0x20) < boxMin.y) && !(*(f32 *) (out + 0x14) > boxMax.y) &&
            !(*(f32 *) (out + 0x24) < boxMin.z) && !(*(f32 *) (out + 0x18) > boxMax.z)) {
            Vec pointA;
            Vec pointB;
            s32 count = 0;
            s32 pass;

            pointA = *(Vec *) segA;
            pointB = *(Vec *) segB;

            lbl_8024FE30[3] = boxMax.z;  /* +0xc */
            lbl_8024FE30[7] = boxMax.x;  /* +0x1c */
            lbl_8024FE30[11] = boxMin.z; /* +0x2c */
            lbl_8024FE30[15] = boxMin.x; /* +0x3c */

            for (pass = 0; pass < 4; pass++) {
                f32 d = boxMax.z;          /* same live value every pass - see doc comment */
                f32 sideA = d + DotVec((Vec *) lbl_8024FE30, &pointA);
                f32 sideB = d + DotVec((Vec *) lbl_8024FE30, &pointB);
                s32 insideA = sideA >= kSegmentIntersectZero;
                s32 insideB = sideB >= kSegmentIntersectZero;

                if (!insideA && !insideB) {
                    break;
                }
                if (insideA != insideB) {
                    f32 t = sideA / (sideA - sideB);
                    f32 hitX = pointA.x + t * (pointB.x - pointA.x);
                    f32 hitZ = pointA.z + t * (pointB.z - pointA.z);

                    if (!insideA) {
                        pointA.x = hitX;
                        pointA.z = hitZ;
                    } else {
                        pointB.x = hitX;
                        pointB.z = hitZ;
                    }
                }
                count++;
            }

            if (count >= 4) {
                node->resultNext = *(Actor **) out;
                *(void **) out = node;
            }
        }
    }

    return *(void **) out != NULL;
}
