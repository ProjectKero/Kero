#include <dolphin/types.h>
#include "game/SharedConstants.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 kRsqrtNRCoeffs;
extern f32 lbl_8029C898; /* a real .sbss global, always 0.0f at runtime since nothing decompiled
                           * writes it - see game/Vec3NormalizeH.c's own identical use */
extern const f32 kNormalizeEpsilon;

/**
 * @note Address: 0x80140D50
 * @note Size: 0x94
 * @note Match: 100% (fuzzy)
 *
 * A "delta vector between 2 points, then normalize in place" helper -
 * `dst = normalize(b - a)`, returning the delta's length (left in f1), the full 3-component (x,y,z) sibling of
 * game/ComputeNormalizedXZDelta.c (which forces the delta's Y component
 * to 0 for a ground-plane direction; this one keeps all 3 real
 * components). Runs the exact same homogeneous fast-inverse-sqrt
 * normalize routine as game/Vec3NormalizeH.c/game/ComputeNormalizedXZDelta.c
 * (identical `kRsqrtNRCoeffs`/`lbl_8029C898`/`kNormalizeEpsilon`/
 * `kFloatOne` constants, confirmed via direct retail .sdata/.sdata2 byte
 * reads at this function's own addressing). Real Gekko paired-single
 * SIMD, hand-transcribed directly from disasm (m2c cannot decode any of
 * it - see kero_ps_math_asm_blocks memory).
 *
 * Called (as `fn_8012B7E4`'s own companion) from several movement-state
 * handlers - game/DispatchActorMovementState.c,
 * game/UpdateCorridorFallbackSearchMovementState.c,
 * game/UpdateCorridorFollowVariantMovementState.c,
 * game/UpdateHitReactionMovementState.c,
 * game/UpdateSwingCorridorMovementState.c - always as
 * `ComputeNormalizedDelta(out, a, b)` matching this file's own real
 * `ComputeNormalizedDelta(f32 *out, f32 *a, f32 *b)` parameter order (confirmed
 * against ground-truth disasm at game/UpdateCorridorFollowVariantMovementState.c's
 * own call site, 0x80020a68-0x80020a80: `r3 = &vecA` (this function's own
 * write target), `r4 = &vecB` (fn_8012B7E4's own just-filled output,
 * this function's real `a`), `r5 = &delta2` (this function's real `b`) -
 * the literal source argument order IS the real register order, no
 * m2c-style argument-drop at that site). Several OTHER call sites
 * (e.g. game/DispatchActorMovementState.c's 2 `ComputeNormalizedDelta((f32 *)
 * (courseState + 0x5c), a, b)` uses) pass `a`/`b` locals that are never
 * assigned in their own lexical scope before the call - a real
 * pre-existing anomaly in those NonMatching callers (either genuine
 * stack-slot reuse of an earlier live value under a misleading local
 * name, or a real latent m2c-inherited argument bug), out of this
 * function's own scope to resolve.
 */
f32 ComputeNormalizedDelta(register f32 *out, register f32 *a, register f32 *b) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6;
    register const f32 *pNRCoef = &kRsqrtNRCoeffs;
    register f32 *pThresh1 = &lbl_8029C898;

#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l     ps_3, 0(b), 0, 0
        psq_l     ps_1, 0(a), 0, 0
        psq_l     ps_2, 8(b), 1, 0
        psq_l     ps_0, 8(a), 1, 0
        ps_sub    ps_3, ps_3, ps_1
        psq_l     ps_4, 0(pNRCoef), 0, 0
        ps_sub    ps_2, ps_2, ps_0
        psq_st    ps_3, 0(out), 0, 0
        psq_st    ps_2, 8(out), 1, 0
        psq_l     ps_1, 0(out), 0, 0
        psq_l     ps_0, 8(out), 1, 0
        ps_mul    ps_1, ps_1, ps_1
        ps_madd   ps_0, ps_0, ps_0, ps_1
        ps_sum0.  ps_1, ps_0, ps_1, ps_1
        lfs       ps_0, 0(pThresh1)
        ps_cmpo0  cr0, ps_0, ps_1
        beq       skip_rsqrt
        ps_rsqrte ps_0, ps_1
        fmuls     ps_5, ps_0, ps_1
        ps_nmsub  ps_5, ps_5, ps_0, ps_4
        ps_muls1  ps_0, ps_0, ps_4
        fmuls     ps_0, ps_0, ps_5
        fmuls     ps_1, ps_1, ps_0
skip_rsqrt:
    }
#endif // clang-format on

    {
        register const f32 *pThresh2 = &kNormalizeEpsilon;
#ifdef __MWERKS__ // clang-format off
        ASM {
            lfs      ps_0, 0(pThresh2)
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
            lfs       ps_0, 0(pOne)
            psq_l     ps_2, 0(out), 0, 0
            fdivs     ps_6, ps_0, ps_1
            psq_l     ps_0, 8(out), 1, 0
            ps_muls0  ps_2, ps_2, ps_6
            ps_muls0  ps_0, ps_0, ps_6
            psq_st    ps_2, 0(out), 0, 0
            psq_st    ps_0, 8(out), 1, 0
        }
#endif // clang-format on
    }
    return ps_1;
}
