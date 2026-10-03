#include <dolphin/types.h>
#include "game/BoxPlane.h"
#include "game/SharedConstants.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif
#include <dolphin/mtx.h>
#include "game/TransformPoints.h"
#include "game/TestSweepVsFaceWithComputedNormal.h"
#include "game/BlendVertexSkinningWeights.h"
#include "game/RenderSlotAnim.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/SweepQueryContext.h"
#include "game/AlignedMtx44.h"
#include "game/TestSweepVsSkinnedMeshEntry.h"
#include "game/ComputeTriangleNormal.h"
#include "game/PSMathAsm.h"
#include "game/fabsf.h"
#include "game/PsVec.h"
#include "game/TestSweepVsStaticMeshEntry.h"
#include "game/Actor.h"
#include "game/TestSweepVsFacePlaneAndPolygon.h"
#include "game/Scene.h"
#include "game/AccumulateSweepAgainstFaceRecordList.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/FastSqrt.h"
#include "game/GetShapeTableFaceMeshes.h"
#include "game/PushSweepEndOutOfNode.h"
#include "game/RenderSlotExtraData.h"
#include "game/RotatePoint.h"
#include "game/PushPointOutOfCapsule.h"
#include "game/TestSweepVsFaceMesh.h"
#include "game/CapPlane.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/PlaneOutcode.h"
#include "game/Vec3NormalizeH.h"
#include "game/TestSweepVsFacePlaneAndPolygonAlt.h"
#include "game/TransformPoint.h"
#include "game/ResolveCircleOverlapXZ.h"
#include "game/UnitAxes.h"
#include <math.h>
#include "game/BuildNodeWorldAabbCorners.h"
#include "game/QueryCollisionTreeRange.h"
#include "game/TestSweepVsFacePlaneAndPolygonWithThreshold.h"
#include "game/ResolveSweepVsCapsuleNode.h"
#include "game/ResolveSweepVsQuadFootprint.h"
#include "game/ResolveActorSweepCollision.h"
#include "game/BuildAabbCorners.h"
#include "game/CollectAabbNodesAlongClippedSegment.h"
#include "game/AccumulateCornerExtents.h"
#include "game/SegmentHitsPlane.h"
#include "game/TestPointWithinScaledRadiusOfAabb.h"
#include "game/TestSphereVsOrientedBoxNode.h"
#include "game/TestAabbAgainstFrustum.h"
#include "game/CollectSweepQueryNodes.h"
#include "game/SweepQuery.h"
#include "game/ShapeRecord.h"
#include "game/ClipSegmentAgainstAabbPlanes.h"
#include "game/TestSegmentVsCapsuleNode.h"
#include "game/TestSegmentVsFaceNode.h"
#include "game/fn_800B6FE0.h"
#include "game/FindNodeHitBySweep.h"
#include "game/ResolveNodeAabb.h"

extern const f32 lbl_8029ED58;
extern const f32 lbl_8029ED5C;
extern const f32 kCollisionQueryPad;
extern const f32 kCapBandSlack;
extern const f32 kSweepTwo;
extern const f32 kBottomCapNormalY;
extern const f32 lbl_8029ED80;


extern Vec lbl_80268D40[]; /* skinned-vertex scratch output buffer BlendVertexSkinningWeights
 * fills, real type confirmed via that function's own decompilation -
 * NOT a "shared lookup table" as this file previously guessed before
 * BlendVertexSkinningWeights was decompiled. */


extern u8 lbl_8029BDB8[8]; /* per-dominant-axis "other two axes" index table - see game/TestSweepVsFacePlaneAndPolygon.c's own comment */


extern const f32 lbl_8029ED68;   /* small positive epsilon, front-face cull threshold */


extern Vec lbl_80268D40[]; /* see game/TestSweepVsSkinnedMeshEntry.c's own comment - real
 * type confirmed via game/BlendVertexSkinningWeights.c's own decompilation. */


/* per-dominant-axis "other two axes" index table, real bytes confirmed via
 * disasm of .sdata @ 0x8029BDB8: {2,1}, {0,2}, {1,0}, plus 2 trailing pad
 * bytes (size 0x8, only 6 bytes used). Index [axis][0]/[1] give the two
 * axes to project onto once `axis` (the dominant/largest-magnitude
 * component of the face normal) is dropped - standard technique for a 2D
 * point-in-polygon test on an arbitrarily-oriented 3D face. */
extern u8 lbl_8029BDB8[8];



typedef struct AxisPair {
    f32 b;
    f32 a;
} AxisPair;


/* per-dominant-axis "other two axes" index table - see game/TestSweepVsFacePlaneAndPolygon.c
 * for the confirmed real bytes/layout, reused identically here. */
extern u8 lbl_8029BDB8[8];


extern const f32 kSweepCandidateOffsetScale; /* 1.53f */



extern const f32 lbl_8029ED84; /* extra Y-axis query padding (step-height-ish) */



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


/* the 12 edges of a cube, indexing the 8 transformed corners below */
typedef struct {
    u8 v0, v1;
} EdgeIdx;





/* the 6 quad faces of a cube, same vertex-index convention as lbl_8024FE00 */
typedef struct {
    u8 v0, v1, v2, v3;
} FaceIdx;



BoxPlane g_nodeInsidePlanes[6] = {
    {{1.0f, 0.0f, 0.0f}, 0.0f},
    {{0.0f, 0.0f, -1.0f}, 0.0f},
    {{-1.0f, 0.0f, 0.0f}, 0.0f},
    {{0.0f, 0.0f, 1.0f}, 0.0f},
    {{0.0f, -1.0f, 0.0f}, 0.0f},
    {{0.0f, 1.0f, 0.0f}, 0.0f},
};

EdgeIdx lbl_8024FE00[12] = {
    { 0x00, 0x01 }, { 0x01, 0x02 }, { 0x02, 0x03 }, { 0x03, 0x00 }, { 0x04, 0x05 }, { 0x05, 0x06 }, { 0x06, 0x07 }, { 0x07, 0x04 },
    { 0x00, 0x04 }, { 0x01, 0x05 }, { 0x02, 0x06 }, { 0x03, 0x07 },
};

FaceIdx lbl_8024FE18[6] = {
    { 0x03, 0x02, 0x01, 0x00 }, { 0x04, 0x05, 0x06, 0x07 }, { 0x00, 0x01, 0x05, 0x04 }, { 0x01, 0x02, 0x06, 0x05 },
    { 0x02, 0x03, 0x07, 0x06 }, { 0x03, 0x00, 0x04, 0x07 },
};

/**
 * @note Address: 0x800B27CC
 * @note Size: 0x158
 * @note Match: 94.36% (fuzzy)
 *
 * `a`'s own AABB (max/min at the same +0x20../+0x34 layout as
 * TestAabbAgainstFrustum.c/TestPointInsideConvexFaceRegion.c/MergeAabbTreeRecursive.c) patches g_nodeOutsidePlanes's 6
 * plane distances (opposite sign per axis from TestAabbAgainstFrustum.c's own
 * g_nodeInsidePlanes patches). Then runs a classic Liang-Barsky-style
 * parametric segment-vs-convex-polyhedron clip of the line from `b` to
 * `c` against all 6 planes: for each plane, computes the segment's
 * direction (`c`-`b`) dotted with the plane normal (denominator) and
 * `b`'s own signed distance from the plane (numerator, `dist +
 * dot(b,normal)`); a near-zero denominator (segment parallel to the
 * plane, |denom| < kSegmentIntersectEpsilon) returns 0 immediately if `b` is
 * already outside (numerator > kSegmentIntersectZero); otherwise computes
 * t = -numerator/denom and narrows a running [near,far] parametric
 * interval (seeded from lbl_8029ED58/lbl_8029ED5C), returning 0
 * immediately if any plane would make the interval empty. After all 6
 * planes: returns 1 if near >= kSegmentIntersectZero, else returns whether
 * far < lbl_8029ED5C (the disasm's own real final comparison, re-using
 * the same constant `far` was originally seeded from - not a
 * simplification). Sibling of SegmentHitsPlane.c (same cluster,
 * same paired-single "asm block per sda21 constant" gotcha - see
 * kero_ps_math_asm_blocks memory) but 3D and against a real 6-plane
 * bounding volume rather than a single 2D determinant test.
 *
 * Two hand-transcription gotchas found while landing this, both now
 * documented for reuse: (1) a local scratch buffer passed to `psq_l`/
 * `psq_st` inside an asm block must be a `register f32 *` pointing at a
 * plain (non-register) backing array, NOT a `register f32 arr[]`
 * itself - using the array directly ICEs MWCC's inline assembler
 * (InlineAsmPPC.c:4196); (2) a small-data global's address must get its
 * OWN single-use `register f32 *pXxx = &lbl_X;` right before its one
 * `lfs`/`stfs` (MWCC then folds it into one `R_PPC_EMB_SDA21`-relocated
 * instruction with no separate address-compute - reusing one pointer
 * across multiple sites, or computing a non-small-data array's full
 * address into a plain `register T *` C variable instead of raw
 * `lis/addi @ha/@l` text, both leave a real extra instruction retail
 * doesn't have).
 *
 * NonMatching, tiny residual (338/344 bytes - only 6 real diffs, all
 * relocation-only, no byte-count/length difference): MWCC's inline
 * assembler schedules the two loop-invariant `lbl_8029ED58`/
 * `lbl_8029ED5C` seed loads (`near`/`far`) earlier/later respectively
 * than written, even across separate asm{} blocks (confirmed by
 * splitting each into its own block, which made no difference) - this
 * is NOT the same "hoist across a branch" hazard as
 * SegmentHitsPlane.c (there's no branch between these two loads
 * here) but some other MWCC scheduling heuristic for long-lived
 * register-pinned values; the sibling `kSegmentIntersectEpsilon` seed 2 lines later
 * does NOT get moved, so it isn't a blanket "hoist all loop-invariant
 * sda21 loads" rule either. Every actual comparison, branch, and
 * arithmetic op is byte-identical; only these 2 loads' relative
 * position swapped. Not chased further - real logic and structure are
 * fully confirmed correct via the instruction-level diff. Real
 * struct/field names beyond the confirmed offsets are unconfirmed; no
 * caller found yet. Hand-transcribed directly from disasm (real Gekko
 * paired-single dot-product math m2c can't decode).
 */
s32 ClipSegmentAgainstAabbPlanes(register void *a, register void *b, register void *c) {
    f32 deltaBuf[4] __attribute__((aligned(8)));
    register f32 *delta = deltaBuf;
    register s32 result;

    {
#ifdef __MWERKS__ // clang-format off
        ASM {
            lis      r6, g_nodeOutsidePlanes@ha
            addi     r6, r6, g_nodeOutsidePlanes@l
            li       r0, 6
            psq_l    f2, 0(c), 0, 0
            psq_l    f0, 0(b), 0, 0
            psq_l    f3, 8(c), 1, 0
            ps_sub   f2, f2, f0
            psq_l    f1, 8(b), 1, 0
            lfs      f0, 0x20(a)
            ps_sub   f3, f3, f1
        }
#endif // clang-format on
        {
            register const f32 *pED58 = &lbl_8029ED58;
#ifdef __MWERKS__ // clang-format off
            ASM {
                lfs      f6, 0(pED58)
                stfs     f0, 0xc(r6)
            }
#endif // clang-format on
        }
        {
            register const f32 *pED5C = &lbl_8029ED5C;
#ifdef __MWERKS__ // clang-format off
            ASM {
                lfs      f7, 0(pED5C)
                lfs      f0, 0x34(a)
                psq_st   f2, 0(delta), 0, 0
                fneg     f0, f0
            }
#endif // clang-format on
        }
        {
            register const f32 *pED60 = &kSegmentIntersectEpsilon;
#ifdef __MWERKS__ // clang-format off
            ASM {
                lfs      f2, 0(pED60)
                psq_st   f3, 8(delta), 1, 0
                stfs     f0, 0x1c(r6)
            }
#endif // clang-format on
        }
#ifdef __MWERKS__ // clang-format off
        ASM {
            lfs      f0, 0x2c(a)
            fneg     f0, f0
            stfs     f0, 0x2c(r6)
            lfs      f0, 0x28(a)
            stfs     f0, 0x3c(r6)
            lfs      f0, 0x30(a)
            fneg     f0, f0
            stfs     f0, 0x4c(r6)
            lfs      f0, 0x24(a)
            stfs     f0, 0x5c(r6)
            mtctr    r0
        loop_top:
            psq_l    f4, 0(delta), 0, 0
            psq_l    f1, 0(r6), 0, 0
            psq_l    f5, 0(b), 0, 0
            ps_mul   f4, f4, f1
            psq_l    f3, 8(delta), 1, 0
            psq_l    f0, 8(r6), 1, 0
            ps_mul   f5, f5, f1
            psq_l    f1, 8(b), 1, 0
            ps_madd  f3, f3, f0, f4
            ps_madd  f1, f1, f0, f5
            lfs      f0, 0xc(r6)
            ps_sum0  f4, f3, f4, f4
            ps_sum0  f5, f1, f5, f5
            ps_abs   f1, f4
            fadds    f3, f0, f5
            fcmpo    cr0, f1, f2
            bge      not_parallel
        }
#endif // clang-format on
        {
            register const f32 *pED64a = &kSegmentIntersectZero;
#ifdef __MWERKS__ // clang-format off
            ASM {
                lfs      f0, 0(pED64a)
                fcmpo    cr0, f3, f0
                ble      loop_continue
                li       r3, 0
                mr       result, r3
                b        done
            }
#endif // clang-format on
        }
#ifdef __MWERKS__ // clang-format off
        ASM {
        not_parallel:
            fneg     f1, f3
        }
#endif // clang-format on
        {
            register const f32 *pED64b = &kSegmentIntersectZero;
#ifdef __MWERKS__ // clang-format off
            ASM {
                lfs      f0, 0(pED64b)
                fcmpo    cr0, f4, f0
                fdivs    f0, f1, f4
                bge      denom_nonneg
                fcmpo    cr0, f0, f7
                ble      check_near
                li       r3, 0
                mr       result, r3
                b        done
            check_near:
                fcmpo    cr0, f0, f6
                ble      loop_continue
                fmr      f6, f0
                b        loop_continue
            denom_nonneg:
                fcmpo    cr0, f0, f6
                bge      check_far
                li       r3, 0
                mr       result, r3
                b        done
            check_far:
                fcmpo    cr0, f0, f7
                bge      loop_continue
                fmr      f7, f0
            loop_continue:
                addi     r6, r6, 0x10
                bdnz     loop_top
            }
#endif // clang-format on
        }
        {
            register const f32 *pED64c = &kSegmentIntersectZero;
#ifdef __MWERKS__ // clang-format off
            ASM {
                lfs      f0, 0(pED64c)
                fcmpo    cr0, f6, f0
                cror     2, 1, 2
                bne      check_far_final
                li       r3, 1
                mr       result, r3
                b        done
            }
#endif // clang-format on
        }
        {
            register const f32 *pED5Cb = &lbl_8029ED5C;
#ifdef __MWERKS__ // clang-format off
            ASM {
            check_far_final:
                lfs      f0, 0(pED5Cb)
                fcmpo    cr0, f7, f0
                mfcr     r0
                srwi     r3, r0, 31
                mr       result, r3
            }
#endif // clang-format on
        }
    }
done:
    return result;
}

/* game/TestSweepVsFaceWithComputedNormal.c - tests `a` against the face `cur` describes, using
 * `arrBase`'s 0xc-stride record array for the face's vertex positions. */

/**
 * @note Address: 0x800B2928
 * @note Size: 0x1C4
 * @note Match: 78.5% (fuzzy)
 *
 * Part of the same previously-unclaimed 33-function cluster (see
 * game/SegmentHitsPlane.c). Shares `a`'s struct layout and the
 * BuildNodeWorldToLocalMtx/TransformPoints call pair with game/TestSweepVsFaceMesh.c/TestSweepVsFacePlaneAndPolygonAlt.c
 * (`a->0x4` = a margin/radius float, `a->0x28` = 2 input points transformed
 * by `b`'s orientation into `a->0xb8`/`a->0xc4`), but here `entry` is always
 * caller-resolved (never NULL-looked-up like TestSweepVsFaceMesh.c's own `entryIn`).
 *
 * `entry` is a small header: u16 count @+2, array of u16-count `record`
 * pointers @+4 (4-byte stride). For each record whose `+0xc` flag byte has
 * bit 0 set, `self` = record+0x20 (fields, now confirmed via
 * game/BlendVertexSkinningWeights.c's own decompilation: u16 @0 = skin-point count N,
 * Vec[N] @0x10 = rest-pose local positions, u16 @8 = byte length of the
 * variable-length blend-weight stream that follows the point array -
 * doubling as the nonzero flag selecting which branch below runs). If
 * `self->8` is nonzero, BlendVertexSkinningWeights skins `self`'s N points (weighted
 * multi-bone blend, see that file's own comment) into `lbl_80268D40`
 * (confirmed real type `Vec[]`, NOT a lookup table - this file's own
 * previous guess before BlendVertexSkinningWeights was decompiled) and computes their
 * AABB into a local 6-float buffer (min/max-ish per axis); `arrBase`
 * becomes `lbl_80268D40`'s address, i.e. the just-skinned points. Otherwise
 * `arrBase` = self+0x10 (the raw rest-pose Vec[] itself, used unskinned)
 * and the bounds buffer is left holding whatever BlendVertexSkinningWeights last wrote on
 * an earlier iteration (see note below).
 *
 * The 6-float bounds buffer is then used for an unusual short-circuit
 * overlap test against `a`'s transformed/margin-expanded position - not a
 * clean per-axis AABB test: reject if (x+m < b0), or ((x-m > b3) AND
 * (y+m < b1)), or ((y-m > b4) AND (z+m < b2)), or (z-m > b5). This exact
 * branch shape (skip the next axis' lower-bound check entirely unless the
 * previous axis' upper bound was exceeded) is confirmed via full
 * instruction cross-check against ground-truth disasm, not a plain source
 * cascade our compile reproduces automatically - see residual note.
 *
 * On overlap, walks `self`'s inner record count calling TestSweepVsFaceWithComputedNormal(a, cur,
 * arrBase) per sub-record (cur is a u16-length-prefixed array, same
 * length-prefixed stepping idiom as TestSweepVsFacePlaneAndPolygon.c/TestSweepVsFacePlaneAndPolygonAlt.c), returning
 * 1 on the first hit. Returns 0 if every entry/record/sub-record fails.
 *
 * NonMatching (raw_bytes_match: ~77 real diffs, retail 452 bytes vs our 440):
 * TestSweepVsFaceWithComputedNormal and PoseActorSkeleton are not independently landed (real logic here
 * calls into them as opaque externs only), and BlendVertexSkinningWeights (now landed,
 * see game/BlendVertexSkinningWeights.c) is itself a plain-scalar-C rewrite of dense
 * paired-single SIMD rather than a byte-match, so no byte-match was
 * attempted here either. Control flow and every field offset are fully
 * confirmed correct via full instruction cross-check against ground-truth
 * disasm.
 * Two real residuals even in isolation: (1) retail hoists `entry`'s count
 * field and a raw walking pointer (`entry+4`, +=4 per iteration) once
 * before the loop and keeps them live in r30/r31 for its whole duration,
 * while this compile re-fetches the count from memory every iteration and
 * still uses a `void **` index instead of a pure incrementing walk -
 * tried an explicit `rec++` walk with no effect, a real MWCC register-
 * pressure/loop-shape gap, not chased further given the size of the
 * remaining unclaimed cluster. (2) `a`/`b`/`entry` land in different
 * non-volatile registers than retail (r26/r25/r24 there vs r26/r24/r27
 * here) - a register-numbering tie-break of the same class documented in
 * kero_return_type_register_perturbation, not a logic gap. One real
 * residual even in isolation: ground-truth disasm shows the 6-float bounds
 * buffer read (in the overlap test) is NEVER written on the `self->8 == 0`
 * path - retail relies on it still holding a prior iteration's BlendVertexSkinningWeights
 * output (or, on a first iteration whose first qualifying record takes
 * this path, genuinely uninitialized stack). Reproduced as a plain
 * uninitialized local to match retail's real (likely latent) behavior
 * rather than inventing a fabricated default. A decomp-permuter run
 * (~2800+ iterations, -j 8, GC/2.7 + `-use_lmw_stmw on`) found an
 * improved-but-nonzero score (1575 vs base 2005) without reaching an
 * exact match - a real, not-yet-closed residual, not confirmed
 * unfixable given the run length.
 */
