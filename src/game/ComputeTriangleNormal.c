#include <dolphin/types.h>

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 kRsqrtNRCoeffs; /* real {3.0f, 0.5f} pair, see game/Vec3NormalizeH.c */
extern f32 lbl_8029C898; /* a real .sbss global, always 0.0f at runtime - see game/Vec3NormalizeH.c */
extern const f32 kNormalizeEpsilon;
extern const f32 kFloatOne;

/**
 * @note Address: 0x80140B4C
 * @note Size: 0xEC
 *
 * Computes the (unit, when non-degenerate) normal of the triangle
 * `p0,p1,p2`: cross-product of consecutive edges `edgeA = p1-p0` and
 * `edgeB = p2-p1` (mathematically equivalent to `(p1-p0) x (p2-p0)` for
 * a planar triangle, but retail's own real register program computes it
 * via the CONSECUTIVE-edge form - confirmed via disasm, not assumed),
 * then normalizes the result via the exact same homogeneous fast-
 * inverse-sqrt idiom as game/Vec3NormalizeH.c/game/ComputeNormalizedXZDelta.c
 * (same `kRsqrtNRCoeffs` Newton-Raphson coefficients, same
 * `lbl_8029C898` skip-if-already-normalized gate, same
 * `kNormalizeEpsilon` near-zero floor that leaves a too-small result
 * un-normalized rather than dividing by ~0, same `kFloatOne`-numerator
 * division). Real Gekko paired-single SIMD cross-product shuffle
 * (`ps_merge10`/`ps_msub`/`ps_merge11`/`ps_merge01`) that m2c cannot
 * decode - hand-transcribed directly from disasm.
 *
 * Sole confirmed caller: game/TestSphereVsOrientedBoxNode.c's own face
 * loop, `ComputeTriangleNormal(normal, pv0, pv1, pv2)` - only 3 of a quad face's 4
 * corners are used, which is sufficient for a planar face's normal.
 *
 * NonMatching, 10/59 instructions (raw_bytes_match) - the cross-product's
 * real per-lane math and the shared normalize tail are confirmed via
 * full instruction cross-check against ground-truth disasm, including
 * all 4 real register spill/reload round-trips in retail's own
 * cross-product (`edgeA.z`/`edgeB.z`/`edgeA.xy`/`edgeB.xy`, 2 of which
 * are dead stores with no observed reload but still real instructions -
 * reproducing them closed the length gap from 236/228 to 236/236 bytes
 * exactly). Remaining 10 diffs are pure register-scheduling/stack-slot
 * noise: 4 of the spill slots land at different stack offsets than
 * retail (tried reordering the 4 locals' declarations - shifted which
 * offsets differ but did not close the gap, so stack-slot assignment
 * here isn't simple declaration order), plus the final near-zero-length
 * epsilon check compiles as `bnelr` (direct early return) here vs
 * retail's real `bne <label>` branching to a shared fall-through
 * epilogue (tried a plain-C `if` rewrite of the same check - regressed
 * to 18 diffs/240 bytes, reverted) - the 2 forms are behaviorally
 * identical but different encodings, and the 2 subsequent `fdivs`/
 * `ps_muls0` register picks (f7 here vs retail's f8) are downstream of
 * that same difference. RE-CONFIRMED 2026-09-06: a fresh decomp-
 * permuter run (genetic mode, ~8,750 combined iterations across 2
 * separate parallelism settings) never beat the base score of 215 -
 * the large majority of candidates failed to even compile, since
 * almost this whole function's real body is 4 PERM_IGNORE-wrapped
 * `asm{}` blocks the permuter can't restructure, leaving only the 8
 * local declarations as moveable surface (the same space already
 * exhausted by hand, see above). Genuine plateau, not chased further.
 */
