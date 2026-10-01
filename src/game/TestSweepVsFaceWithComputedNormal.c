#include <dolphin/types.h>
#include "game/ComputeTriangleNormal.h"
#include "game/PSMathAsm.h"
#include "game/SweepQueryContext.h"
#include "game/fabsf.h"
#include "game/PsVec.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern u8 lbl_8029BDB8[8]; /* per-dominant-axis "other two axes" index table - see game/TestSweepVsFacePlaneAndPolygon.c's own comment */
extern const f32 kSegmentIntersectEpsilon;   /* small positive epsilon, 1e-7f */
extern const f32 kSegmentIntersectZero;   /* 0.0f */
extern const f32 lbl_8029ED68;   /* small positive epsilon, front-face cull threshold */

/* real signature/purpose unconfirmed - not independently landed. Computes a
 * face normal (cross product) from 3 vertex pointers into `outNormal`. */


/**
 * @note Address: 0x800B2AEC
 * @note Size: 0x2CC
 * @note Match: 81.36% (fuzzy)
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
 *
 * RE-VERIFIED (this session): a full instruction-by-instruction trace against
 * ground-truth disasm (tools/elfutil.py, orig/GKREB2/sys/main.dol @
 * 0x800B2AEC-0x800B2DB8) found no logic bugs - every branch condition, field
 * offset, the exact cross-product term order/signs, and the "copy cur to
 * prev before overwriting cur" loop shape (same convention as
 * game/TestSweepVsFacePlaneAndPolygon.c's own documented finding) all match retail exactly.
 * The dot1/dot2/hit math is now hand-transcribed as real Gekko paired-single
 * asm islands (kero_ps_math_asm_blocks convention, matching
 * game/TestSweepVsFacePlaneAndPolygon.c/game/TestSweepVsFacePlaneAndPolygonWithThreshold.c's own use of the same
 * PS_DOT_MADD_SUM0 tail) - each block independently reloads `v0`/`normal`
 * rather than reproducing retail's own cross-block register reuse (retail
 * keeps v0.xy/z and normal.xy/z live in registers across all 3 math blocks;
 * this port re-derives them per block, same tradeoff already accepted at
 * game/TestSweepVsFacePlaneAndPolygonWithThreshold.c's own posA/posB blocks). The axis-selection
 * (ax/ay/az) and point-in-polygon loop remain plain scalar C, confirmed to
 * already match retail's own real scalar-register shape there (retail
 * itself reloads normal.x/y/z as 3 separate scalar `lfs` for this part,
 * not a paired-single read).
 *
 * NonMatching: real logic and control flow confirmed correct via full
 * instruction cross-check against ground-truth disasm. game/ComputeTriangleNormal.c
 * is landed but not yet byte-matched itself, so no byte-match attempted for
 * the call site feeding into this function; the 3 paired-single math blocks
 * are real paired-single now but don't reproduce retail's specific
 * cross-block register-reuse choice (see above) or its 2 dead spill stores
 * per dot block (a real but functionally inert scheduling artifact, not
 * reproduced here) - not chased further given the size of the remaining
 * unclaimed cluster.
 */
s32 TestSweepVsFaceWithComputedNormal(void *a, void *cur, void *arrBase) {
    SweepQueryContext *ctx = (SweepQueryContext *) a;
    u8 *arr = (u8 *) arrBase;
    u16 *c = (u16 *) cur;
    u16 count = c[0];
    u16 *idxArr = c + 1;
    f32 *v0 = (f32 *) (arr + idxArr[0] * 0xc);
    f32 *v1 = (f32 *) (arr + idxArr[1] * 0xc);
    f32 *v2 = (f32 *) (arr + idxArr[2] * 0xc);
    f32 normal[4] __attribute__((aligned(8)));
    f32 *p1 = (f32 *) &ctx->transformedPoints[0];
    f32 *p2 = (f32 *) &ctx->transformedPoints[1];
    f32 dot1, dot2;
    Vec delta;
    f32 hit[4] __attribute__((aligned(8)));
    f32 ax, ay, az;
    s32 axis, axisA, axisB;
    f32 prevX, prevY;
    u16 lastIdx;
    f32 *lastVtx;
    s32 i;

    ComputeTriangleNormal(normal, v0, v1, v2);

    SubVec(&delta, (Vec *) p1, (Vec *) v0);
    dot1 = DotVec(&delta, (Vec *) normal);
    if (dot1 < lbl_8029ED68) {
        return 0;
    }

    SubVec(&delta, (Vec *) p2, (Vec *) v0);
    dot2 = DotVec(&delta, (Vec *) normal);
    if (dot2 > ctx->threshold) {
        return 0;
    }

    ScaleAddVec((Vec *) hit, (Vec *) normal, -dot2, (Vec *) p2);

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

    ScaleVec(&ctx->delta, (Vec *) normal, ctx->threshold - dot2);

    return 1;
}