s32 TestSweepVsSkinnedMeshEntry(SweepQueryContext *ctx, Actor *b, ParsedBlobHeader *entry) {
    u8 *e = (u8 *) entry;
    AlignedMtx44 mtx;
    f32 bounds[6];
    void **rec;
    u16 count;
    s32 i;

    BuildNodeWorldToLocalMtx(mtx.m, b);
    TransformPoints(mtx.m, ctx->transformedPoints, ctx->srcPoints, 2);
    PoseActorSkeleton(b, FALSE);

    count = *(u16 *) (e + 2);
    rec = (void **) (e + 4);

    for (i = 0; i < count; i++, rec++) {
        u8 *record = (u8 *) *rec;

        if (*(u8 *) (record + 0xc) & 1) {
            u8 *self = record + 0x20;
            void *arrBase;
            u16 *cur;
            s32 j;

            if (*(u16 *) (self + 8) != 0) {
                arrBase = lbl_80268D40;
                BlendVertexSkinningWeights((SkinnedMeshEntry *) self, bounds, lbl_80268D40);
                cur = (u16 *) (self + *(u16 *) self * 0xc + *(u16 *) (self + 8) + 0x10);
            } else {
                arrBase = self + 0x10;
                cur = (u16 *) (self + *(u16 *) self * 0xc + *(u16 *) (self + 2) * 0xc + 0x10);
            }

            {
                f32 x = ctx->transformedPoints[0].x;
                f32 y = ctx->transformedPoints[0].y;
                f32 z = ctx->transformedPoints[0].z;
                f32 m = ctx->threshold;

                if (!((x + m) < bounds[0]) &&
                    (!((x - m) > bounds[3]) || !((y + m) < bounds[1])) &&
                    (!((y - m) > bounds[4]) || !((z + m) < bounds[2])) &&
                    !((z - m) > bounds[5])) {
                    for (j = 0; j < *(u16 *) (self + 4); j++) {
                        if (TestSweepVsFaceWithComputedNormal(ctx, cur, arrBase) != 0) {
                            return 1;
                        }
                        cur = &cur[cur[0] + 1];
                    }
                }
            }
        }
    }

    return 0;
}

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
 * `a` is the same shared struct as game/TestSweepVsFaceMesh.c/TestSweepVsFacePlaneAndPolygonAlt.c/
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

/**
 * @note Address: 0x800B2DB8
 * @note Size: 0x1BC
 * @note Match: 86.30% (fuzzy)
 *
 * Part of the same previously-unclaimed 33-function cluster. Exact
 * structural twin of game/TestSweepVsSkinnedMeshEntry.c - same `a`/`b`/`entry` signature,
 * same entry array-of-record-pointers iteration, same BlendVertexSkinningWeights-or-
 * direct `arrBase`/bounds resolution - but here the 6-float bounds buffer
 * is used for a plain, clean per-axis AABB overlap test (6 independent
 * reject checks: `x+m < b0`, `x-m > b3`, `y+m < b1`, `y-m > b4`,
 * `z+m < b2`, `z-m > b5`) rather than TestSweepVsSkinnedMeshEntry.c's unusual corner-
 * clipped short-circuit test. Confirms that odd shape in TestSweepVsSkinnedMeshEntry.c is
 * real (not a disasm misread) since this sibling, sharing every other
 * byte-for-byte structural detail, uses the straightforward version.
 *
 * NonMatching (raw_bytes_match: retail 444 bytes vs our 440, 67/118
 * instructions differ): TestSweepVsFaceWithComputedNormal and PoseActorSkeleton are not independently
 * landed, and BlendVertexSkinningWeights (now landed, see game/BlendVertexSkinningWeights.c) is a
 * plain-scalar-C rewrite of dense paired-single SIMD rather than a
 * byte-match, so no byte-match was attempted here either. Real logic and
 * control flow confirmed correct via full instruction cross-check against
 * ground-truth disasm. Same 2 residuals as game/TestSweepVsSkinnedMeshEntry.c: retail
 * hoists a raw walking pointer for `entry`'s record array once before the
 * loop instead of re-deriving it from an index each iteration, and
 * `a`/`b`/`entry` land in different non-volatile registers (r26/r24/r27
 * there vs r26/r25/r24 here) - both register/loop-shape tie-breaks, not
 * logic gaps. Also same residual as game/TestSweepVsSkinnedMeshEntry.c: the 6-float
 * bounds buffer is never written on the `self->8 == 0` path - reproduced
 * as a plain uninitialized local to match retail's real behavior. A
 * decomp-permuter run (~5300 iterations, -j 8, GC/2.7 + `-use_lmw_stmw
 * on`) found an improved-but-nonzero score (1015 vs base 1540) without
 * reaching an exact match - a real, not-yet-closed residual, not
 * confirmed unfixable given the run length.
 */
s32 TestSweepVsStaticMeshEntry(SweepQueryContext *ctx, Actor *b, ParsedBlobHeader *entry) {
    u8 *e = (u8 *) entry;
    AlignedMtx44 mtx;
    f32 bounds[6];
    s32 i;

    BuildNodeWorldToLocalMtx(mtx.m, b);
    TransformPoints(mtx.m, ctx->transformedPoints, ctx->srcPoints, 2);
    PoseActorSkeleton(b, FALSE);

    for (i = 0; i < *(u16 *) (e + 2); i++) {
        u8 *record = ((u8 **) (e + 4))[i];

        if (*(u8 *) (record + 0xc) & 1) {
            u8 *self = record + 0x20;
            void *arrBase;
            u16 *cur;
            s32 j;

            if (*(u16 *) (self + 8) != 0) {
                arrBase = lbl_80268D40;
                BlendVertexSkinningWeights((SkinnedMeshEntry *) self, bounds, lbl_80268D40);
                cur = (u16 *) (self + *(u16 *) self * 0xc + *(u16 *) (self + 8) + 0x10);
            } else {
                arrBase = self + 0x10;
                cur = (u16 *) (self + *(u16 *) self * 0xc + *(u16 *) (self + 2) * 0xc + 0x10);
            }

            {
                f32 x = ctx->transformedPoints[0].x;
                f32 y = ctx->transformedPoints[0].y;
                f32 z = ctx->transformedPoints[0].z;
                f32 m = ctx->threshold;

                if (!((x + m) < bounds[0]) && !((x - m) > bounds[3]) &&
                    !((y + m) < bounds[1]) && !((y - m) > bounds[4]) &&
                    !((z + m) < bounds[2]) && !((z - m) > bounds[5])) {
                    for (j = 0; j < *(u16 *) (self + 4); j++) {
                        if (TestSweepVsFaceWithComputedNormal(ctx, cur, arrBase) != 0) {
                            return 1;
                        }
                        cur = &cur[cur[0] + 1];
                    }
                }
            }
        }
    }

    return 0;
}

/**
 * @note Address: 0x800B2F74
 * @note Size: 0x12C
 * @note Match: 94.44% (fuzzy)
 *
 * Sweeps `actor` from its position to `target` against the faces of
 * `node`'s collision face mesh (ShapeFaceMesh: face normals follow the
 * vertices, and the length-prefixed face index lists follow the normals).
 * Every face TestSweepVsFacePlaneAndPolygon reports hit moves the end
 * point: `hitPosOut` becomes the end plus the face's push, and later faces
 * are tested against that. Returns 1 if any face was hit, else 0.
 */
s32 AccumulateSweepAgainstFaceRecordList(Actor *node, Actor *actor, Vec *target, Vec *hitPosOut, f32 threshold) {
    Scene *mgr = g_scene;
    SweepQueryContext record;
    s32 found = 0;
    s32 i;
    u16 idx, vertexCount, normalCount;
    ShapeRecord *shape;
    Vec *vertices, *normal;
    u16 *face;

    record.self = actor;
    record.threshold = threshold;
    record.srcPoints[0] = actor->pos;
    record.srcPoints[1] = *target;
    record.bestFraction = lbl_8029ED5C;

    idx = node->shapeIndex;
    shape = mgr->shapeTable->entries[idx].shape;
    vertices = shape->faceMesh.vertices;
    vertexCount = shape->faceMesh.vertexCount;
    normalCount = shape->faceMesh.normalCount;
    normal = vertices + vertexCount;
    face = (u16 *) (normal + normalCount);

    for (i = 0; i < shape->faceMesh.faceCount; i++) {
        if (TestSweepVsFacePlaneAndPolygon(&record, face, vertices, &normal->x) != 0) {
            found = 1;
            AddVec(hitPosOut, &record.srcPoints[1], &record.delta0);
            record.srcPoints[1] = *hitPosOut;
        }

        {
            u16 len = *face;
            normal++;
            face += len + 1;
        }
    }

    return found;
}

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
 * co-located with TestPointInsideConvexFaceRegion.c/TestSweepVsFaceMesh.c's own arrBase). `cur` is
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

/* The box kind of node: takes the sweep's points into the node's frame and
 * sets `ctx->delta` to the push out of the box's face nearest the second
 * point, unless that point is more than `ctx->threshold` away from a face. */
static inline BOOL PushPointOutOfBox(SweepQueryContext *ctx, Actor *node) {
    AlignedMtx44 worldToLocal;
    f32 best;
    s32 i;
    BoxPlane *plane;
    s32 nearest;

    BuildNodeWorldToLocalMtx(worldToLocal.m, node);
    TransformPoints(worldToLocal.m, ctx->transformedPoints, ctx->srcPoints, 2);
    plane = g_nodeOutsidePlanes;
    plane[0].dist = node->extentMin.x;
    plane[1].dist = -node->extentMax.z;
    plane[2].dist = -node->extentMax.x;
    plane[3].dist = node->extentMin.z;
    plane[4].dist = -node->extentMax.y;
    plane[5].dist = node->extentMin.y;
    best = lbl_8029ED5C;
    nearest = -1;
    for (i = 0; i < 6; i++, plane++) {
        f32 depth = plane->dist + DotVec(&plane->normal, &ctx->transformedPoints[1]);

        if (depth > ctx->threshold) {
            return FALSE;
        }
        if (fabsf(best) > fabsf(depth)) {
            best = depth;
            nearest = i;
        }
    }
    ScaleVec(&ctx->delta, &g_nodeOutsidePlanes[nearest].normal, ctx->threshold - best);
    return TRUE;
}

/**
 * @note Address: 0x800B32D0
 * @note Size: 0x498
 * @note Match: 99.06% (fuzzy)
 *
 * Whether the point `to`, taken `radius` thick, is inside `node`, and if so
 * moves it out along the way of least depth. `from` is where the sweep that
 * brought `to` here started (only the meshes and the capsule look at it).
 * The depth vector is made by what `node` is: a render slot with skinned
 * mesh records (TestSweepVsSkinnedMeshEntry), a face node or a node with
 * face meshes flagged 0x20 (TestSweepVsFaceMesh, each of them until one is hit), a
 * capsule (PushPointOutOfCapsule), a sphere (pushed straight away from its centre to
 * its shape radius plus `radius`, the one kind that skips the node's frame)
 * or a box. The box takes `to` into its frame and, if it is within `radius`
 * of all six faces (g_nodeOutsidePlanes, patched with the node's extents),
 * pushes it out of the face it is nearest to. The mesh, capsule and box
 * pushes are turned back out of the node's frame before they are added to
 * `to`.
 *
 * NonMatching: float register numbering in the sphere's push and the
 * constants loaded at the top (the earlier retail registers are f2/f0 where
 * this takes f0/f1); the instructions are all there.
 */
