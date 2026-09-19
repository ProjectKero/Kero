#include <dolphin/types.h>
#include "game/BuildAabbCorners.h"
#include "game/CollisionNode.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/AlignedMtx44.h"

extern const f32 kSegmentIntersectZero; /* 0.0f */
extern const f32 lbl_8029ED58; /* large negative sentinel, paired with lbl_8029ED5C - unconfirmed real value */
extern const f32 lbl_8029ED5C; /* large positive "no hit yet" sentinel - see game/FindNearestSteppableNodeY.c */

/* module-level scratch (0x40 bytes = 4 rows of 0x10), NOT stack-local -
 * shared/persistent across calls. This function only ever writes each
 * row's trailing "d" scalar (`+0xc/+0x1c/+0x2c/+0x3c`); the first 3
 * floats of row 0 (`lbl_8024FE30[0..2]`, read back below as a plane
 * normal) are never written here, so they must already hold real,
 * presumably-static plane-normal data from elsewhere - unconfirmed. */
extern f32 lbl_8024FE30[16];


/**
 * @note Address: 0x800B5674
 * @note Size: 0x420
 * @note Match: 55.86% (fuzzy)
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
 * 2. Reduces the 8 corners to a min/max box (retail: paired-single
 *    `ps_sel` running-min/max over both lanes at once, seeded from
 *    `lbl_8029ED5C`/`lbl_8029ED58` - confirmed equivalent to a plain
 *    scalar min/max reduction).
 *    Skips the node outright if this box doesn't overlap `outList`'s
 *    own query box (standard 3-axis AABB overlap test).
 * 3. On overlap, copies `segA`/`segB` into local working points and
 *    stashes the box's max-Z/max-X/min-Z/min-X into
 *    `lbl_8024FE30`'s 4 rows (`+0xc/+0x1c/+0x2c/+0x3c`), then runs up
 *    to 4 passes of a plane-vs-segment clip. NOTE, confirmed via full
 *    instruction cross-check (not a translation gap): every pass reads
 *    back only row 0's own (never-written-here) normal and reuses the
 *    SAME live max-Z value as the plane's `d` term - the other 3 just-
 *    stashed d values (max-X/min-Z/min-X) are never read by this
 *    function at all. Preserved faithfully as observed; this may mean
 *    `lbl_8024FE30`'s other 3 rows feed a different, not-yet-identified
 *    consumer, or it's a genuine quirk of retail's own loop - not
 *    independently explained.
 *    Each pass: classifies each working point as inside/outside the
 *    plane (`dot(normal, point) + d + 1.0 >= 0` - the `+1.0` is the
 *    same confirmed homogeneous-w bias documented in game/
 *    Vec3NormalizeH.c). Both outside -> the whole segment is rejected,
 *    exiting immediately without counting this pass. Both inside -> counts
 *    the pass and continues, unmodified. Split -> solves the clip
 *    fraction `t = sideA / (sideA - sideB)` and replaces whichever
 *    point was outside with the lerp toward the other, then counts the
 *    pass and continues. Accepted only if all 4 passes were counted.
 *
 * `node` is now a real `CollisionNode *` (see include/game/CollisionNode.h).
 * NonMatching, improved 54.9% -> 55.9% fuzzy this pass: control flow and
 * per-instruction math for the corner build, min/max reduction, overlap
 * test, and clip loop (including the confirmed-but-unexplained single-
 * plane-only clip behavior and the homogeneous `+1.0` bias) RE-confirmed
 * correct via full instruction cross-check against ground-truth disasm
 * AND independently via m2c (no logic bugs found this pass). Fixed a
 * genuine register-tiebreak gap: `lbl_8029ED5C`/`lbl_8029ED58` are now
 * `extern const` (matching this project's standing pooled-constant
 * convention) - this alone let MWCC hoist both sentinel loads out of the
 * per-node loop into persistent f30/f31 registers, matching retail's
 * real stack frame size (0x1c0) exactly; the earlier non-`const` decls
 * reloaded them from `@sda21` every node, needing 0x20 fewer frame bytes.
 *
 * Explicitly NOT attempted this pass, and NOT a quick win: retail's real
 * code is paired-single (`ps_add`/`ps_sub`/`ps_sel`/`ps_mul`/`ps_madd`/
 * `ps_sum0`) in THREE separate places this function's scalar C only
 * approximates the RESULT of - (1) the no-rotation corner-building
 * branch's min/max+position adds, (2) the 8-corner min/max reduction
 * (a branchless `ps_sel`-based running min/max, compiled as a 2-
 * iteration loop with the compiler's own 4x manual unroll baked in, not
 * this function's own 8-iteration scalar loop shape), and (3) the clip
 * loop's dot-product+bias (`ps_mul`+`ps_madd`+`ps_sum0`, not scalar
 * `fmuls`/`fadds`). Rewritten as plain scalar C (retail's paired-single
 * register math folded into named scalars) - no byte-match attempted.
 * Per this session's 2 confirmed negative results on
 * game/TestVerticalProbeVsCollisionNode.c (a piecemeal single-branch
 * paired-single conversion regressed match% there), a real attempt here
 * would need to convert all 3 sections in ONE complete pass, not one at
 * a time - a substantial follow-up task, not undertaken this session.
 * `BuildNodeLocalToWorldMtx` dependency also not independently landed.
 */
