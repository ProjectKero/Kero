#include <dolphin/types.h>

extern f32 lbl_8029ED64; /* 0.0f */
extern f32 lbl_8029ED58; /* large negative sentinel, paired with lbl_8029ED5C - unconfirmed real value */
extern f32 lbl_8029ED5C; /* large positive "no hit yet" sentinel - see game/fn_800B504C.c */

/* module-level scratch (0x40 bytes = 4 rows of 0x10), NOT stack-local -
 * shared/persistent across calls. This function only ever writes each
 * row's trailing "d" scalar (`+0xc/+0x1c/+0x2c/+0x3c`); the first 3
 * floats of row 0 (`lbl_8024FE30[0..2]`, read back below as a plane
 * normal) are never written here, so they must already hold real,
 * presumably-static plane-normal data from elsewhere - unconfirmed. */
extern f32 lbl_8024FE30[16];

extern void fn_8012A244(void *outMtx, void *node); /* not independently landed */
extern void BuildAabbCorners(void *dest, f32 *minVec, f32 *maxVec, void *mtx);

/**
 * @note Address: 0x800B5674
 * @note Size: 0x420
 *
 * Right after game/fn_800B5268.c's own driver. Walks a singly-linked list
 * of shape nodes (`arg1`, each via its own `+4` "next" field), and for
 * every node whose world AABB overlaps `outList`'s own query box
 * (`outList->0x10/0x14/0x18` min, `outList->0x1c/0x20/0x24` max) AND
 * whose segment `(segA, segB)` survives a 4-pass Cyrus-Beck-style
 * plane clip, prepends the node onto `outList` (via the node's own,
 * separate `+0x1c` "output next" field - a different field than the
 * `+4` field used to walk the input list). Returns whether `outList`
 * ended up with anything in it.
 *
 * 1. Per node: re-derives its transform (`fn_8012A244`). If flag bit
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
 * Real struct/field names beyond the confirmed offsets are unconfirmed.
 * NonMatching: control flow and per-instruction math for the corner
 * build, min/max reduction, overlap test, and clip loop (including the
 * confirmed-but-unexplained single-plane-only clip behavior and the
 * homogeneous `+1.0` bias) cross-checked against ground-truth disasm.
 * Rewritten as plain scalar C (retail's paired-single register math
 * folded into named scalars) - no byte-match attempted, `fn_8012A244`
 * dependency not independently landed either.
 */
s32 fn_800B5674(void *outList, void *listHead, f32 *segA, f32 *segB) {
    u8 *out = (u8 *) outList;
    u8 *node;
    u8 mtx[0x40] __attribute__((aligned(16)));
    f32 corners[8][3];

    *(void **) out = NULL;

    for (node = (u8 *) listHead; node != NULL; node = *(u8 **) (node + 4)) {
        f32 boxMin[3], boxMax[3];
        s32 axis, i;

        fn_8012A244(mtx, node);

        if (*(u32 *) (node + 0x10) & 0x08000000) {
            BuildAabbCorners(corners, (f32 *) (node + 0x20), (f32 *) (node + 0x2c), mtx);
        } else {
            f32 posX = *(f32 *) (node + 0x38);
            f32 posY = *(f32 *) (node + 0x3c);
            f32 posZ = *(f32 *) (node + 0x40);
            f32 minX = *(f32 *) (node + 0x20) + posX;
            f32 minY = *(f32 *) (node + 0x24) + posY;
            f32 minZ = *(f32 *) (node + 0x28) + posZ;
            f32 maxX = *(f32 *) (node + 0x2c) + posX;
            f32 maxY = *(f32 *) (node + 0x30) + posY;
            f32 maxZ = *(f32 *) (node + 0x34) + posZ;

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
                s32 insideA = sideA >= lbl_8029ED64;
                s32 insideB = sideB >= lbl_8029ED64;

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
                *(void **) (node + 0x1c) = *(void **) out;
                *(void **) out = node;
            }
        }
    }

    return *(void **) out != NULL;
}