BOOL PushSweepEndOutOfNode(Actor *node, Actor *self, Vec *from, Vec *to, f32 radius) {
    Vec offset;
    AlignedMtx44 localToWorld;
    SweepQueryContext ctx;
    s32 hit = 0;
    ShapeRecord *mesh;

    ctx.self = self;
    ctx.threshold = radius;
    ctx.srcPoints[0] = *from;
    ctx.srcPoints[1] = *to;
    ctx.winnerNode = NULL;
    ctx.bestFraction = lbl_8029ED5C;
    ctx.delta0.z = ctx.delta0.y = ctx.delta0.x = kSegmentIntersectZero;
    if (node->treeState == 4 && (((RenderSlotExtraData *) node->extraData)->link->flags & 1)) {
        hit = TestSweepVsSkinnedMeshEntry(&ctx, node, ((RenderSlotExtraData *) node->extraData)->link);
    } else if (node->flags & ACTOR_FLAG_FACE) {
        hit = TestSweepVsFaceMesh(&ctx, node, NULL);
    } else {
        mesh = GetShapeTableFaceMeshes(g_scene->shapeTable, node->shapeIndex);
        if (mesh != NULL) {
            do {
                if (mesh->flags & 0x20) {
                    hit = TestSweepVsFaceMesh(&ctx, node, mesh);
                }
                mesh = mesh->faceMesh.next;
            } while (hit == 0 && mesh != NULL);
        } else {
            switch (node->flags & ACTOR_FLAG_SHAPE_KIND_MASK) {
            case 0:
            case 1:
                hit = PushPointOutOfBox(&ctx, node);
                break;
            case 3:
                hit = PushPointOutOfCapsule(&ctx, node);
                break;
            case 2: {
                f32 reach;
                f32 lenSq;
                BOOL inside;

                SubVec(&offset, &ctx.srcPoints[1], &node->pos);
                reach = g_scene->shapeTable->entries[node->shapeIndex].shape->radius + ctx.threshold;
                lenSq = DotVec(&offset, &offset);
                if (lenSq < reach * reach) {
                    inside = TRUE;
                    ScaleVec(&ctx.delta0, &offset, reach * FastInvSqrt(lenSq) - kSegmentIntersectOne);
                } else {
                    inside = FALSE;
                }
                if (inside) {
                    AddVecInPlace(to, &ctx.delta0);
                    return 1;
                }
                break;
            }
            }
        }
    }
    if (hit != 0) {
        BuildNodeLocalToWorldMtx(localToWorld.m, node);
        RotatePoint(&ctx.delta0, &ctx.delta, localToWorld.m);
        AddVecInPlace(to, &ctx.delta0);
        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x800B3768
 * @note Size: 0x4DC
 * @note Match: 89.70% (fuzzy)
 *
 * The capsule kind of PushSweepEndOutOfNode: a vertical cylinder with flat
 * caps at the node's local extentMax.y and extentMin.y, its radius from the
 * shape table plus the sweep's threshold. Takes the sweep's points into the
 * node's frame (the second is where the sweep ends) and, unless both are
 * clear above or below the caps, sets `ctx->delta` to the push that moves the
 * end out and returns 1:
 *  - a sweep that moves (|delta|^2 over kSegmentIntersectEpsilon) first
 *    looks for where it crosses the top cap's plane heading down and the
 *    bottom cap's heading up; a crossing within the radius pushes along the
 *    cap's normal, kSweepTwo times the end's depth behind the plane;
 *  - otherwise an end that is within the radius of the origin and between
 *    the caps is pushed back along the sweep's heading by its depth in the
 *    radius;
 *  - a sweep that does not move pushes an end so placed straight out from
 *    the axis, to the radius.
 *
 * NonMatching: retail fuses the cap crossing's x*x + z*z into one fmadds
 * (the same residual as TestSegmentVsCapsuleNode), keeps one fewer saved
 * float register and orders the paired-single setup differently around the
 * shape lookup.
 */
s32 PushPointOutOfCapsule(SweepQueryContext *ctx, Actor *node) {
    AlignedMtx44 worldToLocal;
    Vec hit;
    Vec delta;
    Plane plane;
    f32 threshold;
    f32 topBand;
    f32 reach;
    f32 reachSq;
    f32 lenSq;

    BuildNodeWorldToLocalMtx(worldToLocal.m, node);
    TransformPoints(worldToLocal.m, ctx->transformedPoints, ctx->srcPoints, 2);
    threshold = ctx->threshold;
    topBand = node->extentMax.y - kCapBandSlack;
    if (((ctx->transformedPoints[1].y - threshold) > topBand && (ctx->transformedPoints[0].y - threshold) > topBand)
        || ((ctx->transformedPoints[1].y + threshold) < node->extentMin.y
            && (ctx->transformedPoints[0].y + threshold) < node->extentMin.y)) {
        return 0;
    }
    SubVec(&delta, &ctx->transformedPoints[1], &ctx->transformedPoints[0]);
    reach = g_scene->shapeTable->entries[node->shapeIndex].shape->radius + threshold;
    reachSq = reach * reach;
    if (DotVec(&delta, &delta) > kSegmentIntersectEpsilon) {
        MakeCapPlane(&plane, kSegmentIntersectOne, -node->extentMax.y);
        if (CrossesPlane(&plane, &delta, &ctx->transformedPoints[0], &hit) && (hit.x * hit.x + hit.z * hit.z) < reachSq) {
            ScaleVec(&ctx->delta, &plane.normal,
                     kSweepTwo * -(plane.d + DotVec(&plane.normal, &ctx->transformedPoints[1])));
            return 1;
        }
        MakeCapPlane(&plane, kBottomCapNormalY, node->extentMin.y);
        if (CrossesPlane(&plane, &delta, &ctx->transformedPoints[0], &hit) && (hit.x * hit.x + hit.z * hit.z) < reachSq) {
            ScaleVec(&ctx->delta, &plane.normal,
                     kSweepTwo * -(plane.d + DotVec(&plane.normal, &ctx->transformedPoints[1])));
            return 1;
        }
        lenSq = DotVec(&ctx->transformedPoints[1], &ctx->transformedPoints[1]);
        if (lenSq < reachSq && ctx->transformedPoints[1].y <= node->extentMax.y
            && ctx->transformedPoints[1].y >= node->extentMin.y) {
            NormalizeVec3(&delta);
            ScaleVec(&ctx->delta, &delta, -(reach - FastSqrt(lenSq)));
            return 1;
        }
    } else {
        lenSq = DotVec(&ctx->transformedPoints[1], &ctx->transformedPoints[1]);
        if (lenSq < reachSq && ctx->transformedPoints[1].y <= node->extentMax.y
            && ctx->transformedPoints[1].y >= node->extentMin.y) {
            hit.x = ctx->transformedPoints[1].x;
            hit.y = kSegmentIntersectZero;
            hit.z = ctx->transformedPoints[1].z;
            ScaleVec(&ctx->delta, &hit, reach / ComputeDistance3D(&hit.x));
            return 1;
        }
    }
    return 0;
}

/* game/TestSweepVsFacePlaneAndPolygonAlt.c, now decompiled - note its own 2nd/4th params are
 * the face index list and face normal respectively, i.e. `face`/`faceNormal`
 * play SWAPPED roles here versus AccumulateSweepAgainstFaceRecordList.c's call into TestSweepVsFacePlaneAndPolygon. */

/**
 * @note Address: 0x800B3C44
 * @note Size: 0x108
 * @note Match: 100% (fuzzy)
 *
 * Sibling of game/AccumulateSweepAgainstFaceRecordList.c - same walk over
 * a collision face mesh's normals and length-prefixed face index lists,
 * but calls TestSweepVsFacePlaneAndPolygonAlt per face instead of
 * TestSweepVsFacePlaneAndPolygon, and returns as soon as any face matches (no
 * accumulation pass). If `shape` is NULL, uses `b`'s own shape (its
 * `+0x14` u16 indexes g_scene->shapeTable) - otherwise uses it
 * directly, so callers can either pass a resolved shape or let this
 * function resolve one from a record. Builds an orientation matrix from
 * `b` via BuildNodeWorldToLocalMtx, transforms `ctx->srcPoints[2]` into
 * `ctx->transformedPoints[2]` via the confirmed 4-arg TransformPoints,
 * then stores their delta (transformedPoints[1] - transformedPoints[0])
 * into `ctx->delta` - the same real `SweepQueryContext` (see
 * include/game/SweepQueryContext.h) every other consumer in this
 * cluster shares; `a` here is built the same way by an as-yet-
 * unidentified caller. Matching (verified via elfutil.py rawdiff: obj vs
 * src IDENTICAL) - converting the raw offset casts to real
 * `SweepQueryContext*` field access reproduces the exact same bytes,
 * confirmed 2026-09-19, PROVIDED the parameter itself is retyped
 * directly (`SweepQueryContext *ctx`) rather than kept as `void*` with a
 * separate `u8*` alias local - the alias costs a real extra `mr`
 * register copy retail doesn't have (see the register-tiebreak skill's
 * own parameter-vs-local retype lever). Fixed 2026-09-04 from a genuine 36-diff/4-byte-short
 * residual (target 264 bytes, base 260) via two real source-shape
 * changes, not a register-tie-break perturbation: (1) `faceNormal`/`face` are
 * computed from one shared `tmp = vertices + vertexCount` temporary
 * (`faceNormal = tmp; face = tmp + normalCount;`) instead of `face` being
 * computed from `faceNormal` directly - retail keeps the pre-`faceNormal` sum
 * alive in its own register and copies it into `faceNormal`'s register with an extra `mr`,
 * which is exactly the missing instruction/4 bytes; (2) the loop is a
 * `while` with `i++` written as its own statement between `faceNormal++`
 * and `face += ...` (not a `for`'s implicit increment), matching
 * retail's real relative order of those two independent updates.
 * Once the codegen shape matched, the remaining register-permutation
 * diffs (shape/i/face/faceNormal all sharing r26-r30 in a different order)
 * resolved by reordering the local declarations to `faceNormal, face,
 * vertices, i` - MWCC assigns saved registers r26-r31 by first-use scan
 * order over that list, and this ordering happens to reproduce retail's
 * exact assignment (vertices=r28 was already stable across every
 * permutation tried; shape/i/face/faceNormal were not).
 */
s32 TestSweepVsFaceMesh(SweepQueryContext *ctx, Actor *b, ShapeRecord *shape) {
    u8 *b1 = (u8 *) b;
    Vec *faceNormal;
    u16 *face;
    Vec *vertices;
    s32 i;
    AlignedMtx44 mtx;

    if (shape == NULL) {
        ShapeTable *table = g_scene->shapeTable;
        u16 idx = *(u16 *) (b1 + 0x14);
        shape = table->entries[idx].shape;
    }

    BuildNodeWorldToLocalMtx(mtx.m, b1);
    TransformPoints(mtx.m, ctx->transformedPoints, ctx->srcPoints, 2);

    SubVec(&ctx->delta, &ctx->transformedPoints[1], &ctx->transformedPoints[0]);

    vertices = shape->faceMesh.vertices;
    {
        Vec *tmp = vertices + shape->faceMesh.vertexCount;
        faceNormal = tmp;
        face = (u16 *) (tmp + shape->faceMesh.normalCount);
    }

    i = 0;
    while (i < shape->faceMesh.faceCount) {
        u16 len;

        if (TestSweepVsFacePlaneAndPolygonAlt(ctx, face, vertices, faceNormal) != 0) {
            return 1;
        }

        len = *face;
        faceNormal++;
        i++;
        face += len + 1;
    }

    return 0;
}

/**
 * @note Address: 0x800B3D4C
 * @note Size: 0x244
 * @note Match: 79.86% (fuzzy)
 *
 * Called once per face-record by game/TestSweepVsFaceMesh.c's loop as
 * `TestSweepVsFacePlaneAndPolygonAlt(record, header, arrBase, normalPtr)` (TestSweepVsFaceMesh's own
 * `cur`/`node` cursors, passed in swapped roles compared to
 * AccumulateSweepAgainstFaceRecordList.c/TestSweepVsFacePlaneAndPolygon.c's calling convention - here the SECOND
 * argument is the vertex-list header and the FOURTH is the face
 * normal). Otherwise an exact structural twin of game/TestSweepVsFacePlaneAndPolygon.c:
 * same segment(posA->posB)-vs-face-plane band test (here `record+0xb8`/
 * `record+0xc4` instead of TestSweepVsFacePlaneAndPolygon's `record+0x28`/`record+0x34` -
 * the two threshold tests are also emitted in the opposite order, not a
 * real difference) followed by the same dominant-axis-drop 2D point-in-
 * polygon test, writing its "remaining sweep" output to `record+0xa0`
 * instead of TestSweepVsFacePlaneAndPolygon's `record+0x10` (matching TestSweepVsFaceMesh.c's own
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

/* not independently landed - real signature/behavior unconfirmed. Called
 * here a 2nd time right before the final world-space commit, mirroring
 * game/ResolveActorSweepCollision.c's own identical (mtx, node) re-derive-transform call
 * right after a face hit - presumably produces the inverse/reverse
 * transform needed to map the local-space hit point this function solves
 * for back out to world space. */

/**
 * @note Address: 0x800B3F90
 * @note Size: 0x558
 * @note Match: 69.65% (fuzzy)
 *
 * Tests a vertical probe at `pos` against `node` by its shape (the low two
 * flag bits): the probe is a segment from `pos.y + threshold` down to
 * `pos.y - 1`, moved into the node's local space. Boxes (0 and 1) and
 * capsules (3) test the segment against the top plane (CrossesTopPlane);
 * a box then also needs the crossing point inside its top face (a 4-edge
 * cross-product test) and a capsule inside its radius. A sphere (2)
 * solves the segment against the sphere's quadratic. On a hit the contact
 * point in `out` (which also holds the local-space point while it is being
 * tested) is moved back to world space and 1 is returned. `unused` is
 * never read. Sphere hits write `out` unconditionally; the plane cases
 * skip the write when `out` is NULL.
 *
 * NonMatching: retail keeps the delta and the probe start in registers
 * across the plane test and the loop, where the DotVec / ScaleAddVec
 * helpers reload them from the stack, and its frame is larger.
 */
/* Whether the probe segment (`posB` to `posB + delta`, in the node's local
 * space) crosses the node's top plane going down; on a hit stores the
 * crossing point in `out`. Retail has this inlined in both the box and the
 * capsule cases. */
static inline s32 CrossesTopPlane(f32 top, Vec *delta, Vec *posB, f32 *out) {
    Plane plane;
    f32 denom;
    f32 t;

    plane.normal.x = kSegmentIntersectZero;
    plane.normal.y = kSegmentIntersectOne;
    plane.normal.z = kSegmentIntersectZero;
    plane.d = -top;
    denom = DotVec(delta, &plane.normal);
    if (fabsf(denom) < kSegmentIntersectEpsilon) {
        return 0;
    }
    if (denom > kSegmentIntersectZero) {
        return 0;
    }
    t = -(plane.d + DotVec(posB, &plane.normal)) / denom;
    if (t <= kSegmentIntersectZero || t >= kSegmentIntersectOne) {
        return 0;
    }
    if (out != NULL) {
        ScaleAddVec((Vec *) out, delta, t, posB);
    }
    return 1;
}

s32 TestVerticalProbeVsActor(void *node, void *unused, f32 *pos, f32 *out, f32 threshold) {
    Actor *n = (Actor *) node;
    Vec probes[2];
    Vec delta;
    AlignedMtx44 mtx;
    s32 hit = 0;

    probes[0].x = pos[0];
    probes[0].y = pos[1] + threshold;
    probes[0].z = pos[2];
    probes[1].x = pos[0];
    probes[1].y = pos[1] - kSegmentIntersectOne;
    probes[1].z = pos[2];

    BuildNodeWorldToLocalMtx(mtx.m, node);
    TransformPoints(mtx.m, probes, probes, 2);
    SubVec(&delta, &probes[1], &probes[0]);

    switch (n->flags & 3) {
    case 0:
    case 1:
        /* types 0/1: the box's top face, a 4-edge cross-product test */
        if (CrossesTopPlane(n->extentMax.y, &delta, &probes[0], out)) {
            f32 cornerX[4];
            f32 cornerZ[4];
            f32 prevX, prevZ;
            s32 k;
            s32 inside = 1;

            cornerX[0] = n->extentMin.x;
            cornerX[1] = n->extentMax.x;
            cornerX[2] = n->extentMax.x;
            cornerX[3] = n->extentMin.x;
            cornerZ[0] = n->extentMax.z;
            cornerZ[1] = n->extentMax.z;
            cornerZ[2] = n->extentMin.z;
            cornerZ[3] = n->extentMin.z;
            prevX = cornerX[3];
            prevZ = cornerZ[3];
            for (k = 0; k < 4; k++) {
                f32 edgeX = cornerX[k] - prevX;
                f32 edgeZ = cornerZ[k] - prevZ;
                f32 cross = edgeX * (out[2] - prevZ) - edgeZ * (out[0] - prevX);

                if (cross >= kSegmentIntersectZero) {
                    inside = 0;
                    break;
                }
                prevX = cornerX[k];
                prevZ = cornerZ[k];
            }
            hit = inside;
        }
        break;
    case 3:
        if (CrossesTopPlane(n->extentMax.y, &delta, &probes[0], out)) {
            ShapeRecord *shape = g_scene->shapeTable->entries[n->shapeIndex].shape;
            f32 radius = shape->radius;

            hit = (out[0] * out[0] + out[2] * out[2]) < (radius * radius);
        }
        break;
    case 2: {
        Vec center;
        Vec toCenter;
        ShapeRecord *shape;
        f32 radius, lenSq, dot, distSq, disc;

        MidpointVec(&center, &n->extentMin, &n->extentMax);
        AddVecInPlace(&center, &n->pos);
        SubVec(&toCenter, &center, &probes[0]);
        shape = g_scene->shapeTable->entries[n->shapeIndex].shape;
        radius = shape->radius;
        lenSq = DotVec(&delta, &delta);
        dot = DotVec(&toCenter, &delta);
        distSq = DotVec(&toCenter, &toCenter);
        disc = lenSq * (radius * radius) - (lenSq * distSq - dot * dot);
        if (disc >= kSegmentIntersectZero) {
            f32 t = (dot - FastSqrt(disc)) / lenSq;

            if (t < kSegmentIntersectOne) {
                ScaleAddVec((Vec *) out, &delta, t, &probes[0]);
                hit = 1;
            }
        }
        break;
    }
    }

    if (hit) {
        BuildNodeLocalToWorldMtx(mtx.m, node);
        TransformPoint(out, out, mtx.m);
        return 1;
    }

    return 0;
}

 /* still undecompiled: 3D distance sqrt(x^2+y^2+z^2) via rsqrte+Newton-Raphson refine, then *lenSq to recover sqrt */

/* delta = a - b (paired-single, x/y then z/pad - same idiom as
 * ComputeVec4Delta in game/fn_80025F50.c). Caller passes a
 * pre-offset pointer for `b` so both reads line up at +0/+8. */
static void ComputeDeltaXZ(register f32 *dst, register void *a, register void *b) {
#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l    f3, 0(a), 0, 0
        psq_l    f0, 0(b), 0, 0
        psq_l    f2, 8(a), 1, 0
        ps_sub   f3, f3, f0
        psq_l    f1, 8(b), 1, 0
        ps_sub   f2, f2, f1
        psq_st   f3, 0(dst), 0, 0
        psq_st   f2, 8(dst), 1, 0
    }
#endif // clang-format on
}

/* point.xz = candXZ + delta.xz * scale (point.y left untouched) */
static void ApplyPushXZ(register void *point, register void *delta, register f32 scale, register void *candXZ) {
    register f32 py;
#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l    f3, 0(delta), 0, 0
        psq_l    f1, 0(candXZ), 0, 0
        psq_l    f2, 8(delta), 1, 0
        psq_l    f0, 8(candXZ), 1, 0
        lfs      py, 4(point)
        ps_madds0 f3, f3, scale, f1
        ps_madds0 f2, f2, scale, f0
        psq_st   f3, 0(point), 0, 0
        psq_st   f2, 8(point), 1, 0
        stfs     py, 4(point)
    }
#endif // clang-format on
}

/**
 * @note Address: 0x800B44E8
 * @note Size: 0x138
 * @note Match: 98.33% (fuzzy)
 *
 * For each of `count` candidates in `array` (skipping NULL entries, `self`,
 * and any candidate whose own `+0x10` flags word HAS bit 0x20000000 set),
 * tests whether `point`'s Y falls within a band around candidate->0x3c
 * (from candidate->0x3c up to candidate->0x3c + candidate->0x74->0x128),
 * and whether the XZ-plane distance between `point` and candidate (fields
 * at +0x38/+0x40) is less than `candidate->0x74->0x80 + x` - if both
 * hold, pushes `point` away from the candidate along the XZ delta,
 * scaled by the overlap ratio (classic "resolve circle overlap" collision
 * response). Ground-plane only (Y forced to kSegmentIntersectZero/0.0f before the
 * distance call - ComputeDistance3D is a generic 3D-distance helper, every
 * caller in this cluster zeroes Y to get an XZ-only result, matching
 * SegmentHitsPlane/TestPointWithinScaledRadiusOfAabb/TestAabbAgainstFrustum's own ground-plane
 * convention). `x`/`y` are per-call tuning values (push-radius grow and
 * Y-band grow respectively). Void - no return value in the real disasm.
 * Real struct/field names beyond the confirmed offsets are unconfirmed.
 * NonMatching, 17/312 bytes: real logic and control flow fully match
 * (confirmed via full instruction diff, including branch shapes for
 * every comparison) - the sole residual is `x`/`y` landing in f29/f30
 * instead of retail's f30/f31 (a non-volatile FP register-numbering
 * tie-break, same class as SegmentHitsPlane's/TestAabbAgainstFrustum's own
 * documented cases; declaration-order swaps that fixed those didn't move
 * this one). Re-confirmed via a real decomp-permuter run (base score 3155,
 * 10,285 iterations, -j 20, genetic mode - the earlier "tooling snag" no
 * longer applies now that permuter_new.py auto-wraps this file's asm{}
 * blocks): the ONLY score improvement found (2725, discovered 7 times
 * independently) is a broken candidate that deletes `lo = *(f32*)(cand+0x3c);`
 * and inlines the read into the `if` condition, leaving the later
 * `hi = lo + ...` read an uninitialized `lo` - confirmed broken by
 * inspection, not landed. The real gap is a 3-way cyclic rotation among
 * x/y/pushFactor's non-volatile FPR assignment (retail: x=f30, y=f31,
 * pushFactor=f29; ours: x=f29, y=f30, pushFactor=f31) - a coordinated
 * multi-site register reassignment that random/genetic single-statement
 * mutation can't reach; a genuine plateau, not a tooling gap.
 */
void ResolveCircleOverlapXZ(s32 count, void *array, f32 x, f32 y, void *self, void *point) {
    void **arr = (void **) array;
    u8 *pt = (u8 *) point;
    s32 i;

    for (i = 0; i < count; i++) {
        u8 *cand = (u8 *) arr[i];
        u8 *nested;
        f32 pushFactor;
        f32 delta[3] __attribute__((aligned(8)));
        f32 dist;
        f32 py, lo, hi, combined;

        if (cand == NULL) {
            continue;
        }
        if (cand == (u8 *) self) {
            continue;
        }
        if ((*(u32 *) (cand + 0x10) & 0x20000000) != 0) {
            continue;
        }

        py = *(f32 *) (pt + 4);
        lo = *(f32 *) (cand + 0x3c);
        nested = *(u8 **) (cand + 0x74);
        if (py + y > lo) {
            hi = lo + *(f32 *) (nested + 0x128);
            if (py < hi) {
                ComputeDeltaXZ(delta, pt, cand + 0x38);
                delta[1] = kSegmentIntersectZero;

                dist = ComputeDistance3D(delta);

                combined = *(f32 *) (nested + 0x80) + x;
                if (dist < combined) {
                    pushFactor = combined / dist;

                    ApplyPushXZ(pt, delta, pushFactor, cand + 0x38);
                }
            }
        }
    }
}

/* Shared 3x3-identity-style axis table, also used elsewhere (e.g.
 * game/ActorEventHandlerCluster_80028B24.c) for axis-angle rotation as
 * {Xaxis, Yaxis, Zaxis} = {1,0,0},{0,1,0},{0,0,1}. Confirmed via direct
 * byte read of orig/GKREB2/sys/main.dol @ 0x80166450:
 * 3f800000 00000000 00000000 | 00000000 3f800000 00000000 | 00000000 00000000 3f800000. */

/**
 * @note Address: 0x800B4620
 * @note Size: 0x3E4
 * @note Match: 65.90% (fuzzy)
 *
 * Sweep(posA->posB)-vs-face-plane-and-polygon test, same family as
 * game/TestSweepVsFacePlaneAndPolygon.c/game/TestSweepVsFacePlaneAndPolygonAlt.c (record+0xb8/+0xc4 posA/posB,
 * dominant-axis-drop point-in-polygon test against the face's vertex list
 * via `header`/`arrBase`), but with real differences confirmed via full
 * instruction cross-check against ground-truth disasm:
 *
 * - The plane-band "thickness" is a genuine 5th (float, passed in f1)
 *   parameter `threshold` instead of a record field. The posA side is
 *   tested against a fixed 0.0f (not -threshold): `dot(posA-vtx0, normal)
 *   < 0` rejects outright. Only the posB side is tested against
 *   `threshold`.
 * - The point-in-polygon edge test's cross-product tolerance escape uses
 *   `threshold` itself - an exact `cross^2 < threshold^2 * edgeLenSq`
 *   perpendicular-distance-vs-radius test (no sqrt needed) - instead of
 *   TestSweepVsFacePlaneAndPolygonAlt's fixed tiny epsilon: a genuine swept-circle-of-radius-
 *   `threshold` vs polygon-edge test. Retail only attempts this escape for
 *   edges where the world-Y-ish projected axis (whichever of axisA/axisB
 *   equals index 1) is also the edge's dominant delta component; this
 *   falls out naturally here too since axisA/axisB can never both be 1
 *   (they're the two axes NOT dropped, so if the dropped `axis` is 1
 *   neither can match and the escape is correctly never taken).
 *
 * CORRECTED FINDING (this file's own earlier analysis pass was wrong
 * about this): retail's real posB-side plane-distance test is genuinely a
 * DUAL-CANDIDATE check, not a same-value-twice redundancy. It evaluates
 * `dot(posB - vtx0, normal)` twice - once "plain", and once with
 * `g_unitAxes[1]` (the shared axis table's Y-axis unit vector, `{0,1,0}`
 * - NOT the `{0,0,0}` this file previously claimed; re-verified via a
 * direct byte read of the real retail DOL, see the table's own comment
 * above) scaled by 1.53 added to the position before
 * dotting. The two results are compared against `threshold` independently
 * (a 2-bit pass/fail mask, not an AND/OR of one shared condition), and
 * BOTH candidates that pass get their own full run through the
 * point-in-polygon edge loop below (using a per-candidate position -
 * `posB` for the plain candidate, `posB + {0, 1.53f,
 * 0}` for the 2nd - substituted everywhere the loop reads `posB[axisA]`/
 * `posB[axisB]`), independently clearing that candidate's mask bit on the
 * first edge it fails (not aborting the whole function). If the function
 * still has zero surviving candidates after both runs, it returns 0; if
 * exactly one survives, its own dot value is used for the final
 * time-of-impact fraction; if BOTH survive, retail picks whichever of the
 * two dot values is SMALLER (the earlier/more conservative time-of-impact)
 * before computing the final fraction and output. This is a real,
 * observable second collision candidate (effectively testing whether the
 * segment's impact point, if considered ~1.53 units "higher" along the
 * face's own Y-axis-table entry, would also register a valid hit) that
 * this port previously dropped entirely - a genuine gameplay-affecting
 * bug, not a redundant no-op. The dot-product math for the 2nd candidate
 * also carries one more confirmed real quirk: retail's compiled
 * paired-single code additionally leaks a stray `+1.53f`
 * constant into the 2nd dot value (traced instruction-by-instruction: the
 * corner-offset vector's own homogeneous-w=1.0 SIMD load filler, normally
 * cancelled out when subtracting two matching position deltas, has no
 * partner subtraction to cancel against here, so it survives into the
 * final `ps_madd`+`ps_sum0` fold unchanged) - so the real 2nd dot is
 * `dot(posB + {0,scale,0} - vtx0, normal) + scale`, not the "textbook"
 * corner-offset dot a naive reading of the macro would produce. Confirmed
 * via 2 independent re-derivations of the same real instruction sequence.
 *
 * - On success, computes a time-of-impact fraction
 *   `t = (dotA - threshold) / (dotA - dotB)` (using whichever candidate's
 *   dot value survived/was selected above) and only commits it if it
 *   improves (`<`) a running best-so-far value kept in `record->0xc`
 *   (continuous-sweep "earliest hit" accumulator, presumably initialized
 *   by the caller before a batch of these calls) - unlike TestSweepVsFacePlaneAndPolygonAlt,
 *   which writes its output unconditionally. The output vector at
 *   `record->0xa0/0xa4/0xa8` is `normal * (threshold - dotB)` with the Y
 *   component forced to 0.0f (same ground-plane-only convention as
 *   ResolveCircleOverlapXZ.c/SegmentHitsPlane.c).
 *
 * Real struct/field names beyond the confirmed offsets are unconfirmed.
 *
 * UPDATED: full disasm of this function's own real dotA computation
 * (tools/elfutil.py disasm_dol against orig/GKREB2/sys/main.dol,
 * 0x800B4620-0x800B4738) confirms it's genuine Gekko paired-single -
 * `{posA.x,posA.y}`/`{vtx0.x,vtx0.y}` each loaded as one `psq_l` pair, the
 * z component loaded separately via a single-element `psq_l ..., 1, 0`
 * (which fills ps1 with 1.0 - the same "homogeneous w=1.0" convention as
 * game/TestVerticalProbeVsActor.c's own confirmed bias terms), the
 * whole {x,y} and {z,1.0} pairs subtracted via 2 `ps_sub`, then dotted
 * with `normal` via `ps_mul`+`ps_madd`+`ps_sum0` (the same fold idiom as
 * game/SegmentHitsPlane.c/game/TestSphereVsOrientedBoxNode.c's own dot
 * asm islands) - the 1.0 fillers cancel out in the `ps_sub` step (both
 * operands of each z-subtraction carry the identical filler), so no bias
 * survives into the final dot. The "plain" dotB candidate is identical in
 * shape (also hand-transcribed as an asm island below). The 2nd ("corner")
 * candidate's math is scalar C here instead of asm, both because it's a
 * genuinely different (non-shared) instruction sequence per-candidate (see
 * the dual-candidate finding above) and because its own quirk (the leaked
 * `+1.53f` constant) is far clearer written out
 * explicitly than hand-transcribed as another bespoke asm island.
 *
 * NonMatching: real logic and control flow confirmed correct via full
 * instruction cross-check against ground-truth disasm, including the
 * real dual-candidate posB-side test this port previously omitted
 * entirely. dotA/dotB-plain's own delta+dot-product math is real
 * paired-single (verified via tools/elfutil.py raw_bytes_match against
 * the asm islands' own instruction shape); the remaining gap is
 * ordinary register-allocation/scheduling noise plus the 2nd candidate's
 * own scalar (not paired-single) computation shape - not chased to a
 * byte match given the scale of the rewrite already involved in finding
 * and fixing the real logic bug.
 */
