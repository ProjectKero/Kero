#include <dolphin/types.h>
#include "game/SharedConstants.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 kRsqrtNRCoeffs; /* real {3.0f, 0.5f} pair, see game/Vec3NormalizeH.c */
extern f32 lbl_8029C898; /* a real .sbss global, always 0.0f at runtime - see game/Vec3NormalizeH.c */
extern const f32 kNormalizeEpsilon;

/**
 * @note Address: 0x80140B4C
 * @note Size: 0xEC
 * @note Match: 99.9% (fuzzy) - 6/59 insns differ, pure stack-slot
 * assignment for the 4 inline-asm scratch locals (edgeAxy/edgeAz/
 * edgeBxy/edgeBz): retail interleaves the 2 scalar floats between the
 * 2 paired arrays (offsets 0x8/0x10/0x14/0x1c), this compile always
 * clusters the 2 scalars together and the 2 arrays together regardless
 * of C declaration order (tried 3 permutations, offsets shifted but
 * scalars/arrays never interleaved) - looks like the ASM-block operand
 * allocator groups by referenced-pointer type, not textual declaration
 * order. Confirmed plateau, do not re-attempt via declaration reorder.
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
 * NonMatching, 6/59 instructions (raw_bytes_match, down from 10) - the
 * cross-product's real per-lane math and the shared normalize tail are
 * confirmed via full instruction cross-check against ground-truth
 * disasm, including all 4 real register spill/reload round-trips in
 * retail's own cross-product (`edgeA.z`/`edgeB.z`/`edgeA.xy`/`edgeB.xy`,
 * 2 of which are dead stores with no observed reload but still real
 * instructions - reproducing them closed the length gap from 236/228 to
 * 236/236 bytes exactly).
 *
 * RECHECKED 2026-09-10: closed 4 of the 10 diffs. The final near-zero-
 * length epsilon check's `bne`/`bnelr` gap was a real, fixable bug in
 * this file's own hand-written asm, not a compiler tie - retail's real
 * `bne <label>` falls through to the SAME auto-generated epilogue the
 * function's normal (non-early-return) path already uses, so the fix is
 * a `bne skip_divide` that branches to a `skip_divide:` label placed at
 * the very end of the final asm block (letting the compiler's own
 * epilogue insertion after it do the real work), not a hand-written
 * `bnelr`/plain-C `if` (both previously tried and previously described
 * as "behaviorally identical" - they are NOT: a raw `bnelr` in hand
 * asm skips the compiler's own frame teardown for that return path,
 * which just happens to still raw-byte-compare close because this
 * function's frame holds no live data by that point). This also freed
 * up the register picked for the trailing `fdivs`/`ps_muls0` (needed a
 * genuinely fresh temp, not a reused one) - adding a 9th `register f32
 * ps_8` and using it there instead of reusing `ps_7` closed that gap too
 * (retail's `f8` vs the old `f7`).
 *
 * Remaining 6 diffs are purely the 4 cross-product spill slots landing
 * at different stack offsets than retail (0x8/0xc/0x10/0x18 here vs
 * retail's 0x8/0x10/0x14/0x1c) - tried reordering the 4 locals'
 * declarations (both the original order and its exact reverse) and
 * dropping the `aligned(8)` attribute from `edgeAxy`: neither changed
 * this compile's own offset assignment at all (always buckets the two
 * 4-byte scalars low and the two 8-byte pairs high, regardless of
 * declaration order), while retail's real offsets are simply ascending
 * in declaration order with no size-based bucketing - a genuine,
 * confirmed MWCC stack-slot-allocation difference for paired-single
 * spill temps, not reachable via reordering. RE-CONFIRMED 2026-09-06 (predating
 * this pass's fix above): a decomp-permuter run (genetic mode, ~8,750
 * combined iterations across 2 separate parallelism settings) never beat
 * the base score of 215 - the large majority of candidates failed to
 * even compile, since almost this whole function's real body is 4
 * PERM_IGNORE-wrapped `asm{}` blocks the permuter can't restructure,
 * leaving only the local declarations as moveable surface. A fresh
 * permuter run against the new (6-diff) base would be the next lever if
 * revisited, since the earlier run's base score predates this pass's
 * fix.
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
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7, ps_8;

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
            bne      skip_divide
        }
#endif // clang-format on
    }

    {
        register const f32 *pOne = &kFloatOne;
#ifdef __MWERKS__ // clang-format off
        ASM {
            lfs      ps_0, 0(pOne)
            psq_l    ps_2, 0(outNormal), 0, 0
            fdivs    ps_8, ps_0, ps_1
            psq_l    ps_0, 8(outNormal), 1, 0
            ps_muls0 ps_2, ps_2, ps_8
            ps_muls0 ps_0, ps_0, ps_8
            psq_st   ps_2, 0(outNormal), 0, 0
            psq_st   ps_0, 8(outNormal), 1, 0
        skip_divide:
        }
#endif // clang-format on
    }
}
