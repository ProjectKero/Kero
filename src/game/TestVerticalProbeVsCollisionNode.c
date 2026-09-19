#include <dolphin/types.h>
#include "game/CollisionNode.h"
#include "game/TransformPoint.h"
#include "game/TransformPoints.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/PSMathAsm.h"
#include "game/ActorManager.h"
#include "game/AlignedMtx44.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 kSegmentIntersectEpsilon; /* small positive epsilon, 1e-7f */
extern const f32 kSegmentIntersectZero; /* 0.0f */
extern const f32 kSegmentIntersectOne; /* 1.0f - see game/ResolveSweepVsQuadFootprint.c's own
                                         * comment for the shared-address history; here it is
                                         * confirmed to be a genuine 1.0f used both as the lower
                                         * probe's Y offset and as a plane-normal/fraction-bound
                                         * constant. */
extern const f32 kHalf; /* 0.5f */
extern const f32 kRsqrtNRCoeffs; /* real {3.0f, 0.5f} pair, see game/Vec3NormalizeH.c */

/* not independently landed - real signature/behavior unconfirmed. Called
 * here a 2nd time right before the final world-space commit, mirroring
 * game/ResolveActorSweepCollision.c's own identical (mtx, node) re-derive-transform call
 * right after a face hit - presumably produces the inverse/reverse
 * transform needed to map the local-space hit point this function solves
 * for back out to world space. */