s32 TestSweepVsFacePlaneAndPolygonWithThreshold(void *record, void *arrBase, void *header, f32 *normal, f32 threshold) {
    u8 *rec = (u8 *) record;
    u8 *arr = (u8 *) arrBase;
    u16 *hdr = (u16 *) header;
    u16 count = hdr[0];
    u16 *idxArr = hdr + 1;
    f32 *vtx0 = (f32 *) (arr + idxArr[0] * 0xc);
    f32 *posA = (f32 *) (rec + 0xb8);
    f32 *posB = (f32 *) (rec + 0xc4);
    f32 dotA, dotB;
    f32 dots[2];
    Vec deltaA;
    Vec deltaB;
    Vec deltaC;
    f32 ax, ay, az;
    s32 axis, axisA, axisB;
    u16 lastIdx;
    f32 *lastVtx;
    s32 mask;
    s32 i;
    f32 t;
    Vec candPos[2];

    SubVec(&deltaA, (Vec *) posA, (Vec *) vtx0);
    dotA = DotVec(&deltaA, (Vec *) normal);
    if (dotA < kSegmentIntersectZero) {
        return 0;
    }

    /* Candidate 0: plain posB. Candidate 1: posB raised along
     * g_unitAxes[1] (the shared axis table's Y-axis unit vector) by
     * kSweepCandidateOffsetScale; its dot also carries that scale as the
     * homogeneous w lane of the offset (see the doc comment above). */
    SubVec(&deltaB, (Vec *) posB, (Vec *) vtx0);
    dots[0] = DotVec(&deltaB, (Vec *) normal);
    ScaleAddVec(&deltaC, &g_unitAxes[1], kSweepCandidateOffsetScale, &deltaB);
    dots[1] = DotVecBias(&deltaC, (Vec *) normal, kSweepCandidateOffsetScale);

    mask = (dots[0] < threshold) | ((dots[1] < threshold) << 1);
    if (mask == 0) {
        return 0;
    }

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

    candPos[0] = *(Vec *) posB;
    ScaleAddVec(&candPos[1], &g_unitAxes[1], kSweepCandidateOffsetScale, &candPos[0]);

    for (i = 0; i < 2; i++) {
        f32 lastB, lastA;
        s32 j;

        if (!(mask & (1 << i))) {
            continue;
        }

        lastB = lastVtx[axisB];
        lastA = lastVtx[axisA];

        for (j = 0; j < count; j++) {
            f32 *vtx = (f32 *) (arr + idxArr[j] * 0xc);
            f32 curB = vtx[axisB];
            f32 curA = vtx[axisA];
            f32 edgeB = curB - lastB;
            f32 edgeA = curA - lastA;
            f32 cross = edgeB * (((f32 *) &candPos[i])[axisA] - lastA) + edgeA * -(((f32 *) &candPos[i])[axisB] - lastB);

            if (cross > kSegmentIntersectZero) {
                s32 ok = 0;

                if (axisB == 1 || axisA == 1) {
                    f32 aEdgeB = fabsf(edgeB);
                    f32 aEdgeA = fabsf(edgeA);
                    s32 aligned = (axisB == 1) ? (aEdgeB > aEdgeA) : (aEdgeA > aEdgeB);

                    if (aligned) {
                        ok = (cross * cross) < (threshold * threshold * (edgeB * edgeB + edgeA * edgeA));
                    }
                }

                if (!ok) {
                    mask &= ~(1 << i);
                    break;
                }
            }

            lastB = curB;
            lastA = curA;
        }
    }

    if (mask == 0) {
        return 0;
    }

    if (mask == 3) {
        mask = (dots[0] < dots[1]) ? 0 : 1;
    } else {
        mask = mask - 1;
    }
    dotB = dots[mask];

    t = (dotA - threshold) / (dotA - dotB);
    if (t < *(f32 *) (rec + 0xc)) {
        Vec push;

        *(f32 *) (rec + 0xc) = t;
        push.x = normal[0];
        push.y = kSegmentIntersectZero; /* Y forced to 0 */
        push.z = normal[2];
        ScaleVec((Vec *) (rec + 0xa0), &push, threshold - dotB);
        return 1;
    }

    return 0;
}

/* already landed as Vec3NormalizeH (game/Vec3NormalizeH.c): normalizes a
 * Vec3 in place, void return - but every caller in this cluster (see also
 * game/OpSpawnActorFromDirectionVector.c) reuses the pre-normalize magnitude retail leaves
 * sitting in f1 right before the real `blr`, hence the `f32`-returning
 * extern here instead of the real `void` signature. */

/* still undecompiled: 3D distance sqrt(x^2+y^2+z^2) via rsqrte+Newton-
 * Raphson refine, then *lenSq to recover sqrt - see game/ResolveCircleOverlapXZ.c. */

/**
 * @note Address: 0x800B4A04
 * @note Size: 0x334
 * @note Match: 88.66% (fuzzy)
 *
 * Per-candidate sweep-vs-capsule collision resolve, one of the 3 shape
 * tests game/ResolveActorSweepCollision.c's driver dispatches into (sibling of
 * game/TestSweepVsFacePlaneAndPolygonWithThreshold.c's face/polygon test and game/ResolveSweepVsQuadFootprint.c). `self`
 * is the same octree/shape "node" struct family as game/FindNearestSteppableNodeY.c/
 * game/QueryCollisionTreeRange.c (flags @0x10, shapeIndex @0x14, heightBot @0x24,
 * heightTop @0x30, position Vec3 @0x38/0x3c/0x40); `other` is the moving
 * actor's own sweep record (facing/velocity direction Vec3 @0x10/0x14/
 * 0x18, running best-time-of-impact accumulator @0xc, "which node hit"
 * pointer @0x8, previous position Vec3 @0x28/0x2c/0x30, current position
 * Vec3 @0x34/0x38/0x3c, contact-point output Vec3 @0x154/0x158/0x15c -
 * same accumulator convention as TestSweepVsFacePlaneAndPolygonWithThreshold.c's `record->0xc`).
 *
 * 1. Early-out unless `other`'s current Y overlaps `self`'s
 *    [heightBot, heightTop] band (plus `farg1` padding) - same style of
 *    band test as ResolveCircleOverlapXZ.c's Y check.
 * 2. Looks up `self`'s shape (`g_scene->shapeTable->entries[self->
 *    shapeIndex].shape`) and tests the ground-plane
 *    (Y=0) delta from `self` to `other`'s current position against it via
 *    the now-landed game/ComputeDistanceHelpers.c's ComputeXZDistance,
 *    compared directly against the shape's own radius field
 *    (`shape->radius`) plus `farg0` (`threshold`) at THIS call site -
 *    CORRECTED a real bug found while landing that dependency: an earlier
 *    pass's guess had passed the shape as a 2nd argument (as if the
 *    radius gating happened INSIDE the callee); ground-truth disasm of
 *    ComputeXZDistance's own body proves it's a real 1-arg pure length
 *    function (r4 never read) - the radius comparison has always
 *    genuinely happened here, at the call site, not inside the callee.
 * 3. If `canStepUp` is set and `self`'s flags have bit 0x100 (a "steppable"
 *    flag, matching the same bit tested by other functions in this
 *    cluster), and `other` is close enough to `self`'s top to step onto
 *    it, nudges `other`'s Y up onto the ledge, re-derives the cached
 *    `delta0` (other's position minus the querying object's position) and
 *    returns 0 (a "step up instead of colliding" escape).
 * 4. Otherwise, takes the Y-flattened direction `delta0`, normalizes it
 *    (NormalizeVec3 doubles as the pre-normalize magnitude, see
 *    game/OpSpawnActorFromDirectionVector.c), rejects the offset from
 *    `other`'s previous position to `self` against it to get the
 *    perpendicular distance, and solves the swept-circle half-chord against
 *    `shape->radius + threshold`. The along-track coordinate for the chord
 *    is measured from `other`'s CURRENT position. On improving the running
 *    best fraction it commits: `winnerNode`, and the contact point on the
 *    capsule's surface (the XZ offset from `self` to `other`, rescaled to
 *    the padded radius, around `self`'s position).
 *
 * NonMatching: the paired-single structure follows retail (SubVec/SubVecXZ/
 * RejectVec/DotVec/ScaleVec); the remaining gap is stack layout and
 * register numbering of the temporaries.
 */
s32 ResolveSweepVsCapsuleNode(void *self, void *other, s32 canStepUp, f32 threshold, f32 yPad) {
    Actor *nodeSelf = (Actor *) self;
    SweepQueryContext *ctx = (SweepQueryContext *) other;
    f32 otherY = ctx->srcPoints[1].y;
    f32 selfY = nodeSelf->pos.y;
    f32 dist;
    Vec delta1;
    ShapeRecord *shape;

    if ((kCapBandSlack + otherY) > (selfY + nodeSelf->extentMax.y) ||
        (otherY + yPad) < (selfY + nodeSelf->extentMin.y)) {
        return 0;
    }

    /* The shape pointer is taken before ComputeXZDistance but its radius is
     * only read after it, as retail does. */
    shape = g_scene->shapeTable->entries[nodeSelf->shapeIndex].shape;

    SubVecXZ(&delta1, &ctx->srcPoints[1], &nodeSelf->pos);
    dist = ComputeXZDistance(&delta1.x);
    if (!(dist < shape->radius + threshold)) {
        return 0;
    }

    if (canStepUp != 0 && (nodeSelf->flags & 0x100)) {
        f32 freshOtherY = ctx->srcPoints[1].y;
        f32 overlap = (nodeSelf->pos.y + nodeSelf->extentMax.y) - freshOtherY;

        if (overlap < lbl_8029ED80) {
            ctx->srcPoints[1].y = freshOtherY + overlap;
            SubVec(&ctx->delta0, &ctx->srcPoints[1], &((Actor *) ctx->self)->pos);
            return 0;
        }
    }

    {
        Vec delta2;
        Vec delta3;
        Vec dir;
        Vec projVec;
        Vec perp;
        f32 mag;
        f32 proj;
        f32 perpDist;
        f32 chordHalf;
        f32 radius;
        f32 t;

        SubVec(&delta2, &nodeSelf->pos, &ctx->srcPoints[0]);
        delta2.y = kSegmentIntersectZero;

        dir = ctx->delta0;
        dir.y = kSegmentIntersectZero;
        mag = NormalizeVec3(&dir);

        RejectVec(&perp, &projVec, &delta2, &dir);
        perpDist = ComputeDistance3D(&perp.x);

        SubVec(&delta3, &nodeSelf->pos, &ctx->srcPoints[1]);
        delta3.y = kSegmentIntersectZero;
        proj = DotVec(&delta3, &dir);

        radius = shape->radius + threshold;
        chordHalf = FastSqrt(radius * radius - perpDist * perpDist);
        t = (chordHalf - proj) / mag;

        if (t < ctx->bestFraction) {
            ctx->bestFraction = t;
            ctx->winnerNode = self;
            ScaleVec(&delta1, &delta1, (shape->radius + threshold) / dist);
            ctx->contactPoint.x = nodeSelf->pos.x + delta1.x;
            ctx->contactPoint.y = ctx->srcPoints[1].y;
            ctx->contactPoint.z = nodeSelf->pos.z + delta1.z;
            return 1;
        }
    }

    return 0;
}

/* not independently landed - real signature/behavior unconfirmed. Fills
 * `quad` (4 XZ corners of a footprint, one float3 each, plus a trailing
 * bottom-Y float - see this function's own comment for the exact layout)
 * from `node` (a pointer - game/ResolveActorSweepCollision.c's own driver also calls this
 * same function passing its own `self` actor record, so this 2nd param is
 * some shared "shape descriptor" pointer type, not an integer id), using
 * `scratch` as extra working space this function never reads back from.
 * Same "unclear signature" situation already documented for
 * ResolveNodeAabb/TestActorAabbOverlap in game/QueryCollisionTreeRange.c. */

/**
 * @note Address: 0x800B4D38
 * @note Size: 0x314
 * @note Match: 86.10% (fuzzy)
 *
 * Sweep-vs-quad-footprint collision resolve, the 3rd of the shape tests
 * game/ResolveActorSweepCollision.c's driver dispatches into (siblings:
 * game/TestSweepVsFacePlaneAndPolygonWithThreshold.c's face/polygon test, game/ResolveSweepVsCapsuleNode.c's capsule
 * test). Builds a 4-corner XZ footprint (plus a shared top-Y from the
 * first corner and a trailing bottom-Y float) via the not-independently-
 * landed BuildNodeWorldAabbCorners, then:
 *
 * 1. Early-out unless `pos` (the point being tested/pushed)'s Y overlaps
 *    the footprint's [bottomY, topY] band (plus `yPad` padding) - same
 *    band-test style as ResolveSweepVsCapsuleNode.c's Y check.
 * 2. Walks the 4 footprint edges (wrapping corner 3 back to corner 0).
 *    Degenerate (zero-length) edges are skipped. For each edge, tests
 *    which side `refPos` (a separate XZ-only reference point - `other`'s
 *    role here, no Y field of its own is read) falls on via a 2D cross
 *    product; edges `refPos` is strictly inside of are skipped (only the
 *    "outward" edges/corners relative to `refPos` can be the blocking
 *    feature).
 * 3. For each surviving edge, classifies `pos`'s projection onto the
 *    edge as before-start, past-end, or interior, and computes a
 *    time-of-impact fraction plus a push-out vector for `pos`. Both are
 *    real, structurally different for the interior-vs-corner cases
 *    (confirmed via full instruction cross-check):
 *    - Interior: uses the edge's own unit normal `n` for everything -
 *      `dist = dot(n, pos-corner)`, `proj = dot(n, refPos-corner)`,
 *      `*outT = (proj-radius)/(proj-dist)`, push = `n*(radius-dist)`.
 *    - Before-start/past-end (nearest corner `c` = start or end
 *      respectively): `*outT` uses the SAME edge-unit-normal `n` as the
 *      interior case (a genuine 2nd `1/sqrt(edgeLenSq)` computed
 *      in parallel with the corner-distance one, NOT a corner-relative
 *      normal) dotted against the SAME cur-relative `refOffX/refOffZ`/
 *      `posOff` already computed once per edge above - retail never
 *      recomputes a corner-relative reference offset even in the
 *      past-end case. Only the push direction/magnitude uses the corner
 *      vector `d = pos-c`, scaled by `radius/|d| - kSegmentIntersectOne`
 *      (an extra small constant retail subtracts here that has no
 *      counterpart in the interior case).
 *    Retail computes both branches' reciprocal square roots via the
 *    standard Gekko rsqrte+3x-Newton-Raphson idiom (see
 *    game/Vec3NormalizeH.c) - the corner case genuinely runs 2 independent
 *    refinement chains in parallel (one from edgeLenSq, one from distSq).
 * 4. Commits (`*outT`, `pos`'s push) only if the surviving edge/corner's
 *    squared distance is within `radius`; the first qualifying edge
 *    wins (no "closest of all 4" comparison - matches retail returning
 *    immediately from inside the edge loop).
 *
 * Real struct/field names beyond the confirmed offsets are unconfirmed;
 * `BuildNodeWorldAabbCorners`'s exact output layout/scratch usage is best-effort.
 *
 * FIXED (this session): the before-start/past-end corner branch had 2 real
 * bugs, found via a full instruction cross-check against ground-truth
 * disasm (orig/GKREB2/sys/main.dol @ 0x800B4D38+0x158-0x214) - it used
 * `invDist` (the corner-distance reciprocal) instead of `invLen` (the
 * edge-length reciprocal) for the normal feeding `dist`/`projRef`/`*outT`,
 * and it recomputed a corner-relative reference offset instead of reusing
 * the cur-relative `refOffX`/`refOffZ` already computed per-edge. This is
 * a real gameplay bug (wrong time-of-impact fraction and push direction
 * whenever `pos` sweeps past a footprint corner, specifically the
 * past-end case - the before-start case's corner-relative refOff
 * coincidentally equaled the correct cur-relative one, masking half the
 * bug there), not just a register/codegen residual - see the branch's own
 * comment below for the exact fix.
 *
 * NonMatching: plain scalar C; BuildNodeWorldAabbCorners isn't landed.
 */