void ComputeTriangleNormal(register void *outNormal, register void *p0, register void *p1, register void *p2) {
    f32 edgeBxy[2] __attribute__((aligned(8)));
    f32 edgeBz;
    f32 edgeAxy[2] __attribute__((aligned(8)));
    f32 edgeAz;
    register f32 *pEdgeBxy = edgeBxy;
    register f32 *pEdgeBz = &edgeBz;
    register f32 *pEdgeAxy = edgeAxy;
    register f32 *pEdgeAz = &edgeAz;
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7;

    {
        register const f32 *pNRCoef = &kRsqrtNRCoeffs;
#ifdef __MWERKS__ // clang-format off
        ASM {
            psq_l      ps_1, 8(p1), 1, 0
            psq_l      ps_0, 8(p0), 1, 0
            psq_l      ps_2, 0(p1), 0, 0
            ps_sub     ps_1, ps_1, ps_0
            psq_l      ps_0, 0(p0), 0, 0
            psq_l      ps_4, 8(p2), 1, 0
            ps_sub     ps_2, ps_2, ps_0
            psq_l      ps_3, 8(p1), 1, 0
            psq_st     ps_1, 0(pEdgeAz), 1, 0
            ps_sub     ps_4, ps_4, ps_3
            psq_l      ps_1, 0(p2), 0, 0
            psq_l      ps_0, 0(p1), 0, 0
            lfs        ps_6, 0(pEdgeAz)
            ps_sub     ps_1, ps_1, ps_0
            psq_st     ps_4, 0(pEdgeBz), 1, 0
            psq_l      ps_3, 0(pNRCoef), 0, 0
            lfs        ps_5, 0(pEdgeBz)
            ps_mul     ps_6, ps_1, ps_6
            psq_st     ps_1, 0(pEdgeBxy), 0, 0
            ps_merge10 ps_0, ps_1, ps_1
            ps_muls0   ps_1, ps_1, ps_2
            psq_st     ps_2, 0(pEdgeAxy), 0, 0
            ps_msub    ps_6, ps_2, ps_5, ps_6
            ps_msub    ps_0, ps_2, ps_0, ps_1
            ps_merge11 ps_1, ps_6, ps_6
            ps_merge01 ps_0, ps_6, ps_0
            psq_st     ps_1, 0(outNormal), 1, 0
            ps_neg     ps_0, ps_0
            psq_st     ps_0, 4(outNormal), 0, 0

            psq_l      ps_1, 0(outNormal), 0, 0
            psq_l      ps_0, 8(outNormal), 1, 0
            ps_mul     ps_1, ps_1, ps_1
            ps_madd    ps_0, ps_0, ps_0, ps_1
            ps_sum0.   ps_1, ps_0, ps_1, ps_1
        }
#endif // clang-format on
        {
            register f32 *pZero = &lbl_8029C898;
#ifdef __MWERKS__ // clang-format off
            ASM {
                lfs      ps_0, 0(pZero)
                ps_cmpo0 cr0, ps_0, ps_1
                beq      skip_rsqrt
                ps_rsqrte ps_0, ps_1
                fmuls    ps_7, ps_0, ps_1
                ps_nmsub ps_7, ps_7, ps_0, ps_3
                ps_muls1 ps_0, ps_0, ps_3
                fmuls    ps_0, ps_0, ps_7
                fmuls    ps_1, ps_1, ps_0
            skip_rsqrt:
            }
#endif // clang-format on
        }
    }

    {
        register const f32 *pEpsilon = &kNormalizeEpsilon;
#ifdef __MWERKS__ // clang-format off
        ASM {
            lfs      ps_0, 0(pEpsilon)
            fcmpo    cr0, ps_1, ps_0
            cror     2, 1, 2
            bnelr
        }
#endif // clang-format on
    }

    {
        register const f32 *pOne = &kFloatOne;
#ifdef __MWERKS__ // clang-format off
        ASM {
            lfs      ps_0, 0(pOne)
            psq_l    ps_2, 0(outNormal), 0, 0
            fdivs    ps_7, ps_0, ps_1
            psq_l    ps_0, 8(outNormal), 1, 0
            ps_muls0 ps_2, ps_2, ps_7
            ps_muls0 ps_0, ps_0, ps_7
            psq_st   ps_2, 0(outNormal), 0, 0
            psq_st   ps_0, 8(outNormal), 1, 0
        }
#endif // clang-format on
    }
}