/**
 * @note Address: 0x800B3F90
 * @note Size: 0x558
 * @note Match: 48.19% (fuzzy)
 *
 * A 4-way shape test dispatched on `node`'s own low 2 flag bits (`node->
 * 0x10 & 3`). `node` is the same AABB+position record family used
 * throughout this cluster (flags @0x10, shapeIndex @0x14, extents min
 * @0x20/0x24/0x28 and max @0x2c/0x30/0x34, position @0x38/0x3c/0x40 - see
 * game/ResolveActorSweepCollision.c's own driver comment for the confirmed field layout).
 * `unused` is a genuine pointer at both call sites found so far (still
 * inside an unclaimed function, `auto_01_800114F4_text.s`) but is never
 * read anywhere in this function's own body - kept only for signature
 * parity with however that (not yet identified) caller's shape-test table
 * is shaped. `pos` is the point being tested; `out` receives the
 * world-space contact point on a hit, and doubles as SCRATCH storage for
 * the local-space candidate point while it's being tested - confirmed via
 * full instruction cross-check against ground-truth disasm: `out` is
 * written with the local-space hit point immediately after a successful
 * fraction solve, read back from `out` by the box-footprint/circle-radius
 * tests, then overwritten again in place with the final world-space point
 * via `TransformPoint(out, out, mtx)`. Types 0/1/3 guard this write with a
 * `out != NULL` check (skipping only the write, hit is still accepted);
 * type 2's own tail has NO such guard (unconditional write) - a genuine,
 * confirmed asymmetry between the two code shapes, not an omission in
 * this port. `threshold` extends the probe upward.
 *
 * Builds `node`'s own local-space matrix (`BuildNodeWorldToLocalMtx`) and transforms 2
 * vertical probe points - `(pos.x, pos.y+threshold, pos.z)` and
 * `(pos.x, pos.y-kSegmentIntersectOne, pos.z)` - into it via `TransformPoints`,
 * computes the local-space segment delta (posA_local - posB_local, posA
 * being the lower probe) ONCE as real Gekko paired-single register values
 * that stay resident (never reloaded from memory) for the rest of the
 * function - confirmed via ground-truth disasm: the SAME physical
 * registers holding delta/posB are read directly by the type-2 branch far
 * below, with zero intervening writes to them along that control path -
 * then dispatches by `node`'s 2-bit type field:
 *
 * - Types 0/1/3 (each with its OWN physically-duplicated copy of this
 *   solve - retail duplicates the whole ~25-instruction block once per
 *   case instead of sharing it behind a runtime branch, a real structural
 *   fact confirmed via full instruction cross-check, not a redundant
 *   simplification opportunity): solves for the fraction `t` along the
 *   probe segment where it crosses `node`'s local Y boundary
 *   (`node->0x30`), via a genuine dot product of `delta`/`posB` against a
 *   local plane-normal-shaped constant array `{kSegmentIntersectZero,
 *   kSegmentIntersectOne, kSegmentIntersectZero}` (the same
 *   `PS_DOT_MADD_SUM0` paired-single fold idiom used throughout this
 *   cluster - this dot-against-(0,1,0) shape is how retail extracts a
 *   single lane (Y) out of an already-packed paired register without a
 *   dedicated lane-extract instruction). Rejects a near-zero or
 *   wrong-sign denominator, requires `0 < t < kSegmentIntersectOne`. On
 *   success, writes the interpolated local-space hit point directly into
 *   `*out` via `ps_madds0`+`psq_st`, then:
 *   - type 3: accepts if the hit point's local XZ falls within `node`'s
 *     own shape radius (`g_actorManager->0x4c[node->shapeIndex]`'s
 *     `+8`-pointed-to shape data's `+0x1c` field) of the local origin - a
 *     circle-footprint containment test, same shape-data lookup idiom as
 *     game/ResolveSweepVsCapsuleNode.c's own `shapeData->0x1c` radius field.
 *   - types 0/1: accepts if the hit point's local XZ falls inside
 *     `node`'s own AABB top-face footprint (4 XZ corners built directly
 *     from `node`'s min/max extents at its local top, `node->0x30`) via
 *     the standard 4-edge cross-product convex-quad test, same idea as
 *     game/ResolveSweepVsQuadFootprint.c's quad footprint but built straight from the
 *     AABB fields instead of an external shape query. Retail implements
 *     this as a partial-increment-counter form capped by short-circuit
 *     exits (2 unrolled edges per outer loop iteration, a branchless
 *     `count>=4` compare at the end) - reproduced here as a plain
 *     equivalent 4-edge loop, fully confirmed behaviorally identical (any
 *     single failing edge fails the whole test either way); NOT chased to
 *     the exact unrolled/branchless instruction shape given the scale of
 *     everything else already rewritten this pass.
 * - Type 2 (own branch, no fraction pre-solve, reached directly off the
 *   top-level dispatch): builds `node`'s AABB center, offsets by `node`'s
 *   own position to get a world-space sphere center, and runs a standard
 *   ray-vs-sphere discriminant test of the probe direction against that
 *   center from `posB_local`, using the same `shapeData->0x1c` radius
 *   field (no `threshold` added, unlike game/ResolveSweepVsCapsuleNode.c's own capsule
 *   test). `disc = lenSq*(radius^2 - distSq) + dot^2` (NOTE: unlike an
 *   earlier pass's claim, `distSq` carries NO extra +1.0 homogeneous-w
 *   bias, and the fraction-solve's plane evaluation carries no extra
 *   -1.0 either - re-traced instruction-by-instruction from ground-truth
 *   disasm this pass: every `psq_l ...,1,0` scalar-load's 1.0 filler lane
 *   is provably discarded by the specific `ps_sum0`/`ps_madd` lane
 *   selected at each fold, never read into the final scalar result. An
 *   earlier doc comment's "+1.0f"/"-1.0f" claims for this function were
 *   re-checked and found to not match the real instruction semantics -
 *   see [[kero_asm_fallback_claims_go_stale]] for why a stale claim like
 *   this needs re-testing, not defending).
 *   On `disc >= 0`, solves the near root via a real 3x Newton-Raphson
 *   `ps_rsqrte` refine of `disc` (the same `kRsqrtNRCoeffs` `{3.0f,0.5f}`
 *   idiom as game/Vec3NormalizeH.c, but iterated 3 times and finished by
 *   multiplying the refined reciprocal back by `disc` to get `sqrtf(disc)`
 *   itself, the classic `x*rsqrt(x)=sqrt(x)` trick - instead of a library
 *   `sqrtf` call) `t = (dot - sqrt(disc)) / lenSq` and accepts if
 *   `t < kSegmentIntersectOne` (retail only checks this upper bound here,
 *   asymmetric with the 0/1/3 branch's both-sided check - confirmed via
 *   disasm, not a simplification).
 *
 * On any accepted hit, re-derives `node`'s transform (`BuildNodeLocalToWorldMtx`,
 * mirroring game/ResolveActorSweepCollision.c's own identical post-hit call) and
 * transforms the local-space hit point (already sitting in `*out`, see
 * above) back to world space IN PLACE via `TransformPoint(out, out, mtx)`.
 *
 * `node` is now a real `CollisionNode *` (see include/game/CollisionNode.h)
 * rather than a raw offset-cast pointer; `BuildNodeLocalToWorldMtx`'s exact purpose is best-effort (see its own extern
 * comment). NonMatching: this pass rewrote the function holistically -
 * real Gekko paired-single asm (via the shared `PS_DOT_MADD_SUM0` macro
 * from game/PSMathAsm.h, plus a hand-transcribed 3x Newton-Raphson sqrt
 * for type 2) for every dot-product/magnitude computation, AND real
 * physical duplication of the shared fraction-solve block per case
 * (types 0/1 vs type 3), matching ground-truth disasm's real structure -
 * done together in one pass since 2 earlier piecemeal attempts (asm-only
 * for one branch; duplication-only for the dispatch) each independently
 * REGRESSED the match (register allocation shifts differently when only
 * half the real structural fact is applied). The box-footprint loop's
 * exact unrolled/branchless-count instruction shape and some register/
 * stack-slot scheduling choices (e.g. retail's compiler occasionally
 * reuses a probe's now-dead stack slot as scratch for an unrelated later
 * value, which isn't reproducible by choosing a different C source shape)
 * remain unchased residuals - not a logic gap, ordinary -O4 register/
 * stack-layout choice beyond what hand-written C can force.
 */