s32 CollectAabbNodesAlongClippedSegment(void *outList, void *listHead, f32 *segA, f32 *segB) {
    u8 *out = (u8 *) outList;
    CollisionNode *node;
    AlignedMtx44 mtx;
    f32 corners[8][3];

    *(void **) out = NULL;

    for (node = (CollisionNode *) listHead; node != NULL; node = node->next) {
        f32 boxMin[3], boxMax[3];
        s32 axis, i;

        BuildNodeLocalToWorldMtx(mtx.m, node);

        if (node->flags & 0x08000000) {
            BuildAabbCorners(corners, (f32 *) &node->extentMin, (f32 *) &node->extentMax, mtx.m);
        } else {
            f32 posX = node->pos.x;
            f32 posY = node->pos.y;
            f32 posZ = node->pos.z;
            f32 minX = node->extentMin.x + posX;
            f32 minY = node->extentMin.y + posY;
            f32 minZ = node->extentMin.z + posZ;
            f32 maxX = node->extentMax.x + posX;
            f32 maxY = node->extentMax.y + posY;
            f32 maxZ = node->extentMax.z + posZ;

            corners[0][0] = minX; corners[0][1] = maxY; corners[0][2] = maxZ;
            corners[1][0] = maxX; corners[1][1] = maxY; corners[1][2] = maxZ;
            corners[2][0] = maxX; corners[2][1] = maxY; corners[2][2] = minZ;
            corners[3][0] = minX; corners[3][1] = maxY; corners[3][2] = minZ;
            corners[4][0] = minX; corners[4][1] = minY; corners[4][2] = maxZ;
            corners[5][0] = maxX; corners[5][1] = minY; corners[5][2] = maxZ;
            corners[6][0] = maxX; corners[6][1] = minY; corners[6][2] = minZ;
            corners[7][0] = minX; corners[7][1] = minY; corners[7][2] = minZ;
        }

        for (axis = 0; axis < 3; axis++) {
            boxMin[axis] = lbl_8029ED5C;
            boxMax[axis] = lbl_8029ED58;
        }
        for (i = 0; i < 8; i++) {
            for (axis = 0; axis < 3; axis++) {
                if (corners[i][axis] < boxMin[axis]) {
                    boxMin[axis] = corners[i][axis];
                }
                if (corners[i][axis] > boxMax[axis]) {
                    boxMax[axis] = corners[i][axis];
                }
            }
        }

        if (!(*(f32 *) (out + 0x1c) < boxMin[0]) && !(*(f32 *) (out + 0x10) > boxMax[0]) &&
            !(*(f32 *) (out + 0x20) < boxMin[1]) && !(*(f32 *) (out + 0x14) > boxMax[1]) &&
            !(*(f32 *) (out + 0x24) < boxMin[2]) && !(*(f32 *) (out + 0x18) > boxMax[2])) {
            f32 pointA[3], pointB[3];
            s32 count = 0;
            s32 pass;

            pointA[0] = segA[0]; pointA[1] = segA[1]; pointA[2] = segA[2];
            pointB[0] = segB[0]; pointB[1] = segB[1]; pointB[2] = segB[2];

            lbl_8024FE30[3] = boxMax[2];  /* +0xc */
            lbl_8024FE30[7] = boxMax[0];  /* +0x1c */
            lbl_8024FE30[11] = boxMin[2]; /* +0x2c */
            lbl_8024FE30[15] = boxMin[0]; /* +0x3c */

            for (pass = 0; pass < 4; pass++) {
                f32 *normal = lbl_8024FE30; /* row 0's normal - see doc comment */
                f32 d = boxMax[2];          /* same live value every pass - see doc comment */
                f32 sideA = normal[0] * pointA[0] + normal[1] * pointA[1] +
                            normal[2] * pointA[2] + d + 1.0f;
                f32 sideB = normal[0] * pointB[0] + normal[1] * pointB[1] +
                            normal[2] * pointB[2] + d + 1.0f;
                s32 insideA = sideA >= kSegmentIntersectZero;
                s32 insideB = sideB >= kSegmentIntersectZero;

                if (!insideA && !insideB) {
                    break;
                }
                if (insideA != insideB) {
                    f32 t = sideA / (sideA - sideB);
                    f32 hitX = pointA[0] + t * (pointB[0] - pointA[0]);
                    f32 hitZ = pointA[2] + t * (pointB[2] - pointA[2]);

                    if (!insideA) {
                        pointA[0] = hitX;
                        pointA[2] = hitZ;
                    } else {
                        pointB[0] = hitX;
                        pointB[2] = hitZ;
                    }
                }
                count++;
            }

            if (count >= 4) {
                node->resultNext = *(CollisionNode **) out;
                *(void **) out = node;
            }
        }
    }

    return *(void **) out != NULL;
}