s32 ResolveSweepVsQuadFootprint(void *node, void *refPos, void *pos, f32 *outT, f32 radius, f32 yPad) {
    u8 quad[0x38] __attribute__((aligned(16))); /* 4x {x,y,z} corners (0x00-0x2f), pad (0x30), bottomY (0x34) */
    u8 scratch[0x40] __attribute__((aligned(16)));
    u8 *ref = (u8 *) refPos;
    u8 *p = (u8 *) pos;
    f32 posY;
    f32 radiusSq;
    f32 *cur;
    s32 i;

    BuildNodeWorldAabbCorners(quad, node, scratch);
    posY = *(f32 *) (p + 4);
    radiusSq = radius * radius;

    if ((kCapBandSlack + posY) > *(f32 *) (quad + 4) ||
        (posY + yPad) < *(f32 *) (quad + 0x34)) {
        return 0;
    }

    cur = (f32 *) quad;
    for (i = 0; i < 4; i++, cur += 3) {
        f32 *next = (i < 3) ? cur + 3 : (f32 *) quad;
        f32 edgeX = next[0] - cur[0];
        f32 edgeZ = next[2] - cur[2];
        f32 refOffX, refOffZ;
        f32 posOffX, posOffZ;
        f32 dX, dZ;
        f32 edgeLenSq;
        f32 proj;

        if (edgeX == kSegmentIntersectZero && edgeZ == kSegmentIntersectZero) {
            continue;
        }

        {
            f32 refZ = *(f32 *) (ref + 0x40);
            f32 refX = *(f32 *) (ref + 0x38);
            f32 cross;

            refOffZ = refZ - cur[2];
            refOffX = refX - cur[0];
            cross = edgeX * refOffZ + (-edgeZ) * refOffX;
            if (cross < kSegmentIntersectZero) {
                continue;
            }
        }

        posOffX = *(f32 *) (p + 0) - cur[0];
        posOffZ = *(f32 *) (p + 8) - cur[2];
        edgeLenSq = edgeX * edgeX + edgeZ * edgeZ;
        proj = edgeX * posOffX + edgeZ * posOffZ;

        dX = posOffX;
        dZ = posOffZ;
        if (proj < kSegmentIntersectZero ||
            (proj > edgeLenSq && (dX = *(f32 *) (p + 0) - next[0], dZ = *(f32 *) (p + 8) - next[2], 1))) {
            /* before-start (proj<0, corner=cur) or past-end (proj>edgeLenSq,
             * corner=next): the push direction/magnitude is corner-relative
             * (scaled by 1/|d| against the corner, radius*invDist minus the
             * small constant), but the time-of-impact projection (*outT*)
             * uses the SAME edge-unit-normal as the interior case (1/edgeLen,
             * not 1/|d|) dotted against the ORIGINAL cur-relative
             * refOffX/refOffZ/posOff - retail never recomputes a
             * corner-relative refOff, it reuses the one already computed
             * once per edge above.
             *
             * CORRECTED (this session, was a real bug): a full instruction
             * cross-check against ground-truth disasm (0x800B4D38+0x158-
             * 0x214) found this port had been using invDist (the
             * corner-distance reciprocal) for nX/nZ here, AND recomputing
             * refOffCX/refOffCZ relative to the dynamic corner (cX/cZ)
             * instead of cur - both wrong. Retail literally computes TWO
             * separate reciprocal-sqrts in this branch: one from edgeLenSq
             * (for nX/nZ, feeding dist/projRef/outT) and one from distSq
             * (for pushScale only) - confirmed via 2 independent parallel
             * rsqrte+3x-Newton-Raphson refinement chains in the real disasm,
             * one per input. This bug only produced a wrong result in the
             * past-end case (corner=next) - in the before-start case
             * (corner=cur) the corner-relative refOff coincidentally equaled
             * the real cur-relative one, masking half the bug there. */
            f32 distSq = dX * dX + dZ * dZ;

            if (distSq < radiusSq) {
                f32 invLen = FastInvSqrt(edgeLenSq);
                f32 invDist = FastInvSqrt(distSq);
                f32 nX = -edgeZ * invLen;
                f32 nZ = edgeX * invLen;
                f32 pushScale = radius * invDist - kSegmentIntersectOne;
                f32 projRef = nX * refOffX + nZ * refOffZ;
                f32 dist = nX * dX + nZ * dZ;

                *outT = (projRef - radius) / (projRef - dist);
                *(f32 *) (p + 0) += dX * pushScale;
                *(f32 *) (p + 8) += dZ * pushScale;
                return 1;
            }
        } else {
            /* interior: closest feature is the edge's own line, use its unit normal */
            f32 invLen = FastInvSqrt(edgeLenSq);
            f32 nX = -edgeZ * invLen;
            f32 nZ = edgeX * invLen;
            f32 dist = nX * posOffX + nZ * posOffZ;

            if (dist < radius) {
                f32 projRef = nX * refOffX + nZ * refOffZ;

                *outT = (projRef - radius) / (projRef - dist);
                *(f32 *) (p + 0) += nX * (radius - dist);
                *(f32 *) (p + 8) += nZ * (radius - dist);
                return 1;
            }
        }
    }

    return 0;
}

/**
 * @note Address: 0x800B504C
 * @note Size: 0x21C
 * @note Match: 90.35% (fuzzy)
 *
 * Adjacent to the previously-unclaimed 33-function cluster. Queries
 * game/QueryCollisionTreeRange.c's octree AABB range search around `pos` (a `radius`-
 * sized box, with extra `lbl_8029ED84` padding on the Y axis only) against
 * `g_scene`'s own root node (`g_scene->poolNodeListHead`,
 * see include/game/Scene.h) with type
 * mask 0x104, then walks the returned singly-linked node list (each via
 * its own `+0x1C` field) looking for the node whose Y-axis "value"
 * (`node->0x30 + node->0x3c`) is closest to `pos`'s own Y (`arg1[1]`) -
 * same "same-sign: subtract abs, opposite-sign: add abs" idiom already
 * documented in game/ResolveCircleOverlapXZ.c. Only considers nodes with flag bit
 * 0x100 set; the 2-bit type field masked from that same flags word
 * (`flags & 3`) is always in [0, 4) by construction, so the `type >= 4`
 * branch retail keeps is dead code (kept here anyway to mirror the real
 * control-flow shape). On success, writes the winning node's Y-value to
 * `*outValue`, the node itself to `*outNode`, and returns 1; returns 0 if
 * QueryCollisionTreeRange found nothing or no candidate had the required flag.
 *
 * `node` is now a real `Actor *` (see include/game/Actor.h)
 * rather than a raw offset-cast pointer.
 *
 * `self` (r3) is a genuinely dead leading parameter - ground-truth disasm
 * confirms the real function never reads it (immediately overwrites r3
 * with `g_scene` before ever consulting it); the caller (SettleYOnGround,
 * @0x80010D48) passes its own first argument straight through. Confirmed
 * via the real caller's register setup (`mr r3,r26; mr r4,r31(pos);
 * mr r5,...outValue; mr r6,...outNode`) that the true signature has this
 * dead param FIRST, shifting pos/outValue/outNode one register right of
 * what an m2c-inferred 4-argument signature would guess - a live instance
 * of the "dead-first-register K&R shape" pattern.
 *
 * NonMatching. Each sign test reads the float's raw bit
 * pattern as `s32` (`*(s32 *) &x < 0`) instead of a floating `>= 0.0f`
 * compare - retail uses a plain integer `cmpwi`, not `fcmpo`. `qMax`/
 * `qMin` locals are declared in that order (not `qMin`/`qMax`) to
 * match retail's real stack layout (qMin at the LOWER address despite
 * `qMax` textually first) - don't reorder them.
 *
 * QueryCollisionTreeRange itself is still not byte-matched (own
 * register-scheduling residual, see that file's comment), so this
 * function's remaining diffs are downstream of that, not independently
 * chased.
 */
s32 FindNearestSteppableNodeY(void *self, void *arg1, f32 *outValue, void **outNode, f32 radius) {
    f32 *pos = (f32 *) arg1;
    f32 qMax[3], qMin[3];
    void *list;
    f32 best;
    f32 bestValue = 0.0f;

    qMin[0] = pos[0] - radius;
    qMax[0] = pos[0] + radius;
    qMin[1] = (pos[1] - radius) - lbl_8029ED84;
    qMax[1] = lbl_8029ED84 + (pos[1] + radius);
    qMin[2] = pos[2] - radius;
    qMax[2] = pos[2] + radius;

    list = QueryCollisionTreeRange(g_scene->poolNodeListHead, qMin, qMax, 0x104);
    if (list == NULL) {
        return 0;
    }

    *outNode = NULL;
    best = lbl_8029ED5C;

    for (; list != NULL; list = (void *) ((Actor *) list)->resultNext) {
        Actor *node = (Actor *) list;
        s32 flags = node->flags;
        s32 valid = 0;
        f32 value = 0.0f;

        if (!(flags & 0x100)) {
            continue;
        }

        {
            s32 type = flags & 3;
            if (type < 4) {
                if (type >= 0) {
                    valid = 1;
                    value = node->extentMax.y + node->pos.y;
                }
            }
        }

        if (valid) {
            f32 d;

            /* Retail tests each float's sign via a raw bit-pattern integer
             * compare (`lwz`+`cmpwi`), not a floating-point `>= 0.0f`
             * (`fcmpo`) - reinterpret each value's stack/memory word as
             * `s32` directly, matching the real cheaper-than-FPU idiom. */
            if ((*(s32 *) &value < 0 && *(s32 *) &pos[1] < 0) ||
                (*(s32 *) &value >= 0 && *(s32 *) &pos[1] >= 0)) {
                d = fabsf(fabsf(pos[1]) - fabsf(value));
            } else {
                d = fabsf(fabsf(pos[1]) + fabsf(value));
            }

            if (d < best) {
                best = d;
                *outNode = node;
                bestValue = value;
            }
        }
    }

    if (*outNode != NULL) {
        *outValue = bestValue;
        return 1;
    }

    return 0;
}

/* This cluster's real paired-single delta idiom (same family as
 * game/OpDispatchLevelDataField.c's own ComputeVec4Delta): the x/y
 * pair uses a real W=0 paired psq_l/psq_st (both lanes are real, live
 * data), while the z lane uses W=1 (a single-element load/store, leaving
 * the lane after z untouched rather than reading/writing real memory
 * there). Deliberately NOT factored into one shared helper function here -
 * ground-truth disasm shows this file's 3 real occurrences each get a
 * DIFFERENT instruction schedule (load/op order, and interleaving with a
 * neighboring call's own argument setup at the 3rd site) even though the
 * operation itself is identical, so each is transcribed directly inline
 * at its own call site instead (see [[dont_macro_single_call_site]] - a
 * shared function forces one fixed instruction order at every call site,
 * which would only match one of the 3 real occurrences). */

/* BuildNodeWorldAabbCorners(out, node, scratch) - fills `out` with `node`'s
 * own 8 world-space AABB corners (see game/BuildNodeWorldAabbCorners.c's
 * own doc comment). Called here once up front with `self` - the output
 * isn't otherwise read by this driver, an apparent dead/vestigial call at
 * this particular site (see that file's own comment). */

/**
 * @note Address: 0x800B5268
 * @note Size: 0x40C
 * @note Match: 91.05% (fuzzy)
 *
 * The per-actor collision-resolution driver: queries game/QueryCollisionTreeRange.c's
 * octree ONCE for every node overlapping `self`'s own AABB (`self`'s position
 * @0x38/0x3c/0x40 expanded by its own per-axis extents @0x20/0x24/0x28
 * (min) and @0x2c/0x30/0x34 (max), padded outward by `kCollisionQueryPad`,
 * mask 4), then walks the returned node list against a single shared
 * "sweep" record (local, referenced below by offset from its own base)
 * REPEATEDLY - confirmed via ground-truth disasm to be a real do/while
 * retry loop around the whole list walk, not a single pass: whenever any
 * node updates the record's `+0x08` "winner" field during a pass, the
 * driver re-walks the SAME cached node list again (re-reading `*other`'s
 * now-possibly-moved position to reseed `+0x34.../+0x10...`), and only
 * returns once a full pass touches zero nodes. The one-time-only setup
 * (octree query, dead `BuildNodeWorldAabbCorners` scratch call, `self`'s
 * own position cache) sits outside this retry loop; only the "other"
 * position/delta reseed and the `+0x08`/`+0x0c` reset are per-retry:
 *   - `+0x00` = `self` (set once)
 *   - `+0x08` = winner candidate node (NULL until a hit improves) - also
 *     the exact field game/ResolveSweepVsCapsuleNode.c writes as its own `sweep->8`
 *     "hit node" output when passed this same record as its `sweep` arg;
 *     ALSO doubles as this driver's own retry condition (reset to NULL
 *     each pass, retry while non-NULL after a pass)
 *   - `+0x0c` = running best time-of-impact fraction (seeded from
 *     `lbl_8029ED5C`, the sentinel game/FindNearestSteppableNodeY.c also uses) - same
 *     dual role, doubling as ResolveSweepVsCapsuleNode.c's own `sweep->0xc`
 *   - `+0x10/0x14/0x18` = cached `other - self` delta, matching
 *     ResolveSweepVsCapsuleNode.c's `sweep->0x10/0x14/0x18` direction field -
 *     re-derived from `*other`'s CURRENT position at the top of every retry
 *   - `+0x28/0x2c/0x30` = `self`'s cached position, set ONCE (self never
 *     moves mid-resolve) / `+0x34/0x38/0x3c` = `other`'s cached position,
 *     RE-READ every retry pass (it can move between passes via the commit
 *     below) - matching ResolveSweepVsCapsuleNode.c's `sweep->0x28.../
 *     0x34...` prevPos/curPos fields
 *   - `+0xb8/0xc4` = posA/posB, the exact fields game/TestSweepVsFacePlaneAndPolygonWithThreshold.c and
 *     game/TestSweepVsFaceMesh.c read/write
 *   - `+0x154/0x158/0x15c` = final contact-point output, copied to
 *     `*other` on commit (feeding the NEXT retry's `+0x34...` reseed)
 *
 * Nodes with EITHER flag bit 0x8 or 0x400000 set are skipped outright
 * (CORRECTED - ground-truth disasm's `and.`+`bne` branches away to the
 * loop's advance-to-next-node tail on a NONZERO AND result; an earlier
 * pass had this inverted before the outer retry loop above was known
 * about, which is what actually explains it: 0x400000 marks "already won
 * an earlier retry pass", so a real node must be excluded from being
 * re-tested on a later pass, not required to already carry it).
 * Remaining nodes are dispatched 3 ways by their own flags (matching this
 * cluster's other flag/type conventions):
 *   - bit 0x80 set: a face/polygon candidate. Resolves its face-list via
 *     the same `g_scene->0x4c[node->0x14+1]` table-entry trick as
 *     game/TestSweepVsFaceMesh.c, builds `node`'s orientation matrix
 *     (BuildNodeWorldToLocalMtx) and transforms `self`'s cached position through it
 *     (TransformPoints) into the record's posA field, then calls
 *     game/TestSweepVsFacePlaneAndPolygonWithThreshold.c once per face record (same variable-length
 *     iteration idiom as TestSweepVsFaceMesh.c/AccumulateSweepAgainstFaceRecordList.c) - it manages the
 *     shared `+0xc`/`+0x08` fields itself. Any face hit immediately
 *     re-derives `node`'s transform (BuildNodeLocalToWorldMtx), nudges posB by the
 *     just-computed remaining-sweep delta, and writes the new contact
 *     point via TransformPoint.
 *   - the node's low 2 flag bits (a 2-bit type field, same convention as
 *     game/RecomputePoolBounds.c) equal 3: a capsule candidate, dispatched to
 *     game/ResolveSweepVsCapsuleNode.c (passed the whole record as its `sweep` arg, so
 *     it self-manages `+0x08`/`+0x0c`/`+0x154...` on success). Written
 *     as a switch on the 2-bit type, with the quad/box cases first, as
 *     retail's block order has them.
 *   - otherwise (type 0/1/2): a quad/box candidate, dispatched to
 *     game/ResolveSweepVsQuadFootprint.c with throwaway per-call locals (it has no
 *     `sweep`-shaped param to self-manage the shared fields through), so
 *     this driver applies `node`'s own step-up escape (mirroring
 *     ResolveSweepVsCapsuleNode.c's internal one: if `canStepUp` and `node`'s flag bit
 *     0x100 is set and `other`'s Y is close enough under `node`'s top,
 *     nudge `other`'s cached Y up and re-cache the delta instead of
 *     committing a hit) and, absent that, commits the result into the
 *     shared record itself when it improves `+0x0c`.
 * After each full pass, if the accumulator improved past its sentinel,
 * the winning node's flags gain bit 0x400000, `*other` is set to the
 * accumulated contact point, and the function's own return value is
 * latched to 1 (sticky across retries - once any pass commits a hit, the
 * final return is 1 even if a later retry pass finds nothing further).
 *
 * `self`/`node` are now real `Actor *` (see include/game/Actor.h),
 * and the local `sweep` record is now a real `SweepQueryContext` (see
 * include/game/SweepQueryContext.h - this file's own per-field derivation
 * above is what confirmed that struct) instead of a raw offset-cast byte
 * buffer - re-verified byte-for-byte unchanged (unchanged by that
 * conversion) after the conversion.
 * NonMatching: the face branch reads the shape's mesh fields after the
 * matrix calls, and the contact point, query position and result are
 * Vec copies, as retail's word copies are. The remaining gap is register
 * allocation and a few paired-single asm islands.
 */
s32 ResolveActorSweepCollision(void *self, void *other, s32 canStepUp, f32 threshold, f32 yPad) {
    f32 sentinel;
    Actor *selfRec = (Actor *) self;
    u8 *otherRec = (u8 *) other;
    f32 qMin[3], qMax[3];
    SweepQueryContext sweep;
    void *head;
    u8 initScratch[0x40];
    AlignedMtx44 mtx;
    s32 result = 0;
    /* retail materializes these 5 addresses (4 sub-fields of `sweep` plus
     * the flag mask constant) exactly ONCE, before the retry loop even
     * starts, and reuses them for the whole function rather than
     * re-deriving `sweep + CONST` at every use - confirmed via disasm. */
    u8 *selfPosPtr;
    f32 *posA;
    f32 *posB;
    f32 *contact;
    u32 skipMask;

    qMin[0] = selfRec->pos.x + selfRec->extentMin.x - kCollisionQueryPad;
    qMin[1] = selfRec->pos.y + selfRec->extentMin.y - kCollisionQueryPad;
    qMin[2] = selfRec->pos.z + selfRec->extentMin.z - kCollisionQueryPad;
    qMax[0] = selfRec->pos.x + selfRec->extentMax.x + kCollisionQueryPad;
    qMax[1] = selfRec->pos.y + selfRec->extentMax.y + kCollisionQueryPad;
    qMax[2] = selfRec->pos.z + selfRec->extentMax.z + kCollisionQueryPad;

    head = QueryCollisionTreeRange(g_scene->poolNodeListHead, qMin, qMax, 4);
    if (head == NULL) {
        return 0;
    }

    /* dead/vestigial at this call site - retail passes a slice of the
     * shared `sweep` buffer itself (sweep+0x40) as this dead `out` output,
     * not a separately-allocated local - reproduced here the same way so
     * the stack layout matches (confirmed via ground-truth disasm: this
     * call's `out` arg lands exactly at sweep's own base + 0x40, entirely
     * unread before sweep's own real fields there get written later).
     * `initScratch` stays a genuinely separate local - it doesn't alias
     * sweep. See game/BuildNodeWorldAabbCorners.c's own doc comment for
     * why both outputs are dead at this particular call site. */
    BuildNodeWorldAabbCorners(sweep.unk40, self, initScratch);

    /* retail caches the sentinel in a saved FP register (f29) once here,
     * before the retry loop even starts, and reuses that same cached copy
     * for BOTH the per-retry reseed below and the final commit test at the
     * bottom of the loop, rather than re-reading the global each time. */
    sentinel = lbl_8029ED5C;

    sweep.self = self;
    selfPosPtr = (u8 *) &sweep.srcPoints[0];
    posA = (f32 *) &sweep.transformedPoints[0];
    posB = (f32 *) &sweep.transformedPoints[1];
    contact = (f32 *) &sweep.contactPoint;
    skipMask = 0x400008;
    /* retail copies self's cached position as raw words (lwz/stw), not
     * through the FPU - a plain bit-for-bit copy, no arithmetic - so this
     * reproduces that with u32 loads/stores rather than f32 ones. */
    *(u32 *) selfPosPtr = *(u32 *) &selfRec->pos.x;
    *(u32 *) (selfPosPtr + 4) = *(u32 *) &selfRec->pos.y;
    *(u32 *) (selfPosPtr + 8) = *(u32 *) &selfRec->pos.z;

    do {
    void *list = head;

    sweep.winnerNode = NULL;
    sweep.bestFraction = sentinel;
    /* same raw-word-copy idiom as self's cache above - other's position is
     * re-read fresh every retry pass but still copied without FP math. */
    *(u32 *) &sweep.srcPoints[1].x = *(u32 *) (otherRec + 0);
    *(u32 *) &sweep.srcPoints[1].y = *(u32 *) (otherRec + 4);
    *(u32 *) &sweep.srcPoints[1].z = *(u32 *) (otherRec + 8);
    /* retail computes this delta straight from `other`/`self->pos`
     * (the ORIGINAL pointers), not from the sweep+0x34.../0x28... cache
     * words just stored above - same value either way, just a different
     * real source address, confirmed via ground-truth disasm. */
    SubVec(&sweep.delta0, (Vec *) otherRec, &selfRec->pos);

    for (; list != NULL; list = ((Actor *) list)->resultNext) {
        Actor *node = (Actor *) list;
        u32 flags = node->flags;

        /* CORRECTED - a real logic-inversion bug, not a tie-break: ground-
         * truth disasm's `and.`+`bne` (branches to the loop's advance-to-
         * next-node tail when the AND result is NONZERO) skips a node
         * when EITHER bit is SET, not when both are clear as the previous
         * `if (!(flags & mask))` form claimed. Makes sense once the outer
         * retry loop (this function's own doc comment) is accounted for:
         * 0x400000 is the same "already won a previous retry pass" mark
         * this function itself sets on commit, so a real node that won
         * pass N must be skipped on pass N+1 rather than re-tested against
         * the (now moved) `other` position. */
        if (flags & skipMask) {
            continue;
        }

        if (flags & 0x80) {
            /* face/polygon candidate */
            ShapeRecord *shape = g_scene->shapeTable->entries[node->shapeIndex].shape;
            Vec *vertices;
            Vec *faceNormal;
            u16 *face;
            s32 anyFaceHit = 0;
            s32 i;

            BuildNodeWorldToLocalMtx(mtx.m, node);
            /* count=0xa here vs TestSweepVsFaceMesh.c's count=2 for the same call
             * shape - real meaning of a non-2 count for this callee is
             * unconfirmed. */
            TransformPoints(mtx.m, posA, selfPosPtr, 0xa);

            vertices = shape->faceMesh.vertices;
            faceNormal = vertices + shape->faceMesh.vertexCount;
            face = (u16 *) (faceNormal + shape->faceMesh.normalCount);

            /* retail re-reads `faceMesh.faceCount` fresh from memory
             * every iteration of this loop condition rather than caching
             * it into a local before the loop, confirmed via disasm. */
            for (i = 0; i < shape->faceMesh.faceCount; i++) {
                u16 len;

                if (TestSweepVsFacePlaneAndPolygonWithThreshold(&sweep, vertices, face, &faceNormal->x, threshold) != 0) {
                    anyFaceHit = 1;
                    sweep.winnerNode = node;
                }

                len = *face;
                faceNormal++;
                face += len + 1;
            }

            if (anyFaceHit) {
                /* real source of this delta (sweep+0xa0) is the face loop's
                 * own remaining-sweep output; best-effort - not
                 * independently traced through TransformPoints's real
                 * behavior. Accumulated into posB (sweep+0xc4) in place via
                 * the same paired-single idiom used elsewhere in this file,
                 * just ps_add instead of ps_sub - confirmed via disasm. */
                BuildNodeLocalToWorldMtx(mtx.m, node);
                AddVecInPlace((Vec *) posB, &sweep.delta);
                TransformPoint(contact, posB, mtx.m);
            }

            continue;
        }

        switch (flags & 3) {
        case 0:
        case 1:
        case 2: {
            /* quad/box candidate (types 0/1/2) */
            Vec localPos;
            f32 localT;

            localPos = sweep.srcPoints[1];

            if (ResolveSweepVsQuadFootprint(node, self, &localPos, &localT, threshold, yPad) != 0) {
                if (canStepUp != 0 && (node->flags & 0x100)) {
                    f32 overlap = (node->pos.y + node->extentMax.y) -
                                  sweep.srcPoints[1].y;

                    if (overlap < lbl_8029ED80) {
                        sweep.srcPoints[1].y += overlap;
                        /* same "other's cache + self's real pos" operand
                         * shape as the top-of-retry delta above, but retail
                         * schedules the z lane FIRST here (a different
                         * instruction order than the top-of-retry site,
                         * confirmed via disasm - not a shared helper). */
                        SubVec(&sweep.delta0, &sweep.srcPoints[1], &selfRec->pos);
                        continue;
                    }
                }

                if (localT < sweep.bestFraction) {
                    sweep.bestFraction = localT;
                    sweep.contactPoint = localPos;
                    sweep.winnerNode = node;
                }
            }
            break;
        }
        case 3:
            /* capsule candidate - self-manages +0x08/+0x0c/+0x154... */
            ResolveSweepVsCapsuleNode(node, &sweep, canStepUp, threshold, yPad);
            break;
        }
    }

    if (sweep.bestFraction < sentinel) {
        Actor *winner = (Actor *) sweep.winnerNode;

        result = 1;
        winner->flags |= 0x400000;
        *(Vec *) otherRec = sweep.contactPoint;
    }
    } while (sweep.winnerNode != NULL);

    return result;
}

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

