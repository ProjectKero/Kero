#include <dolphin/types.h>

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 kRsqrtNRCoeffs;
extern const f32 kDegToRadAngle0x58;

/**
 * @note Address: 0x80037184
 * @note Size: 0x80
 * @note Match: 75%
 *
 * First-time decompile of a previously fully-unclaimed gap, address-
 * contiguous with the already-landed game/SetActorSubStateAnglesAt0x58.c
 * (same `kDegToRadAngle0x58` constant, same +0x74 "sub" sub-object
 * pattern). Computes a 2D delta `(dx,dy) = (farg0-outer->0x38,
 * farg1-outer->0x40)`, normalizes it via `kRsqrtNRCoeffs`'s standard
 * Newton-Raphson rsqrt refinement formula applied 3 TIMES in a row
 * (unlike every other rsqrt use in this project, which only refines
 * once - a genuine, confirmed-via-disasm higher-precision variant, not
 * a mistake), and stores the normalized `(dx,dy)` into the sub-
 * object's own +0x48/+0x4C fields, `farg2` unchanged into +0x50, and
 * `kDegToRadAngle0x58 * -farg3` into +0x54. Real Gekko paired-single
 * SIMD (m2c can't decode it), hand-transcribed directly from disasm
 * matching this project's existing asm-block idiom. No caller found
 * yet; real struct/field/function names unconfirmed.
 *
 * NonMatching, 5/32 real word diffs (correct 128-byte length) - a pure
 * instruction-scheduling tie: retail materializes `pNRCoef`'s own
 * small-data address very early (2nd instruction overall), this
 * compile schedules it lazily right before its first real use. Tried
 * reordering the register-local declarations (moving `sub` before the
 * 2 pointer locals) - no effect on the schedule. Not chased further.
 */
void fn_80037184(register void *outer, register f32 farg0, register f32 farg1, register f32 farg2, register f32 farg3) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7;
    register const f32 *pNRCoef = &kRsqrtNRCoeffs;
    register const f32 *pDegToRad = &kDegToRadAngle0x58;
    register void *sub;

#ifdef __MWERKS__ // clang-format off
    ASM {
        lfs        ps_5, 0x40(outer)
        lfs        ps_6, 0x38(outer)
        fneg       ps_0, farg3
        fsubs      ps_5, farg1, ps_5
        lfs        ps_2, 0(pDegToRad)
        fsubs      ps_6, farg0, ps_6
        psq_l      ps_4, 0(pNRCoef), 0, 0
        lwz        sub, 0x74(outer)
        fmuls      ps_1, ps_5, ps_5
        fmuls      ps_0, ps_2, ps_0
        fmadds     ps_7, ps_6, ps_6, ps_1
        ps_rsqrte  ps_1, ps_7
        fmuls      ps_2, ps_1, ps_1
        ps_muls1   ps_1, ps_1, ps_4
        fnmsubs    ps_2, ps_2, ps_7, ps_4
        fmuls      ps_1, ps_2, ps_1
        fmuls      ps_2, ps_1, ps_1
        ps_muls1   ps_1, ps_1, ps_4
        fnmsubs    ps_2, ps_2, ps_7, ps_4
        fmuls      ps_1, ps_2, ps_1
        fmuls      ps_2, ps_1, ps_1
        ps_muls1   ps_1, ps_1, ps_4
        fnmsubs    ps_2, ps_2, ps_7, ps_4
        fmuls      ps_2, ps_2, ps_1
        fmuls      ps_6, ps_6, ps_2
        fmuls      ps_5, ps_5, ps_2
        stfs       ps_6, 0x48(sub)
        stfs       ps_5, 0x4c(sub)
        stfs       farg2, 0x50(sub)
        stfs       ps_0, 0x54(sub)
    }
#endif // clang-format on
}