s32 TestVerticalProbeVsCollisionNode(void *node, void *unused, f32 *pos, f32 *out, f32 threshold) {
    CollisionNode *n = (CollisionNode *) node;
    f32 probes[2][3];
    AlignedMtx44 mtx;
    s32 shapeType;
    s32 hit = 0;
    register f32 ps_deltaXY, ps_deltaZ, ps_posBXY, ps_posBZ;

    probes[0][0] = pos[0];
    probes[0][1] = pos[1] + threshold;
    probes[0][2] = pos[2];
    probes[1][0] = pos[0];
    probes[1][1] = pos[1] - kSegmentIntersectOne;
    probes[1][2] = pos[2];

    BuildNodeWorldToLocalMtx(mtx.m, node);
    TransformPoints(mtx.m, probes, probes, 2);

    /* posB = probes[0] (upper probe, pos.y+threshold), posA = probes[1]
     * (lower probe, pos.y-kSegmentIntersectOne) - delta = posA-posB, kept
     * resident in these 4 registers for the rest of the function. */
    {
        register f32 *pA = probes[1];
        register f32 *pB = probes[0];
#ifdef __MWERKS__ // clang-format off
        ASM {
            psq_l    ps_deltaXY, 0(pA), 0, 0
            psq_l    ps_posBXY, 0(pB), 0, 0
            ps_sub   ps_deltaXY, ps_deltaXY, ps_posBXY
            psq_l    ps_deltaZ, 8(pA), 1, 0
            psq_l    ps_posBZ, 8(pB), 1, 0
            ps_sub   ps_deltaZ, ps_deltaZ, ps_posBZ
        }
#endif // clang-format on
    }

    shapeType = n->flags & 3;

    /* Real dispatch shape confirmed via ground-truth disasm: retail checks
     * type==2 first (branching far ahead to its own body), then type==3
     * (also branching ahead), with the type-0/1 body as the DEFAULT
     * fallthrough placed immediately after the checks - i.e. the physical
     * BODY ORDER in the compiled function is [0/1 body][type-3 body]
     * [type-2 body][shared tail], not source (if/else-if) order. Written
     * with goto to force that same layout - a plain if/else-if here
     * compiles with a different body placement and costs real bytes. */
    if (shapeType == 2) {
        goto type2;
    }
    if (shapeType == 3) {
        goto type3;
    }

    {
        f32 maxY = n->extentMax.y;
        f32 planeNormal[3];
        f32 denom;

        planeNormal[0] = kSegmentIntersectZero;
        planeNormal[1] = kSegmentIntersectOne;
        planeNormal[2] = kSegmentIntersectZero;

        {
            register f32 ps_0, ps_1, ps_8, ps_9;
            register f32 *pn = planeNormal;
#ifdef __MWERKS__ // clang-format off
            ASM {
                psq_l    ps_9, 0(pn), 0, 0
                ps_mul   ps_0, ps_deltaXY, ps_9
                psq_l    ps_8, 8(pn), 1, 0
                PS_DOT_MADD_SUM0(ps_1, ps_0, ps_0, ps_deltaZ, ps_8)
            }
#endif // clang-format on
            denom = ps_1;
        }

        {
            f32 denomAbs = (denom < kSegmentIntersectZero) ? -denom : denom;

            if (denomAbs >= kSegmentIntersectEpsilon && denom <= kSegmentIntersectZero) {
                f32 negMaxY = -maxY;
                f32 t;

                {
                    register f32 ps_0, ps_1, ps_8, ps_9;
                    register f32 *pn = planeNormal;
#ifdef __MWERKS__ // clang-format off
                    ASM {
                        psq_l    ps_9, 0(pn), 0, 0
                        ps_mul   ps_0, ps_posBXY, ps_9
                        psq_l    ps_8, 8(pn), 1, 0
                        PS_DOT_MADD_SUM0(ps_1, ps_0, ps_0, ps_posBZ, ps_8)
                    }
#endif // clang-format on
                    t = negMaxY + ps_1;
                    t = -t;
                    t = t / denom;
                }

                if (t > kSegmentIntersectZero && t < kSegmentIntersectOne) {
                    if (out != 0) {
                        register f32 ps_0, ps_1, ps_2;
                        register f32 *pout = out;
                        ps_0 = t;
#ifdef __MWERKS__ // clang-format off
                        ASM {
                            ps_madds0 ps_1, ps_deltaXY, ps_0, ps_posBXY
                            ps_madds0 ps_2, ps_deltaZ, ps_0, ps_posBZ
                            psq_st    ps_1, 0(pout), 0, 0
                            psq_st    ps_2, 8(pout), 1, 0
                        }
#endif // clang-format on
                    }
                    hit = 1;
                }
            }
        }

        if (hit) {
            /* types 0/1: AABB top-face footprint, 4-edge cross-product test */
            f32 minX = n->extentMin.x, minZ = n->extentMin.z;
            f32 maxX = n->extentMax.x, maxZ = n->extentMax.z;
            f32 cornerX[4];
            f32 cornerZ[4];
            f32 prevX, prevZ;
            s32 k;
            s32 inside = 1;

            cornerX[0] = minX;
            cornerX[1] = maxX;
            cornerX[2] = maxX;
            cornerX[3] = minX;
            cornerZ[0] = maxZ;
            cornerZ[1] = maxZ;
            cornerZ[2] = minZ;
            cornerZ[3] = minZ;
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
        goto done;
    }

type3:
    {
        f32 maxY = n->extentMax.y;
        f32 planeNormal[3];
        f32 denom;

        planeNormal[0] = kSegmentIntersectZero;
        planeNormal[1] = kSegmentIntersectOne;
        planeNormal[2] = kSegmentIntersectZero;

        {
            register f32 ps_0, ps_1, ps_8, ps_9;
            register f32 *pn = planeNormal;
#ifdef __MWERKS__ // clang-format off
            ASM {
                psq_l    ps_9, 0(pn), 0, 0
                ps_mul   ps_0, ps_deltaXY, ps_9
                psq_l    ps_8, 8(pn), 1, 0
                PS_DOT_MADD_SUM0(ps_1, ps_0, ps_0, ps_deltaZ, ps_8)
            }
#endif // clang-format on
            denom = ps_1;
        }

        {
            f32 denomAbs = (denom < kSegmentIntersectZero) ? -denom : denom;

            if (denomAbs >= kSegmentIntersectEpsilon && denom <= kSegmentIntersectZero) {
                f32 negMaxY = -maxY;
                f32 t;

                {
                    register f32 ps_0, ps_1, ps_8, ps_9;
                    register f32 *pn = planeNormal;
#ifdef __MWERKS__ // clang-format off
                    ASM {
                        psq_l    ps_9, 0(pn), 0, 0
                        ps_mul   ps_0, ps_posBXY, ps_9
                        psq_l    ps_8, 8(pn), 1, 0
                        PS_DOT_MADD_SUM0(ps_1, ps_0, ps_0, ps_posBZ, ps_8)
                    }
#endif // clang-format on
                    t = negMaxY + ps_1;
                    t = -t;
                    t = t / denom;
                }

                if (t > kSegmentIntersectZero && t < kSegmentIntersectOne) {
                    if (out != 0) {
                        register f32 ps_0, ps_1, ps_2;
                        register f32 *pout = out;
                        ps_0 = t;
#ifdef __MWERKS__ // clang-format off
                        ASM {
                            ps_madds0 ps_1, ps_deltaXY, ps_0, ps_posBXY
                            ps_madds0 ps_2, ps_deltaZ, ps_0, ps_posBZ
                            psq_st    ps_1, 0(pout), 0, 0
                            psq_st    ps_2, 8(pout), 1, 0
                        }
#endif // clang-format on
                    }
                    hit = 1;
                }
            }
        }

        if (hit) {
            void *shapeEntry = (u8 *) ((u8 *) g_actorManager->shapeTable) +
                                (n->shapeIndex * 8);
            void *shapeData = *(void **) ((u8 *) shapeEntry + 8);
            f32 radius = *(f32 *) ((u8 *) shapeData + 0x1c);

            hit = (out[0] * out[0] + out[2] * out[2]) < (radius * radius);
        }
        goto done;
    }

type2:
    {
        f32 minX = n->extentMin.x, minY = n->extentMin.y, minZ = n->extentMin.z;
        f32 maxX = n->extentMax.x, maxY = n->extentMax.y, maxZ = n->extentMax.z;
        f32 worldCenter[3];
        f32 deltaC[3];
        f32 lenSq, dot, distSq, radius, disc;
        void *shapeEntry, *shapeData;

        worldCenter[0] = (minX + maxX) * kHalf + n->pos.x;
        worldCenter[1] = (minY + maxY) * kHalf + n->pos.y;
        worldCenter[2] = (minZ + maxZ) * kHalf + n->pos.z;

        deltaC[0] = worldCenter[0] - probes[0][0];
        deltaC[1] = worldCenter[1] - probes[0][1];
        deltaC[2] = worldCenter[2] - probes[0][2];

        shapeEntry = (u8 *) ((u8 *) g_actorManager->shapeTable) + (n->shapeIndex * 8);
        shapeData = *(void **) ((u8 *) shapeEntry + 8);
        radius = *(f32 *) ((u8 *) shapeData + 0x1c);

        {
            register f32 ps_0, ps_1, ps_2, ps_3;
            register f32 *pDeltaC = deltaC;
#ifdef __MWERKS__ // clang-format off
            ASM {
                psq_l    ps_2, 0(pDeltaC), 0, 0
                psq_l    ps_3, 8(pDeltaC), 1, 0
                ps_mul   ps_0, ps_deltaXY, ps_deltaXY
                PS_DOT_MADD_SUM0(ps_1, ps_0, ps_0, ps_deltaZ, ps_deltaZ)
            }
#endif // clang-format on
            lenSq = ps_1;

#ifdef __MWERKS__ // clang-format off
            ASM {
                ps_mul   ps_0, ps_2, ps_deltaXY
                PS_DOT_MADD_SUM0(ps_1, ps_0, ps_0, ps_3, ps_deltaZ)
            }
#endif // clang-format on
            dot = ps_1;

#ifdef __MWERKS__ // clang-format off
            ASM {
                ps_mul   ps_0, ps_2, ps_2
                PS_DOT_MADD_SUM0(ps_1, ps_0, ps_0, ps_3, ps_3)
            }
#endif // clang-format on
            distSq = ps_1;
        }

        disc = lenSq * (radius * radius - distSq) + dot * dot;

        if (disc >= kSegmentIntersectZero) {
            f32 sqrtDisc;

            {
                register f32 ps_0, ps_1, ps_2, ps_3, ps_4;
                register const f32 *pNRCoef = &kRsqrtNRCoeffs;
                ps_4 = disc;
#ifdef __MWERKS__ // clang-format off
                ASM {
                    ps_rsqrte ps_2, ps_4
                    psq_l     ps_1, 0(pNRCoef), 0, 0
                    fmuls     ps_3, ps_2, ps_2
                    ps_muls1  ps_2, ps_2, ps_1
                    fnmsubs   ps_3, ps_3, ps_4, ps_1
                    fmuls     ps_2, ps_3, ps_2
                    fmuls     ps_3, ps_2, ps_2
                    ps_muls1  ps_2, ps_2, ps_1
                    fnmsubs   ps_3, ps_3, ps_4, ps_1
                    fmuls     ps_2, ps_3, ps_2
                    fmuls     ps_3, ps_2, ps_2
                    ps_muls1  ps_2, ps_2, ps_1
                    fnmsubs   ps_3, ps_3, ps_4, ps_1
                    fmuls     ps_3, ps_3, ps_2
                    fmuls     ps_3, ps_3, ps_4
                }
#endif // clang-format on
                sqrtDisc = ps_3;
            }

            {
                f32 t = (dot - sqrtDisc) / lenSq;

                if (t < kSegmentIntersectOne) {
                    register f32 ps_0, ps_1, ps_2;
                    register f32 *pout = out;
                    ps_0 = t;
#ifdef __MWERKS__ // clang-format off
                    ASM {
                        ps_madds0 ps_1, ps_deltaXY, ps_0, ps_posBXY
                        ps_madds0 ps_2, ps_deltaZ, ps_0, ps_posBZ
                        psq_st    ps_1, 0(pout), 0, 0
                        psq_st    ps_2, 8(pout), 1, 0
                    }
#endif // clang-format on
                    hit = 1;
                }
            }
        }
    }

done:
    if (hit) {
        BuildNodeLocalToWorldMtx(mtx.m, node);
        TransformPoint(out, out, mtx.m);
        return 1;
    }

    return 0;
}