/**
 * @note Address: 0x800B5A94
 * @note Size: 0xC0
 * @note Match: 100% (fuzzy)
 *
 * Whether the segment from `start` by `delta` crosses `plane` from its front:
 * `delta` must head into the plane (its dot with the normal is negative and
 * not within the epsilon of zero) and reach it before its end. The crossing
 * point goes to `hit` when that is not NULL. Retail's asm is one block per
 * constant that is read after a branch, to keep MWCC from hoisting a later
 * constant's address across an earlier branch - keep them separate.
 */
s32 SegmentHitsPlane(register Plane *plane, register Vec *start, register Vec *delta, register Vec *hit) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7;
    register s32 result;

    {
        register const f32 *pThresh1 = &kSegmentIntersectEpsilon;
#ifdef __MWERKS__ // clang-format off
        ASM {
            psq_l    ps_4, 0(delta), 0, 0
            psq_l    ps_3, 0(plane), 0, 0
            psq_l    ps_1, 8(delta), 1, 0
            ps_mul   ps_4, ps_4, ps_3
            psq_l    ps_2, 8(plane), 1, 0
            lfs      ps_0, 0(pThresh1)
            PS_DOT_MADD_SUM0(ps_4, ps_1, ps_4, ps_1, ps_2)
            ps_abs   ps_1, ps_4
            fcmpo    cr0, ps_1, ps_0
            bge      pass_lower_bound
            li       r3, 0
            mr       result, r3
            b        done
        pass_lower_bound:
        }
#endif // clang-format on
    }

    {
        register const f32 *pThresh2 = &kSegmentIntersectZero;
#ifdef __MWERKS__ // clang-format off
        ASM {
            lfs      ps_1, 0(pThresh2)
            fcmpo    cr0, ps_4, ps_1
            ble      pass_upper_bound
            li       r3, 0
            mr       result, r3
            b        done
        pass_upper_bound:
            psq_l    ps_6, 0(start), 0, 0
            psq_l    ps_5, 8(start), 1, 0
            ps_mul   ps_6, ps_6, ps_3
            lfs      ps_0, 0xc(plane)
            PS_DOT_MADD_SUM0(ps_6, ps_5, ps_6, ps_5, ps_2)
            fadds    ps_0, ps_0, ps_6
            fneg     ps_0, ps_0
            fdivs    ps_7, ps_0, ps_4
            fcmpo    cr0, ps_7, ps_1
            cror     2, 0, 2
            beq      no_intersection
        }
#endif // clang-format on
    }

    {
        register const f32 *pThresh3 = &kSegmentIntersectOne;
#ifdef __MWERKS__ // clang-format off
        ASM {
            lfs      ps_0, 0(pThresh3)
            fcmpo    cr0, ps_7, ps_0
            cror     2, 1, 2
            bne      have_ratio
        no_intersection:
            li       r3, 0
            mr       result, r3
            b        done
        have_ratio:
            cmplwi   hit, 0
            beq      no_output
            psq_l    ps_3, 0(delta), 0, 0
            psq_l    ps_1, 0(start), 0, 0
            psq_l    ps_2, 8(delta), 1, 0
            psq_l    ps_0, 8(start), 1, 0
            ps_madds0 ps_3, ps_3, ps_7, ps_1
            ps_madds0 ps_2, ps_2, ps_7, ps_0
            psq_st   ps_3, 0(hit), 0, 0
            psq_st   ps_2, 8(hit), 1, 0
        no_output:
            li       r3, 1
            mr       result, r3
        }
#endif // clang-format on
    }

done:
    return result;
}

/* One retail unit (fused from TestPointWithinScaledRadiusOfAabb, TestSphereVsOrientedBoxNode and
 * TestAabbAgainstFrustum, which CollectSweepQueryNodes inlines or calls). */

/**
 * @note Address: 0x800B5B54
 * @note Size: 0x10C
 * @note Match: 92.96% (fuzzy)
 *
 * `a`'s shape's radius, scaled by `a->scale.x`, is the test radius. Computes a
 * world position via `TransformPoint(&pos, a+0x38, c)` (`c` forwarded
 * straight through - dead here otherwise, per DrawItemListSetup.c/
 * RenderSlotItems.c's confirmed 3-arg TransformPoint signature), then for
 * each of pos.x/y/z clamps against `b`'s min corner (+0x0/+0x4/+0x8) and
 * max corner (+0xc/+0x10/+0x14) - classic point-to-AABB clamped squared
 * distance - and returns whether the accumulated squared distance is
 * within radius^2. Sibling of SegmentHitsPlane (same previously-
 * unclaimed 33-function cluster, same kSegmentIntersectZero constant, here reused
 * by retail as both the axis-clamp threshold and the sum accumulator's
 * initial value - kept as the same extern rather than a literal to stay
 * byte-faithful regardless of its exact value). NonMatching: prologue/
 * frame shape and overall control flow are exact (confirmed via full
 * instruction diff), but the running-sum accumulator lands in a
 * different register than retail chose for the axis-2/3 fmadds target,
 * needing an extra `fmr` retail doesn't have - a register-allocation
 * tie-break, not a logic gap. Tried a short decomp-permuter search
 * (best score 1585 vs base 2105, ~5 min unattended); every "improved"
 * candidate it found actually drops or duplicates a real `sum +=` update
 * (a correctness-breaking mutation the difflib-based scorer can't see -
 * see kero_permuter_setup memory's AcquireResourceSlot precedent for the
 * same false-positive mechanism), so none are safe to port back. Real
 * logic/operand roles fully confirmed via disasm cross-check. Re-ran
 * longer (~3200 iterations, -j 8, GC/2.7 + `-use_lmw_stmw on`) after the
 * Actor struct conversion - same pattern held, best score 1855
 * vs base 2140, still no zero-score/safe candidate found.
 */
s32 TestPointWithinScaledRadiusOfAabb(Actor *a1, Vec *b, Mtx44 c) {
    f32 *box = &b->x;
    ShapeTable *table = g_scene->shapeTable;
    u16 idx = a1->shapeIndex;
    ShapeRecord *shape = table->entries[idx].shape;
    f32 radius = shape->radius;
    f32 pos[3];
    f32 sum;
    f32 d;

    radius *= a1->scale.x;
    TransformPoint(pos, &a1->pos, c);

    sum = kSegmentIntersectZero;

    d = pos[0] - box[0];
    if (d < kSegmentIntersectZero || (d = pos[0] - box[3], d > kSegmentIntersectZero)) {
        sum = d * d + sum;
    }

    d = pos[1] - box[1];
    if (d < kSegmentIntersectZero || (d = pos[1] - box[4], d > kSegmentIntersectZero)) {
        sum = d * d + sum;
    }

    d = pos[2] - box[2];
    if (d < kSegmentIntersectZero || (d = pos[2] - box[5], d > kSegmentIntersectZero)) {
        sum = d * d + sum;
    }

    if (sum >= radius * radius) {
        return 0;
    }
    return 1;
}

/* delta.xz = b - a (paired-single, x/y then z/pad - same ComputeVec4Delta
 * idiom used throughout this cluster, see game/fn_80025F50.c). */
static void ComputeVtxDeltaXZ(register f32 *dst, register void *a, register void *b) {
#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l    f3, 0(b), 1, 0
        psq_l    f0, 0(a), 1, 0
        psq_l    f2, 8(b), 1, 0
        ps_sub   f3, f3, f0
        psq_l    f1, 8(a), 1, 0
        ps_sub   f2, f2, f1
        psq_st   f3, 0(dst), 0, 0
        psq_st   f2, 8(dst), 1, 0
    }
#endif // clang-format on
}

/**
 * @note Address: 0x800B5C60
 * @note Size: 0x390
 * @note Match: 81.49% (fuzzy)
 *
 * Sphere-vs-oriented-bounding-box collision test (query point = the
 * local-space origin after transforming `b`'s 8 corners into `a`'s own
 * frame; radius from the SAME shape lookup as
 * game/TestPointWithinScaledRadiusOfAabb.c: `radiusSq = shape->radius^2`
 * for `a`'s shape). Builds a matrix from `a` via
 * BuildNodeWorldToLocalMtx, transforms `b`'s 8 points through it via TransformPoints.
 *
 * Loop 1 (12 iterations, `lbl_8024FE00`'s 12 cube edges): for each edge,
 * finds the closest point to the origin on segment [vtxA,vtxB] in the
 * XZ plane (Y ignored throughout, a ground-plane game) via the standard
 * clamped-projection formula, calling the still-undecompiled
 * ComputeXZInverseDistance for the interior-projection case. Returns 1 immediately
 * if any edge's closest-point distance-squared is under radiusSq.
 *
 * Loop 2 (6 iterations, `lbl_8024FE18`'s 6 cube faces): for each face,
 * builds its normal via game/ComputeTriangleNormal.c, computes
 * the plane constant, guards against a near-zero Y-extent (skip if
 * `|normal.y * (a->0x30-a->0x24)| < kSegmentIntersectEpsilon`), computes a
 * parametric Y-clip value and requires it strictly inside
 * `(kSegmentIntersectZero, kSegmentIntersectOne)`, then tests the origin against all 4
 * quad edges via 2D cross products (pure scalar, no radius term - this
 * loop tests exact face containment, complementing loop 1's edge/radius
 * test). Returns 1 if a face passes every check.
 *
 * Returns 0 if neither loop finds a hit. Real struct/field names beyond
 * the confirmed offsets are unconfirmed. First-pass control flow
 * confirmed via m2c against build/GKREB2/asm/auto_01_800B5C60_text.s
 * (m2c decoded everything except the 2 paired-single chunks m2c can't
 * handle, both hand-transcribed here). NonMatching, 190/912 bytes - the
 * biggest and most intricate function in this cluster (previously
 * deferred as too complex in an earlier pass). 2 real bugs found and
 * fixed while chasing this: several squared-sum/dot-product expressions
 * needed splitting into 2 sequential statements (matching retail's
 * fused fmadds accumulation order) instead of one combined `a*a+b*b`
 * expression; and the 4 face-edge cross products needed an explicit
 * separate-subtract-then-negate-then-fmadd form (matching retail's
 * `fneg`+`fmadds`) rather than the algebraically-equal but
 * differently-compiled `a*(c-d)-b*(e-f)` subtract form. Tried a
 * `ps_abs`-based asm fix for the face-loop's guard computation
 * (retail's own instruction); it forced a register class the compiler
 * didn't want, regressing the diff, and was reverted. Remaining
 * residual is register-numbering/scheduling noise, not further logic
 * bugs, confirmed via a full instruction-level diff pass.
 */
s32 TestSphereVsOrientedBoxNode(Actor *a1, Vec *b) {
    ShapeTable *table = g_scene->shapeTable;
    u16 idx = a1->shapeIndex;
    ShapeRecord *shape = table->entries[idx].shape;
    f32 radiusSq = shape->radius * shape->radius;
    AlignedMtx44 mtx;
    f32 pts[8][3] __attribute__((aligned(8)));
    s32 i;

    BuildNodeWorldToLocalMtx(mtx.m, a1);
    TransformPoints(mtx.m, pts, b, 8);

    for (i = 0; i < 12; i++) {
        register u8 *vtxA = (u8 *) pts[lbl_8024FE00[i].v0];
        register u8 *vtxB = (u8 *) pts[lbl_8024FE00[i].v1];
        f32 hi = a1->extentMin.y;
        f32 lo = a1->extentMax.y;
        s32 hit;

        if (*(f32 *) (vtxA + 4) < hi && *(f32 *) (vtxB + 4) < hi) {
            hit = 0;
        } else if (*(f32 *) (vtxA + 4) > lo && *(f32 *) (vtxB + 4) > lo) {
            hit = 0;
        } else {
            f32 delta[3] __attribute__((aligned(8)));
            f32 lenSq;
            f32 distSq;

            ComputeVtxDeltaXZ(delta, vtxA, vtxB);
            lenSq = delta[0] * delta[0];
            lenSq = delta[2] * delta[2] + lenSq;

            if (lenSq < kSegmentIntersectEpsilon) {
                f32 ax = *(f32 *) (vtxA + 0);
                f32 az = *(f32 *) (vtxA + 8);
                distSq = ax * ax;
                distSq = az * az + distSq;
            } else {
                f32 ax = *(f32 *) (vtxA + 0);
                f32 az = *(f32 *) (vtxA + 8);
                f32 tNum;

                tNum = delta[0] * ax;
                tNum = delta[2] * az + tNum;
                tNum = -tNum;

                if (tNum <= kSegmentIntersectZero) {
                    distSq = ax * ax;
                    distSq = az * az + distSq;
                } else if (tNum >= lenSq) {
                    f32 bx = *(f32 *) (vtxB + 0);
                    f32 bz = *(f32 *) (vtxB + 8);
                    distSq = bx * bx;
                    distSq = bz * bz + distSq;
                } else {
                    f32 cross;

                    cross = delta[0] * az;
                    cross = -delta[2] * ax + cross;
                    distSq = cross * ComputeXZInverseDistance(delta);
                    distSq = distSq * distSq;
                }
            }

            hit = (distSq > radiusSq) ? 0 : 1;
        }

        if (hit != 0) {
            return 1;
        }
    }

    for (i = 0; i < 6; i++) {
        register u8 *pv0 = (u8 *) pts[lbl_8024FE18[i].v0];
        register u8 *pv1 = (u8 *) pts[lbl_8024FE18[i].v1];
        u8 *pv2 = (u8 *) pts[lbl_8024FE18[i].v2];
        u8 *pv3 = (u8 *) pts[lbl_8024FE18[i].v3];
        f32 normal[3] __attribute__((aligned(8)));
        f32 d;
        f32 normalY;
        f32 boxHeight;
        f32 guard;

        ComputeTriangleNormal(normal, pv0, pv1, pv2);

        d = -DotVec((Vec *) pv0, (Vec *) normal);
        normalY = normal[1];

        boxHeight = a1->extentMax.y - a1->extentMin.y;
        guard = normalY * boxHeight;
        if (guard < 0.0f) {
            guard = -guard;
        }

        if (guard >= kSegmentIntersectEpsilon) {
            f32 maxY = a1->extentMin.y;
            f32 t = -(normalY * maxY + d) / (normalY * boxHeight);

            if (t > kSegmentIntersectZero) {
            if (t < kSegmentIntersectOne) {
                f32 e0z = *(f32 *) (pv0 + 8);
                f32 e0x = *(f32 *) (pv0 + 0);
                f32 e1x = *(f32 *) (pv1 + 0);
                f32 e1z = *(f32 *) (pv1 + 8);
                f32 dx, dz, cross;

                dx = e1x - e0x;
                dz = e1z - e0z;
                cross = -e0z * dx;
                cross = e0x * dz + cross;

                if (cross < kSegmentIntersectZero) {
                    f32 e2x = *(f32 *) (pv2 + 0);
                    f32 e2z = *(f32 *) (pv2 + 8);

                    dx = e2x - e1x;
                    dz = e2z - e1z;
                    cross = -e1z * dx;
                    cross = e1x * dz + cross;

                    if (cross < kSegmentIntersectZero) {
                        f32 e3x = *(f32 *) (pv3 + 0);
                        f32 e3z = *(f32 *) (pv3 + 8);

                        dx = e3x - e2x;
                        dz = e3z - e2z;
                        cross = -e2z * dx;
                        cross = e2x * dz + cross;

                        if (cross < kSegmentIntersectZero) {
                            dx = e0x - e3x;
                            dz = e0z - e3z;
                            cross = -e3z * dx;
                            cross = e3x * dz + cross;

                            if (cross < kSegmentIntersectZero) {
                                return 1;
                            }
                        }
                    }
                }
            }
            }
        }
    }

    return 0;
}

/* TestAabbAgainstFrustum for the bounds `min`..`max` of a face mesh of `node`
 * instead of the node's own. */
static inline s32 TestCornersAgainstBounds(Actor *node, Vec *corners, Vec *min, Vec *max) {
    AlignedMtx44 mtx;
    f32 pts[8][3];
    s32 i;
    s32 mask;

    BuildNodeWorldToLocalMtx(mtx.m, node);
    TransformPoints(mtx.m, pts, corners, 8);

    g_nodeInsidePlanes[0].dist = -min->x;
    g_nodeInsidePlanes[1].dist = max->z;
    g_nodeInsidePlanes[2].dist = max->x;
    g_nodeInsidePlanes[3].dist = -min->z;
    g_nodeInsidePlanes[4].dist = max->y;
    g_nodeInsidePlanes[5].dist = -min->y;

    mask = 0x3f;
    for (i = 0; i < 8; i++) {
        mask &= ComputePointPlaneOutcode(pts[i], 6, (Plane *) g_nodeInsidePlanes);
    }

    return mask == 0;
}

/**
 * @note Address: 0x800B5FF0
 * @note Size: 0xD8
 * @note Match: 100% (fuzzy)
 *
 * `a`'s own AABB (extentMin at +0x20, extentMax at +0x2c - confirmed by
 * cross-referencing this function's 6 plane-distance patches against
 * g_nodeInsidePlanes's real fixed normal directions) defines 6 half-space culling
 * planes. Builds a matrix from `a` via BuildNodeWorldToLocalMtx,
 * transforms 8 points read from `b` through it via TransformPoints, then
 * tests each transformed point against all 6 planes
 * (ComputePointPlaneOutcode) and AND-reduces the per-point "outside" bitmasks
 * together - the classic "AABB entirely outside a single plane" frustum-cull
 * test. Returns 1 (potentially visible) if no single plane rejected every
 * point, 0 (culled) otherwise. Sibling of
 * BuildAabbCorners/TestSphereVsOrientedBoxNode in the same
 * previously-unclaimed 33-function cluster - `b` is presumably an
 * already-built 8-corner point array (0x60 bytes) like BuildAabbCorners
 * produces.
 */
s32 TestAabbAgainstFrustum(Actor *a, Vec *b) {
    AlignedMtx44 mtx;
    f32 pts[8][3];
    s32 i;
    s32 mask;

    BuildNodeWorldToLocalMtx(mtx.m, a);
    TransformPoints(mtx.m, pts, b, 8);

    g_nodeInsidePlanes[0].dist = -a->extentMin.x;
    g_nodeInsidePlanes[1].dist = a->extentMax.z;
    g_nodeInsidePlanes[2].dist = a->extentMax.x;
    g_nodeInsidePlanes[3].dist = -a->extentMin.z;
    g_nodeInsidePlanes[4].dist = a->extentMax.y;
    g_nodeInsidePlanes[5].dist = -a->extentMin.y;

    mask = 0x3f;
    for (i = 0; i < 8; i++) {
        mask &= ComputePointPlaneOutcode(pts[i], 6, (Plane *) g_nodeInsidePlanes);
    }

    return mask == 0;
}

/**
 * @note Address: 0x800B60C8
 * @note Size: 0x618
 * @note Match: 98.60% (fuzzy)
 *
 * Fills `query->hits` with the nodes of the scene that touch the query's
 * oriented box (the extent `frameMin`..`frameMax` in the frame of `axes` at
 * `origin`), linked through resultNext, and returns whether there are any.
 * The candidates are the nodes whose bounds overlap `boxMin`..`boxMax`; the
 * box is turned into its eight world-space corners (`frameCorners`) and each
 * candidate is tested by what it is: a face node or a node with face meshes
 * flagged 0x20 against its box or the mesh's, a box node
 * (TestAabbAgainstFrustum, and the mesh version), a capsule against the
 * corners (TestSphereVsOrientedBoxNode), a sphere by the distance from its
 * position in the query frame to the box (TestPointWithinScaledRadiusOfAabb).
 *
 * NonMatching: the sphere test's clamped-distance sum takes f1 where retail
 * has f2 (the same register residual as TestPointWithinScaledRadiusOfAabb).
 */
s32 CollectSweepQueryNodes(SweepQuery *query) {
    Actor *node;
    Actor *hit;
    Actor *next;
    ShapeRecord *mesh;
    f32 (*toWorld)[4] = query->toWorld;
    f32 (*axes)[3] = query->axes;
    f32 box[2][3];

    query->hits = NULL;
    node = QueryCollisionTreeRange(g_scene->poolNodeListHead, &query->boxMin.x, &query->boxMax.x, 4);
    if (node == NULL) {
        return 0;
    }
    toWorld[0][0] = axes[0][0];
    toWorld[0][1] = axes[0][1];
    toWorld[0][2] = axes[0][2];
    toWorld[0][3] = kSegmentIntersectZero;
    toWorld[1][0] = axes[1][0];
    toWorld[1][1] = axes[1][1];
    toWorld[1][2] = axes[1][2];
    toWorld[1][3] = kSegmentIntersectZero;
    toWorld[2][0] = axes[2][0];
    toWorld[2][1] = axes[2][1];
    toWorld[2][2] = axes[2][2];
    toWorld[2][3] = kSegmentIntersectZero;
    toWorld[3][0] = query->origin.x;
    toWorld[3][1] = query->origin.y;
    toWorld[3][2] = query->origin.z;
    toWorld[3][3] = kSegmentIntersectOne;
    BuildSweepQueryCorners(query);
    TransformPoints(query->toWorld, query->frameCorners, query->frameCorners, 8);

    while (node != NULL) {
        hit = NULL;
        if (!(node->flags & ACTOR_FLAG_TABLE_ENTRY)) {
            if (node->flags & ACTOR_FLAG_FACE) {
                if (TestAabbAgainstFrustum(node, query->frameCorners)) {
                    hit = node;
                }
            } else {
                mesh = GetShapeTableFaceMeshes(g_scene->shapeTable, node->shapeIndex);
                if (mesh != NULL) {
                    do {
                        if ((mesh->flags & 0x20) && TestCornersAgainstBounds(node, query->frameCorners, &mesh->min, &mesh->max)) {
                            hit = node;
                            break;
                        }
                        mesh = mesh->faceMesh.next;
                    } while (mesh != NULL);
                } else {
                    switch (node->flags & ACTOR_FLAG_SHAPE_KIND_MASK) {
                    case 0:
                    case 1:
                        if (TestAabbAgainstFrustum(node, query->frameCorners)) {
                            hit = node;
                        }
                        break;
                    case 3:
                        if (TestSphereVsOrientedBoxNode(node, query->frameCorners)) {
                            hit = node;
                        }
                        break;
                    case 2:
                        BuildSweepQueryToLocal(query, kSegmentIntersectZero, kSegmentIntersectOne);
                        if (TestPointWithinScaledRadiusOfAabb(node, &query->frameMin, query->toLocal)) {
                            hit = node;
                        }
                        break;
                    }
                }
            }
        }
        next = node->resultNext;
        if (hit != NULL) {
            hit->resultNext = query->hits;
            query->hits = hit;
        }
        node = next;
    }
    return query->hits != NULL;
}

/* lbl_8029ED5C is read as 2 different roles by 2 different callers in this
 * cluster: TestPointVsActor's own "large 'no hit yet' sentinel"
 * (see game/FindNearestSteppableNodeY.c) and fn_800B6FE0's own "no
 * candidate yet"/init sentinel (same value AccumulateSweepAgainstFaceRecordList.c
 * writes into its own record's +0xc field; unread by fn_800B6FE0's own body
 * but kept for parity with the shared "record" scratch layout this whole
 * cluster reuses) - same global, both real uses. */

/* Where the segment `delta` from `start` crosses the horizontal plane
 * {0, ny, 0, d}, if it does so heading into the plane's front face. */
static inline s32 CrossesCapPlane(f32 ny, f32 d, Vec *delta, Vec *start, Vec *hit) {
    Plane plane;

    MakeCapPlane(&plane, ny, d);
    return CrossesPlane(&plane, delta, start, hit);
}

/**
 * @note Address: 0x800B66E0
 * @note Size: 0x32C
 * @note Match: 94.26% (fuzzy)
 *
 * Tests a segment (`record`'s own cached `self`/`other` positions,
 * `posA`/`posB` - see game/ResolveActorSweepCollision.c's own doc
 * comment for this shared `record`/`sweep` layout) against `node`'s own
 * capsule shape (a vertical cylinder with 2 flat disk caps at local
 * Y=`extentMax.y` (top) and Y=`extentMin.y` (bottom), radius from the
 * same `g_scene->0x4c` shape table lookup used throughout this
 * cluster). Dispatched from game/TestPointVsActor.c's own
 * type-3 (capsule) case.
 *
 * Builds `node`'s world-to-local matrix (BuildNodeWorldToLocalMtx) and transforms the
 * cached segment endpoints into `record+0xb8`/`record+0xc4` (posA/posB,
 * now in `node`-local space - X/Z distances below are relative to the
 * capsule's own central axis at local X=Z=0).
 *
 * Early-out: rejects immediately if both endpoints sit entirely above
 * the top cap's own padded Y-band (`extentMax.y - kCapBandSlack`) or
 * entirely below the bottom cap (`extentMin.y`).
 *
 * Two near-identical ray-vs-plane tests follow (real disasm confirms
 * these are algebraically equivalent to a clean closed-form parametric
 * plane intersection, `t = (planeY - posA.y) / segDelta.y`, once
 * `kBottomCapNormalY`'s role as a sign-flip constant is accounted for - the
 * paired-single form m2c can't decode was not chased byte-for-byte,
 * only its closed-form result):
 *   - top cap: only attempted if the segment moves downward
 *     (`segDelta.y <= 0`, i.e. can approach the top disk from above).
 *     Computes `t = (extentMax.y - posA.y) / segDelta.y`; if strictly
 *     inside (0,1), computes the hit point `posA + segDelta*t` and
 *     accepts if its local X/Z magnitude is within the capsule's own
 *     `radius + threshold`.
 *   - bottom cap: same idiom, only attempted if `segDelta.y >= 0`
 *     (moving upward), against `extentMin.y`.
 * If neither cap test commits, falls back to a direct "is `posB` itself
 * already inside the capsule" test: `posB`'s full 3D distance from the
 * local origin under `radius + threshold`, AND `posB.y` strictly inside
 * `(extentMin.y, extentMax.y)`.
 *
 * Real struct/field names beyond the confirmed offsets are unconfirmed.
 * NonMatching: the cap-plane crossings go through CrossesCapPlane (the
 * same plane-as-4-floats form as game/TestVerticalProbeVsActor.c),
 * with SubVec/ScaleAddVec/DotVec for the delta, hit point and |posB|^2.
 * threshold/topBand are read after the setup calls and posA/posB are
 * addressed off `record` at every use, as retail does. The Y bounds of the
 * final containment test are inclusive. Remaining gap: stack frame layout
 * (retail overlaps the plane and hit temporaries) and instruction
 * scheduling around the early-out.
 *
 * Found and fixed a real bug while landing this: game/TestPointVsActor.c's
 * own local `record` scratch buffer was undersized (0x1c bytes) for what
 * this function actually writes into it (posA/posB at +0xb8..+0xcf).
 */
s32 TestSegmentVsCapsuleNode(void *record, void *node) {
    Actor *n = (Actor *) node;
    u8 *rec = (u8 *) record;
    AlignedMtx44 mtx;
    f32 threshold;
    f32 topBand;
    f32 radiusPlusThresh;
    f32 radiusSq;
    Vec delta;
    Vec hit;

    BuildNodeWorldToLocalMtx(mtx.m, node);
    TransformPoints(mtx.m, rec + 0xb8, rec + 0x28, 2);

    /* threshold/topBand deliberately read fresh here, AFTER the 2 setup
     * calls above, and posA/posB addressed directly off `rec` at every
     * use rather than through pointer locals, as retail does. */
    threshold = *(f32 *) (rec + 4);
    topBand = n->extentMax.y - kCapBandSlack;

    if (((*(f32 *) (rec + 0xc8) - threshold) > topBand && (*(f32 *) (rec + 0xbc) - threshold) > topBand) ||
        ((*(f32 *) (rec + 0xc8) + threshold) < n->extentMin.y && (*(f32 *) (rec + 0xbc) + threshold) < n->extentMin.y)) {
        return 0;
    }

    SubVec(&delta, (Vec *) (rec + 0xc4), (Vec *) (rec + 0xb8));
    radiusPlusThresh = g_scene->shapeTable->entries[n->shapeIndex].shape->radius + threshold;

    radiusSq = radiusPlusThresh * radiusPlusThresh;

    if (CrossesCapPlane(kSegmentIntersectOne, -n->extentMax.y, &delta, (Vec *) (rec + 0xb8), &hit) &&
        (hit.x * hit.x + hit.z * hit.z) < radiusSq) {
        return 1;
    }

    if (CrossesCapPlane(kBottomCapNormalY, n->extentMin.y, &delta, (Vec *) (rec + 0xb8), &hit) &&
        (hit.x * hit.x + hit.z * hit.z) < radiusSq) {
        return 1;
    }

    if (DotVec((Vec *) (rec + 0xc4), (Vec *) (rec + 0xc4)) < radiusSq) {
        f32 posBy = *(f32 *) (rec + 0xc8);

        if (posBy <= n->extentMax.y && posBy >= n->extentMin.y) {
            return 1;
        }
    }

    return 0;
}

/**
 * @note Address: 0x800B6A0C
 * @note Size: 0x388
 * @note Match: 73.90% (fuzzy)
 *
 * Tests a segment (`record`'s cached `posA`/`posB`, see
 * game/ResolveActorSweepCollision.c's own doc comment for this shared
 * `record`/`sweep` layout) against a collision face mesh. Dispatched
 * from TestPointVsActor both for face-flagged nodes (`shape`
 * passed as NULL: uses `node`'s own shape) and for each mesh of a shape
 * table entry's face mesh chain (`shape` passed directly).
 *
 * Builds `node`'s world-to-local matrix (BuildNodeWorldToLocalMtx), transforms the
 * segment endpoints into `record+0xb8`/`record+0xc4` (posA/posB), caches
 * their delta at `record+0xa0..0xa8` (the same field
 * game/ResolveActorSweepCollision.c's own doc comment calls `faceDelta`),
 * then runs an early-out plane/AABB clip via the already-landed
 * game/ClipSegmentAgainstAabbPlanes.c.
 *
 * Walks every face of the mesh
 * (same normal/face co-iteration idiom as game/TestSweepVsFaceMesh.c/
 * game/AccumulateSweepAgainstFaceRecordList.c). For each face:
 *   - rejects the face if `dot(posA - vtx0, normal) < 0` or
 *     `dot(posB - vtx0, normal) > threshold` (`record`'s own `+0x4`
 *     field) - `vtx0` is the face's own first listed vertex, same
 *     shared-`vtx0`-for-both-tests convention as
 *     game/TestSweepVsFacePlaneAndPolygonWithThreshold.c.
 *   - otherwise projects `posB` onto the face plane along its own
 *     normal (`posB + normal * -dotB`) and runs the SAME dominant-
 *     axis-drop point-in-polygon edge test as
 *     game/TestSweepVsFacePlaneAndPolygonWithThreshold.c (shared
 *     `lbl_8029BDB8` axis table, same cross-product-per-edge loop, same
 *     `kSegmentIntersectEpsilon` tolerance) against the PROJECTED point
 *     rather than a moving sweep.
 *   - on a full pass, sets `record->0x08 = node` (the same "winner node"
 *     field game/ResolveActorSweepCollision.c/game/TestPointVsActor.c
 *     both use) and marks a running hit flag - processing continues
 *     through every remaining face rather than returning early.
 *
 * Real struct/field names beyond the confirmed offsets are unconfirmed.
 * NonMatching: the deltas, dots and the plane projection use the PsVec
 * helpers (SubVec/DotVec/ScaleAddVec) as retail's paired-single code does.
 * Remaining gap: retail keeps fewer saved GPRs (stw r29-r31, no stmw) and
 * spills the last-vertex coordinates through the stack inside the edge loop.
 */
s32 TestSegmentVsFaceNode(void *record, void *node, ShapeRecord *shape) {
    Actor *n = (Actor *) node;
    u8 *rec = (u8 *) record;
    AlignedMtx44 mtx;
    Vec *vertices, *faceNormal;
    u16 *face;
    u16 faceCount;
    s32 hit = 0;
    s32 i;

    if (shape == NULL) {
        shape = g_scene->shapeTable->entries[n->shapeIndex].shape;
    }

    BuildNodeWorldToLocalMtx(mtx.m, node);
    TransformPoints(mtx.m, rec + 0xb8, rec + 0x28, 2);
    SubVec((Vec *) (rec + 0xa0), (Vec *) (rec + 0xc4), (Vec *) (rec + 0xb8));

    if (!ClipSegmentAgainstAabbPlanes(node, rec + 0xb8, rec + 0xc4)) {
        return 0;
    }

    vertices = shape->faceMesh.vertices;
    faceNormal = vertices + shape->faceMesh.vertexCount;
    face = (u16 *) (faceNormal + shape->faceMesh.normalCount);
    faceCount = shape->faceMesh.faceCount;

    for (i = 0; i < faceCount; i++) {
        u16 vtxCount = face[0];
        u16 *idxArr = face + 1;
        f32 *normal = &faceNormal->x;
        f32 *vtx0 = &vertices[idxArr[0]].x;
        Vec delta;
        f32 dotA;
        s32 faceHit = 0;

        SubVec(&delta, (Vec *) (rec + 0xb8), (Vec *) vtx0);
        dotA = DotVec(&delta, (Vec *) normal);

        if (!(dotA < kSegmentIntersectZero)) {
            f32 dotB;

            SubVec(&delta, (Vec *) (rec + 0xc4), (Vec *) vtx0);
            dotB = DotVec(&delta, (Vec *) normal);

            if (!(dotB > *(f32 *) (rec + 4))) {
                f32 ax = fabsf(normal[0]);
                f32 ay = fabsf(normal[1]);
                f32 az = fabsf(normal[2]);
                s32 axis, axisA, axisB;
                Vec proj;
                f32 lastA, lastB;
                u16 lastIdx;
                f32 *lastVtx;
                s32 j;

                ScaleAddVec(&proj, (Vec *) normal, -dotB, (Vec *) (rec + 0xc4));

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

                lastIdx = idxArr[vtxCount - 1];
                lastVtx = &vertices[lastIdx].x;
                lastB = lastVtx[axisB];
                lastA = lastVtx[axisA];

                faceHit = 1;
                for (j = 0; j < vtxCount; j++) {
                    f32 *vtx = &vertices[idxArr[j]].x;
                    f32 curB = vtx[axisB];
                    f32 curA = vtx[axisA];
                    f32 edgeB = curB - lastB;
                    f32 edgeA = curA - lastA;
                    f32 cross = edgeB * ((&proj.x)[axisA] - lastA) - edgeA * ((&proj.x)[axisB] - lastB);

                    if (cross > kSegmentIntersectEpsilon) {
                        faceHit = 0;
                        break;
                    }
                    lastB = curB;
                    lastA = curA;
                }
            }
        }

        if (faceHit) {
            *(void **) (rec + 8) = node;
            hit = 1;
        }

        faceNormal++;
        face += vtxCount + 1;
    }

    return hit != 0;
}

/**
 * @note Address: 0x800B6D94
 * @note Size: 0x24C
 *
 * Tests whether the point `pos`, padded by `threshold`, touches `node`.
 * Fills the shared segment record (self, threshold, the segment from
 * self's position at +0x38 to `pos`) that TestSegmentVsFaceNode and
 * TestSegmentVsCapsuleNode read, then:
 * - flag 0x80 (a face node): `TestSegmentVsFaceNode(record, node, NULL)`.
 * - a face mesh chain (`GetShapeTableFaceMeshes`): tests each
 *   mesh flagged 0x20 with `TestSegmentVsFaceNode(record, node, mesh)`,
 *   returning 1 on the first hit and 0 when none hits. Unlike
 *   PushSweepEndOutOfNode, a failed walk never falls through to the type tests.
 * - otherwise, by the 2-bit type in `flags`:
 *   - 0/1 (box): transforms the segment into node space
 *     (BuildNodeWorldToLocalMtx + TransformPoints) and tests `pos`'s
 *     local position against the extents, padded by `threshold`.
 *   - 2 (sphere): `|node->pos - pos|^2 < (radius * node->scale.x +
 *     threshold)^2`, with `radius` the node's shape's.
 *   - 3 (capsule): `TestSegmentVsCapsuleNode(record, node)`.
 */
s32 TestPointVsActor(void *self, void *node, f32 *pos, f32 threshold) {
    Actor *n = (Actor *) node;
    /* The full 0x160-byte record ResolveActorSweepCollision uses; retail's
     * 0x1C0-byte frame only fits that size, though this function touches
     * no more than +0xCF of it. */
    u8 record[0x160] __attribute__((aligned(4)));
    ShapeRecord *mesh;

    *(void **) (record + 0x00) = self;
    *(f32 *) (record + 0x04) = threshold;
    /* The segment from self's position to `pos`, read by both segment
     * tests and by the box case's TransformPoints. */
    *(Vec *) (record + 0x28) = *(Vec *) ((u8 *) self + 0x38);
    *(Vec *) (record + 0x34) = *(Vec *) pos;
    *(s32 *) (record + 0x08) = 0;
    *(f32 *) (record + 0x0c) = lbl_8029ED5C;
    *(f32 *) (record + 0x10) = kSegmentIntersectZero;
    *(f32 *) (record + 0x14) = kSegmentIntersectZero;
    *(f32 *) (record + 0x18) = kSegmentIntersectZero;

    if (n->flags & 0x80) {
        return TestSegmentVsFaceNode(record, node, NULL);
    }

    mesh = GetShapeTableFaceMeshes(g_scene->shapeTable, n->shapeIndex);
    if (mesh != NULL) {
        do {
            if ((mesh->flags & 0x20) &&
                TestSegmentVsFaceNode(record, node, mesh) != 0) {
                return 1;
            }
            mesh = mesh->faceMesh.next;
        } while (mesh != NULL);
    } else {
        switch (n->flags & 3) {
        case 0:
        case 1: {
            u8 mtx[0x40];
            /* Transforms both segment endpoints into +0xB8/+0xC4; only
             * `pos`'s local position is tested. */
            Vec *localPos = (Vec *) (record + 0xc4);

            BuildNodeWorldToLocalMtx(mtx, node);
            TransformPoints(mtx, record + 0xb8, record + 0x28, 2);

            if ((localPos->x + *(f32 *) (record + 0x04)) < n->extentMin.x ||
                (localPos->x - *(f32 *) (record + 0x04)) > n->extentMax.x ||
                (localPos->y + *(f32 *) (record + 0x04)) < n->extentMin.y ||
                (localPos->y - *(f32 *) (record + 0x04)) > n->extentMax.y ||
                (localPos->z + *(f32 *) (record + 0x04)) < n->extentMin.z ||
                (localPos->z - *(f32 *) (record + 0x04)) > n->extentMax.z) {
                return 0;
            }
            return 1;
        }
        case 3:
            return TestSegmentVsCapsuleNode(record, node);
        case 2: {
            ShapeRecord *shape = g_scene->shapeTable->entries[n->shapeIndex].shape;
            f32 distSq = SquareDistVec(&n->pos, (Vec *) (record + 0x34));
            f32 radius = shape->radius * n->scale.x + *(f32 *) (record + 0x04);

            s32 hit;

            if (distSq < radius * radius) {
                hit = 1;
            } else {
                hit = 0;
            }
            return hit;
        }
        }
    }
    return 0;
}

 /* half-width scale factor multiplied against `threshold` to pad the octree range
                           * query box on every axis - unconfirmed real value. */

/**
 * @note Address: 0x800B6FE0
 * @note Size: 0x348
 * @note Match: 73.83% (fuzzy)
 *
 * NonMatching (unchanged by this file's own fusion): prologue shape
 * itself differs (retail uses a plain fixed `stwu` frame, this compile
 * uses a dynamic stack-realignment prologue - `clrlwi`/`subfic`/`stwux`),
 * cascading through the whole function - already far from a close match,
 * not chased further.
 *
 * Collects every `Actor` within `threshold` of the segment from
 * `actor`'s own cached position (`actor+0x38`, the same AABB-shaped
 * record layout as `Actor` itself - `extentMin`@0x20/`extentMax`@0x2c/
 * `pos`@0x38) to `*pos`, returning them spliced into a singly-linked
 * result list via each node's own `resultNext` field (same convention as
 * every other search in this cluster).
 *
 * Builds an axis-aligned query box from `actor`'s own `pos +/- extentMin/
 * extentMax`, padded by `threshold * kSweepTwo` on every axis, and
 * range-queries the world octree (`g_scene->poolNodeListHead`) via
 * the already-landed `QueryCollisionTreeRange` (mask `0x104`). Walks the
 * returned candidate chain (NOT the octree's own sibling `next` - the
 * `resultNext` field QueryCollisionTreeRange already spliced), skipping
 * `actor`'s own node (pointer-identity self-exclusion) and any node with
 * `ACTOR_FLAG_TABLE_ENTRY` set.
 *
 * Populates a shared "record" scratch (same layout as the sibling
 * `TestSegmentVsFaceNode`/`TestSegmentVsCapsuleNode` callees expect: +0
 * self, +4 threshold, +8 winner-node out slot, +0x28/+0x34 the raw
 * world-space point pair `actor->pos`/`*pos`) once up front, then per
 * candidate:
 *   - `ACTOR_FLAG_FACE` nodes: `TestSegmentVsFaceNode(record,
 *     node, NULL)` (uses `node`'s own shape).
 *   - otherwise, looks up `node`'s face mesh chain via
 *     `GetShapeTableFaceMeshes(g_scene->shapeTable, node->
 *     shapeIndex)`; if one exists, walks it (`faceMesh.next`),
 *     testing each mesh whose flags have bit `0x20` set via
 *     `TestSegmentVsFaceNode(record, node, mesh)`, stopping at the first
 *     hit.
 *   - otherwise dispatches on `node->flags & 3` (same box/quad(0-1),
 *     sphere(2), capsule(3) convention as `TestVerticalProbeVsActor`):
 *     types 0/1 build `node`'s world-to-local matrix and transform the
 *     stashed point pair into `record+0xb8`/`record+0xc4`, then test
 *     whether the local-space `*pos` point (posB, `record+0xc4`) falls
 *     within `node`'s own `extentMin/extentMax` padded by `threshold` on
 *     each axis (a simple point-vs-padded-AABB test, `posA`/`actor->pos`
 *     is transformed too but never read back); type 3 forwards straight
 *     to `TestSegmentVsCapsuleNode`; type 2 runs the same inline
 *     `radius*node->scale.x + threshold` XZ-distance sphere test as this
 *     cluster's other type-2 branches (`TestVerticalProbeVsActor`),
 *     using the node's own world `pos`/point B directly (no local-space
 *     transform needed for a sphere).
 *
 * On any hit, splices `node` onto the accumulating result list (via
 * `resultNext`) and continues to the next candidate (no early return -
 * every matching candidate in the queried box is collected).
 *
 * `node`/`actor` are now real `Actor *`/offset-cast pointers per
 * this cluster's established conventions (see include/game/Actor.h).
 * The record's +0x10 delta (`*pos - actor->pos`) is cached up front, as the
 * sibling tests expect. NonMatching: the shape-kind switch follows retail's
 * block order (box, capsule, sphere); the remaining gap is register
 * allocation and the order of the box-overlap compares.
 */
Actor *fn_800B6FE0(void *actor, Vec *pos, f32 threshold) {
    u8 *a = (u8 *) actor;
    f32 pad = kSweepTwo * threshold;
    f32 boxMax[3];
    f32 boxMin[3];
    Actor *node;
    Actor *result = NULL;
    Mtx44 mtx;
    u8 record[0xd0];

    boxMin[0] = *(f32 *) (a + 0x38) + *(f32 *) (a + 0x20) - pad;
    boxMin[1] = *(f32 *) (a + 0x3c) + *(f32 *) (a + 0x24) - pad;
    boxMin[2] = *(f32 *) (a + 0x40) + *(f32 *) (a + 0x28) - pad;
    boxMax[0] = *(f32 *) (a + 0x38) + *(f32 *) (a + 0x2c) + pad;
    boxMax[1] = *(f32 *) (a + 0x3c) + *(f32 *) (a + 0x30) + pad;
    boxMax[2] = *(f32 *) (a + 0x40) + *(f32 *) (a + 0x34) + pad;

    node = QueryCollisionTreeRange(
        g_scene->poolNodeListHead, boxMin, boxMax, 0x104);
    if (node == NULL) {
        return NULL;
    }

    *(void **) (record + 0x00) = actor;
    *(f32 *) (record + 0x04) = threshold;
    *(void **) (record + 0x08) = NULL;
    *(f32 *) (record + 0x0c) = lbl_8029ED5C;
    SubVec((Vec *) (record + 0x10), pos, (Vec *) (a + 0x38));
    *(Vec *) (record + 0x28) = *(Vec *) (a + 0x38);
    *(f32 *) (record + 0x34) = pos->x;
    *(f32 *) (record + 0x38) = pos->y;
    *(f32 *) (record + 0x3c) = pos->z;

    while (node != NULL) {
        Actor *next = node->resultNext;
        s32 hit = 0;

        if ((void *) node != actor) {
            u32 flags = node->flags;

            if (flags & ACTOR_FLAG_TABLE_ENTRY) {
                /* excluded entirely */
            } else if (flags & ACTOR_FLAG_FACE) {
                hit = TestSegmentVsFaceNode(record, node, NULL);
            } else {
                ShapeRecord *mesh = GetShapeTableFaceMeshes(g_scene->shapeTable, node->shapeIndex);

                if (mesh != NULL) {
                    while (mesh != NULL) {
                        if (mesh->flags & 0x20) {
                            hit = TestSegmentVsFaceNode(record, node, mesh);
                        }
                        if (hit != 0) {
                            break;
                        }
                        mesh = mesh->faceMesh.next;
                    }
                } else {
                    switch (flags & ACTOR_FLAG_SHAPE_KIND_MASK) {
                    case 0:
                    case 1:
                        BuildNodeWorldToLocalMtx(mtx, node);
                        TransformPoints(mtx, record + 0xb8, record + 0x28, 2);

                        hit = 1;
                        if (*(f32 *) (record + 0xc4) + threshold < node->extentMin.x) {
                            hit = 0;
                        } else if (*(f32 *) (record + 0xc4) - threshold > node->extentMax.x) {
                            hit = 0;
                        } else if (*(f32 *) (record + 0xc8) + threshold < node->extentMin.y) {
                            hit = 0;
                        } else if (*(f32 *) (record + 0xc8) - threshold > node->extentMax.y) {
                            hit = 0;
                        } else if (*(f32 *) (record + 0xcc) + threshold < node->extentMin.z) {
                            hit = 0;
                        } else if (*(f32 *) (record + 0xcc) - threshold > node->extentMax.z) {
                            hit = 0;
                        }
                        break;
                    case 3:
                        hit = TestSegmentVsCapsuleNode(record, node);
                        break;
                    case 2: {
                        ShapeRecord *shape = g_scene->shapeTable->entries[node->shapeIndex].shape;
                        f32 radius = shape->radius;
                        f32 paddedRadius = radius * node->scale.x + threshold;

                        hit = (SquareDistVec(&node->pos, pos) < (paddedRadius * paddedRadius)) ? 1 : 0;
                        break;
                    }
                    }
                }
            }
        }

        if (hit) {
            node->resultNext = result;
            result = node;
        }
        node = next;
    }

    return result;
}

/**
 * @note Address: 0x800B7328
 * @note Size: 0x3A0
 * @note Match: 94.94% (fuzzy)
 *
 * Whether a sweep from `from` to `to`, `radius` thick, touches any node near
 * `self`. The nodes whose bounds overlap `self`'s own box (padded by
 * kCollisionQueryPad, mask 4) are walked, `self` skipped, and each tested by what
 * it is: a render slot with static mesh records against the mesh
 * (TestSweepVsStaticMeshEntry); a face node, or a node with face meshes
 * flagged 0x20, against its faces (TestSegmentVsFaceNode); otherwise by its
 * shape kind - a box (the points taken into its frame must be within
 * `radius` of its extents), a sphere (the node's distance from `to`
 * within its scaled shape radius plus `radius`) or a capsule
 * (TestSegmentVsCapsuleNode). The first node touched goes to `hitNode`.
 *
 * NonMatching: register numbering (retail keeps self, hitNode, from and to in
 * r25-r28 in that order).
 */
s32 FindNodeHitBySweep(Actor *self, Actor **hitNode, Vec *from, Vec *to, f32 radius) {
    SweepQueryContext sweep;
    Mtx44 mtx;
    f32 boxMax[3];
    f32 boxMin[3];
    Actor *node;
    ShapeRecord *mesh;

    boxMin[0] = self->pos.x + self->extentMin.x - kCollisionQueryPad;
    boxMin[1] = self->pos.y + self->extentMin.y - kCollisionQueryPad;
    boxMin[2] = self->pos.z + self->extentMin.z - kCollisionQueryPad;
    boxMax[0] = self->pos.x + self->extentMax.x + kCollisionQueryPad;
    boxMax[1] = self->pos.y + self->extentMax.y + kCollisionQueryPad;
    boxMax[2] = self->pos.z + self->extentMax.z + kCollisionQueryPad;

    node = QueryCollisionTreeRange(g_scene->poolNodeListHead, boxMin, boxMax, 4);
    if (node == NULL) {
        return 0;
    }

    sweep.self = self;
    sweep.threshold = radius;
    sweep.srcPoints[0] = *from;
    sweep.srcPoints[1] = *to;
    sweep.winnerNode = NULL;
    sweep.bestFraction = lbl_8029ED5C;
    SubVec(&sweep.delta0, to, from);

    for (; node != NULL; node = node->resultNext) {
        if (node == self) {
            continue;
        }
        if (node->treeState == 4 && (((RenderSlotExtraData *) node->extraData)->link->flags & 1)) {
            if (TestSweepVsStaticMeshEntry(&sweep, node, ((RenderSlotExtraData *) node->extraData)->link)) {
                *hitNode = node;
                return 1;
            }
            continue;
        }
        if (node->flags & ACTOR_FLAG_TABLE_ENTRY) {
            continue;
        }
        if (node->flags & ACTOR_FLAG_FACE) {
            if (TestSegmentVsFaceNode(&sweep, node, NULL)) {
                *hitNode = node;
                return 1;
            }
            continue;
        }
        mesh = GetShapeTableFaceMeshes(g_scene->shapeTable, node->shapeIndex);
        if (mesh != NULL) {
            do {
                if ((mesh->flags & 0x20) && TestSegmentVsFaceNode(&sweep, node, mesh)) {
                    *hitNode = node;
                    return 1;
                }
                mesh = mesh->faceMesh.next;
            } while (mesh != NULL);
            continue;
        }
        switch (node->flags & ACTOR_FLAG_SHAPE_KIND_MASK) {
        case 0:
        case 1: {
            BOOL inside;

            BuildNodeWorldToLocalMtx(mtx, node);
            TransformPoints(mtx, sweep.transformedPoints, sweep.srcPoints, 2);
            if (sweep.transformedPoints[1].x + sweep.threshold < node->extentMin.x
                || sweep.transformedPoints[1].x - sweep.threshold > node->extentMax.x
                || sweep.transformedPoints[1].y + sweep.threshold < node->extentMin.y
                || sweep.transformedPoints[1].y - sweep.threshold > node->extentMax.y
                || sweep.transformedPoints[1].z + sweep.threshold < node->extentMin.z
                || sweep.transformedPoints[1].z - sweep.threshold > node->extentMax.z) {
                inside = FALSE;
            } else {
                inside = TRUE;
            }
            if (inside) {
                *hitNode = node;
                return 1;
            }
            break;
        }
        case 3:
            if (TestSegmentVsCapsuleNode(&sweep, node)) {
                *hitNode = node;
                return 1;
            }
            break;
        case 2: {
            f32 reach = g_scene->shapeTable->entries[node->shapeIndex].shape->radius * node->scale.x + sweep.threshold;

            if (SquareDistVec(&node->pos, &sweep.srcPoints[1]) < reach * reach) {
                *hitNode = node;
                return 1;
            }
            break;
        }
        }
    }
    return 0;
}

 /* was fn_801404E0, now landed - see game/TransformPoint.c */

/**
 * @note Address: 0x800B76C8
 * @note Size: 0x148
 * @note Match: 83.45% (fuzzy)
 *
 * `b`'s own `+0x3c` field (Y) must lie within `a`'s Y band,
 * `[a->0x24 + a->0x3c, a->0x30 + a->0x3c]` (returns 0 immediately if it is
 * above the top or below the bottom). Builds a matrix from `a` via
 * BuildNodeWorldToLocalMtx and transforms `b+0x38` through it via the
 * 3-arg TransformPoint into a local point. `a`'s shape is a collision face
 * mesh (same normal/face co-iteration idiom as
 * AccumulateSweepAgainstFaceRecordList.c/TestSweepVsFaceMesh.c). For each face,
 * dot-products the delta from the face's first vertex to the point against
 * the face normal (SubVec/DotVec) - if the result is negative for even one
 * face, returns 0 immediately. Returns 1 only if every face's dot is
 * non-negative.
 *
 * NonMatching: control flow and field offsets match; the remaining gap is
 * register allocation and the counted loop retail uses for the face walk.
 */
s32 TestPointInsideConvexFaceRegion(void *a, void *b) {
    Actor *a1 = (Actor *) a;
    Actor *b1 = (Actor *) b;
    ShapeTable *table = g_scene->shapeTable;
    u16 idx = a1->shapeIndex;
    ShapeRecord *shape = table->entries[idx].shape;
    f32 hiThresh = a1->extentMax.y;
    f32 base = a1->pos.y;
    f32 val = b1->pos.y;
    Vec *vertices, *faceNormal;
    u16 *face;
    Vec pt;
    AlignedMtx44 mtx;
    s32 i, count;

    if (val > hiThresh + base) {
        return 0;
    }
    if (val < a1->extentMin.y + base) {
        return 0;
    }

    BuildNodeWorldToLocalMtx(mtx.m, a1);
    TransformPoint(&pt, &b1->pos, mtx.m);

    vertices = shape->faceMesh.vertices;
    faceNormal = vertices + shape->faceMesh.vertexCount;
    face = (u16 *) (faceNormal + shape->faceMesh.normalCount);

    count = shape->faceMesh.faceCount;
    for (i = 0; i < count; i++) {
        Vec delta;

        SubVec(&delta, &pt, &vertices[face[1]]);
        if (DotVec(&delta, faceNormal) < kSegmentIntersectZero) {
            return 0;
        }

        {
            u16 len = *face;
            faceNormal++;
            face += len + 1;
        }
    }

    return 1;
}

/* Deferred codegen emits functions in reverse source order, so the helpers
 * are defined first to land after Query, as in retail. Query inlines both
 * (and itself, two levels deep); the deepest copy calls them out of line. */
#pragma defer_codegen on

/**
 * @note Address: 0x800B7B4C
 * @note Size: 0xC8
 * @note Match: 100.00% (fuzzy)
 *
 * Whether `node`'s bounds, as resolved by ResolveNodeAabb, overlap the box
 * [boxMin, boxMax].
 */
BOOL TestActorAabbOverlap(Actor *node, f32 *boxMin, f32 *boxMax) {
    f32 minSeed = lbl_8029ED5C;
    f32 maxSeed = lbl_8029ED58;
    Vec min;
    Vec max;

    min.z = min.y = min.x = minSeed;
    max.z = max.y = max.x = maxSeed;
    ResolveNodeAabb(node, &min, &max);
    return !(boxMax[0] < min.x || boxMin[0] > max.x || boxMax[1] < min.y || boxMin[1] > max.y ||
             boxMax[2] < min.z || boxMin[2] > max.z);
}

/**
 * @note Address: 0x800B7B3C
 * @note Size: 0x10
 * @note Match: 100.00% (fuzzy)
 */
BOOL IsActorCollisionEnabled(Actor *node) {
    return (node->flags & ACTOR_FLAG_DISABLED) == 0;
}

/**
 * @note Address: 0x800B7810
 * @note Size: 0x32C
 * @note Match: 100.00% (fuzzy)
 *
 * Collects every enabled node at or below the sibling chain `node` whose
 * flags share a bit with `mask` (0 = any) and whose bounds overlap the box.
 * Branches (tree state 2) contribute their matching descendants, leaves
 * themselves (with ACTOR_FLAG_HIT_MARK cleared). Returns the result
 * list, linked through resultNext.
 */
Actor *QueryCollisionTreeRange(Actor *node, f32 *boxMin, f32 *boxMax, s32 mask) {
    Actor *result = NULL;

    while (node != NULL) {
        if (IsActorCollisionEnabled(node) && (!mask || (node->flags & mask)) &&
            TestActorAabbOverlap(node, boxMin, boxMax)) {
            if (node->treeState == 2) {
                Actor *sub = QueryCollisionTreeRange(node->child, boxMin, boxMax, mask);
                Actor *head;
                Actor *tail;

                /* Permuter-found: the head/tail copies only steer register
                 * allocation (retail keeps the head in its own register and
                 * walks the tail in another); no confirmed basis in source. */
                tail = head = sub;
                if (sub != NULL) {
                    Actor *last = tail;

                    while (last->resultNext != NULL) {
                        last = last->resultNext;
                    }
                    last->resultNext = result;
                    result = head;
                }
            } else {
                node->resultNext = result;
                result = node;
                node->flags &= ~ACTOR_FLAG_HIT_MARK;
            }
        }
        node = node->next;
    }
    return result;
}
