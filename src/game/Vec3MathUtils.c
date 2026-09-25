#include <dolphin/types.h>

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif
#include "game/ComputeDistanceHelpers.h"
#include "game/MulVec4InPlace.h"
#include "game/LerpScreenFadeOverlay.h"


extern const f32 kRsqrtNRCoeffs; /* real {3.0f, 0.5f} pair, the classic paired-single Newton-Raphson rsqrt refinement coefficients */
extern f32 lbl_8029C898;         /* a real .sbss global, always 0.0f at runtime since nothing decompiled writes it, not a compiled literal - a "skip if already zero" magnitude gate */
extern const f32 kNormalizeEpsilon; /* 1.0e-7f, a near-zero magnitude floor */
extern const f32 kFloatOne;         /* 1.0f, the fdivs numerator */

/**
 * @note Address: 0x80140DE4
 * @note Size: 0x88
 * @note Match: 91.47% (fuzzy)
 *
 * Sibling of this file's own fn_80140E6C: computes the length of `in`
 * (a Vec3) via the same paired-single Newton-Raphson rsqrt refinement,
 * but writes the NORMALIZED result into a separate `dest` pointer
 * (rather than normalizing `in` in place) if the length is at least a
 * fixed threshold (raw bit pattern 0x3089705F, a compile-time
 * constant distinct from kNormalizeEpsilon, compared via a plain
 * integer `cmpw`/`blt` on the length's own float bits - valid since
 * a real vector length is never negative). Always returns the length
 * as f32 (even when below the threshold, dest is left untouched).
 * Hand-transcribed directly from disasm (real Gekko paired-single SIMD),
 * same asm-block idiom as fn_80140E6C below.
 *
 * NonMatching: register-allocation tiebreak on the paired-single
 * intermediate registers (couldn't force MWCC's own allocator to pick
 * retail's exact mapping after several declaration-order attempts) -
 * 21/34-instruction residual, accepted as honest.
 */
f32 fn_80140DE4(register void *dest, register f32 *vec3) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4;
    register const f32 *pNRCoef = &kRsqrtNRCoeffs;
    register f32 *pThresh1 = &lbl_8029C898;

#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l     ps_0, 0(pNRCoef), 0, 0
        psq_l     ps_3, 0(vec3), 0, 0
        psq_l     ps_2, 8(vec3), 1, 0
        ps_mul    ps_3, ps_3, ps_3
        ps_madd   ps_2, ps_2, ps_2, ps_3
        ps_sum0.  ps_3, ps_2, ps_3, ps_3
        lfs       ps_2, 0(pThresh1)
        ps_cmpo0  cr0, ps_2, ps_3
        beq       skip_rsqrt
        ps_rsqrte ps_2, ps_3
        fmuls     ps_1, ps_2, ps_3
        ps_nmsub  ps_1, ps_1, ps_2, ps_0
        ps_muls1  ps_2, ps_2, ps_0
        fmuls     ps_2, ps_2, ps_1
        fmuls     ps_3, ps_3, ps_2
skip_rsqrt:
    }
#endif // clang-format on

    {
        union { f32 f; s32 i; } u;
        u.f = ps_3;

        if (u.i >= 0x3089705F) {
            register const f32 *pOne = &kFloatOne;
#ifdef __MWERKS__ // clang-format off
            ASM {
                lfs       ps_0, 0(pOne)
                psq_l     ps_1, 0(vec3), 0, 0
                fdivs     ps_4, ps_0, ps_3
                psq_l     ps_0, 8(vec3), 1, 0
                ps_muls0  ps_1, ps_1, ps_4
                ps_muls0  ps_0, ps_0, ps_4
                psq_st    ps_1, 0(dest), 0, 0
                psq_st    ps_0, 8(dest), 1, 0
            }
#endif // clang-format on
        }
    }

    return ps_3;
}

/**
 * @note Address: 0x80140E6C
 * @note Size: 0x74
 * @note Match: 92.93% (fuzzy)
 *
 * A 3-float (x,y,z) in-place vector scale routine built on the standard
 * Gekko paired-single fast-inverse-magnitude idiom: computes
 * x*x+y*y+z*z+1 (the "+1" is real, confirmed via disasm - ps_madd's frB
 * operand is f1 with ps1 already holding 1.0 from the single/WD=1 load
 * of z, so this is a homogeneous-coordinate-shaped magnitude, not a
 * plain vec3 length - source data is likely (x,y,z) with an implicit
 * w=1), then a `ps_rsqrte` + one Newton-Raphson refinement step
 * (skipped entirely if the value already equals `lbl_8029C898` exactly -
 * a real .sbss global, always 0.0f at runtime since nothing decompiled
 * writes it, not a compiled literal, so left un-renamed/non-const),
 * then re-inverts and scales (x,y) and z by the result IF it's >=
 * `kNormalizeEpsilon`, else returns without touching the vector. Called
 * from game/DrawItemListSetup.c (as `fn_80140E6C(dir)`, right after
 * `fn_801404E0` builds `dir`) to make the reflection direction unit
 * length before feeding `ComputeReflectionGate`/`ComputeReflectionVectors`.
 * Hand-transcribed directly from disasm (real Gekko paired-single SIMD
 * incl. `ps_rsqrte`/`ps_nmsub`/`ps_cmpo0`, m2c can't decode any of it -
 * see kero_ps_math_asm_blocks memory), not derived - `register f32 ps_N`
 * locals let MWCC's own allocator pick the physical f-regs, and the 4
 * sda21-relative constants are referenced via `register f32 *` C locals
 * (letting the compiler pick its own addressing for them, same as any
 * other pointer operand in this project's asm-block idiom - dolphin/gx/
 * GXTransform.c). Real values confirmed via direct retail .sdata/.sdata2
 * byte reads: kRsqrtNRCoeffs is the real {3.0f, 0.5f} pair used by the
 * classic paired-single Newton-Raphson rsqrt refinement
 * y1 = y0 * 0.5*(3 - x*y0^2), kNormalizeEpsilon = 1.0e-7f (a near-zero
 * magnitude floor), and kFloatOne = 1.0f (the fdivs numerator, matching
 * Mtx44Identity.c's own confirmation of the same shared constant).
 */
f32 fn_80140E6C(register void *dir) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4;
    register const f32 *pNRCoef = &kRsqrtNRCoeffs;
    register f32 *pThresh1 = &lbl_8029C898;

#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l     ps_1, 0(dir), 0, 0
        psq_l     ps_3, 8(dir), 1, 0
        ps_mul    ps_1, ps_1, ps_1
        psq_l     ps_0, 0(pNRCoef), 0, 0
        ps_madd   ps_3, ps_3, ps_3, ps_1
        ps_sum0.  ps_1, ps_3, ps_1, ps_1
        lfs       ps_3, 0(pThresh1)
        ps_cmpo0  cr0, ps_3, ps_1
        beq       skip_rsqrt
        ps_rsqrte ps_3, ps_1
        fmuls     ps_2, ps_3, ps_1
        ps_nmsub  ps_2, ps_2, ps_3, ps_0
        ps_muls1  ps_3, ps_3, ps_0
        fmuls     ps_3, ps_3, ps_2
        fmuls     ps_1, ps_1, ps_3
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
            psq_l     ps_2, 0(dir), 0, 0
            fdivs     ps_4, ps_0, ps_1
            psq_l     ps_0, 8(dir), 1, 0
            ps_muls0  ps_2, ps_2, ps_4
            ps_muls0  ps_0, ps_0, ps_4
            psq_st    ps_2, 0(dir), 0, 0
            psq_st    ps_0, 8(dir), 1, 0
        }
#endif // clang-format on
    }
}

/**
 * @note Address: 0x80140EE0
 * @note Size: 0x3C
 * @note Match: 100.00% (fuzzy)
 *
 * `1 / sqrt(delta[0]^2 + delta[2]^2)` - the reciprocal of the
 * horizontal/XZ-plane distance (`delta[1]`/y is never read). Real
 * Gekko paired-single SIMD, hand-transcribed directly from disasm.
 */
f32 ComputeXZInverseDistance(register f32 *delta) {
    register f32 ps_0, ps_1, ps_2, ps_3;
    register const f32 *pNRCoef = &kRsqrtNRCoeffs;

#ifdef __MWERKS__ // clang-format off
    ASM {
        lfs      ps_1, 0(delta)
        psq_l    ps_3, 0(pNRCoef), 0, 0
        lfs      ps_0, 8(delta)
        fmuls    ps_1, ps_1, ps_1
        fmadds   ps_1, ps_0, ps_0, ps_1
    }
#endif // clang-format on
    {
        register f32 *pZero = &lbl_8029C898;
#ifdef __MWERKS__ // clang-format off
        ASM {
            lfs      ps_0, 0(pZero)
            ps_cmpo0 cr0, ps_0, ps_1
            beqlr
            ps_rsqrte ps_0, ps_1
            fmuls    ps_2, ps_0, ps_1
            ps_nmsub ps_2, ps_2, ps_0, ps_3
            ps_muls1 ps_0, ps_0, ps_3
            fmuls    ps_1, ps_0, ps_2
        }
#endif // clang-format on
    }
    return ps_1;
}

/**
 * @note Address: 0x80140F1C
 * @note Size: 0x40
 * @note Match: 100.00% (fuzzy)
 *
 * `sqrt(delta[0]^2 + delta[2]^2)` - a horizontal/XZ-plane distance
 * (`delta[1]`/y is never read). Computed via the same
 * `x * rsqrte(x)`-refined-by-one-Newton-Raphson-step idiom as
 * game/Vec3NormalizeH.c (same `kRsqrtNRCoeffs` coefficients, same
 * `lbl_8029C898` skip-if-already-zero gate returning the exact input
 * unchanged), just returning the length itself rather than normalizing
 * a vector in place. Real Gekko paired-single SIMD, m2c can't decode it -
 * hand-transcribed directly from disasm.
 *
 * CORRECTED a stale doc-comment claim in game/OpDispatchLevelDataField.c
 * (this session, before landing): ground-truth disasm confirms this does
 * NOT add a "+1" bias to the sum-of-squares - the `ps_sum0.` instruction's
 * real semantics (`frD.ps0 = frA.ps0 + frB.ps1`) discard the leftover
 * `1.0*1.0` filler term from the W=1 single-element `psq_l` load entirely.
 * Plain unbiased XZ-plane Euclidean distance.
 *
 * 4 of 8 real call sites in game/OpDispatchLevelDataField.c's own
 * "delta + distance helper" cluster (cases 9/12/15/27) - previously
 * misattributed there to `fn_80141060` (no other real caller
 * project-wide), a pure m2c misattribution fixed in an earlier pass;
 * this pass supplies the real body for the correctly-identified callee.
 */
f32 ComputeXZDistance(register f32 *delta) {
    register f32 ps_0, ps_1, ps_2, ps_3;
    register const f32 *pNRCoef = &kRsqrtNRCoeffs;

#ifdef __MWERKS__ // clang-format off
    ASM {
        lfs      ps_1, 0(delta)
        psq_l    ps_3, 0(pNRCoef), 0, 0
        lfs      ps_0, 8(delta)
        fmuls    ps_1, ps_1, ps_1
        fmadds   ps_1, ps_0, ps_0, ps_1
    }
#endif // clang-format on
    {
        register f32 *pZero = &lbl_8029C898;
#ifdef __MWERKS__ // clang-format off
        ASM {
            lfs      ps_0, 0(pZero)
            ps_cmpo0 cr0, ps_0, ps_1
            beqlr
            ps_rsqrte ps_0, ps_1
            fmuls    ps_2, ps_0, ps_1
            ps_nmsub ps_2, ps_2, ps_0, ps_3
            ps_muls1 ps_0, ps_0, ps_3
            fmuls    ps_0, ps_0, ps_2
            fmuls    ps_1, ps_1, ps_0
        }
#endif // clang-format on
    }
    return ps_1;
}

/**
 * @note Address: 0x80140F5C
 * @note Size: 0x44
 * @note Match: 100.00% (fuzzy)
 *
 * Sibling of ComputeXZDistance above: `sqrt(delta[0]^2 + delta[1]^2 +
 * delta[2]^2)`, a real full 3D Euclidean distance (all 3 components
 * read, via one paired-single load + one W=1 single load). Same
 * unbiased rsqrt-refine idiom, same correction to game/OpDispatchLevelDataField.c's
 * stale "+1 bias" doc-comment claim - see ComputeXZDistance's own
 * comment above for the ps_sum0 semantics that debunk it.
 *
 * 4 of 8 real call sites in game/OpDispatchLevelDataField.c's own
 * "delta + distance helper" cluster (cases 10/13/16/28) - previously
 * misattributed there to `fn_801410a0` (no other real caller
 * project-wide).
 */
f32 ComputeDistance3D(register f32 *delta) {
    register f32 ps_0, ps_1, ps_2, ps_3;
    register const f32 *pNRCoef = &kRsqrtNRCoeffs;

#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l    ps_1, 0(delta), 0, 0
        psq_l    ps_0, 8(delta), 1, 0
        ps_mul   ps_1, ps_1, ps_1
        psq_l    ps_3, 0(pNRCoef), 0, 0
        ps_madd  ps_0, ps_0, ps_0, ps_1
        ps_sum0. ps_1, ps_0, ps_1, ps_1
    }
#endif // clang-format on
    {
        register f32 *pZero = &lbl_8029C898;
#ifdef __MWERKS__ // clang-format off
        ASM {
            lfs      ps_0, 0(pZero)
            ps_cmpo0 cr0, ps_0, ps_1
            beqlr
            ps_rsqrte ps_0, ps_1
            fmuls    ps_2, ps_0, ps_1
            ps_nmsub ps_2, ps_2, ps_0, ps_3
            ps_muls1 ps_0, ps_0, ps_3
            fmuls    ps_0, ps_0, ps_2
            fmuls    ps_1, ps_1, ps_0
        }
#endif // clang-format on
    }
    return ps_1;
}

/**
 * @note Address: 0x80140FA0
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * Component-wise multiplies a 4-float vector (2 paired-single pairs)
 * into `dst` in place: `dst[0..3] *= other[0..3]`. Real Gekko
 * paired-single SIMD, hand-transcribed directly from disasm.
 */
void MulVec4InPlace(register f32 *dst, register const f32 *other) {
    register f32 ps_0, ps_1, ps_2, ps_3;

#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l    ps_0, 0(other), 0, 0
        psq_l    ps_2, 0(dst), 0, 0
        psq_l    ps_1, 8(other), 0, 0
        psq_l    ps_3, 8(dst), 0, 0
        ps_mul   ps_0, ps_0, ps_2
        ps_mul   ps_1, ps_1, ps_3
        psq_st   ps_0, 0(dst), 0, 0
        psq_st   ps_1, 8(dst), 0, 0
    }
#endif // clang-format on
}

/**
 * @note Address: 0x80140FC4
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 *
 * Real paired-single RGBA lerp: `out4 = in4 + (end4 - in4) * t`, computed
 * as 2 lots of `ps_sub`/`ps_madds0` (each paired-single op covers 2
 * floats, 4 floats total). `t` is a genuine 4th argument passed in `f1`.
 */
void LerpScreenFadeOverlay(register f32 *out4, register f32 *in4, register f32 *end4, register f32 t) {
    register f32 ps0, ps1, ps2, ps3, ps4;
    asm {
        psq_l ps0, 0(in4), 0, 0
        fmr ps4, t
        psq_l ps2, 0(end4), 0, 0
        psq_l ps1, 8(in4), 0, 0
        ps_sub ps2, ps2, ps0
        psq_l ps3, 8(end4), 0, 0
        ps_sub ps3, ps3, ps1
        ps_madds0 ps2, ps2, ps4, ps0
        ps_madds0 ps3, ps3, ps4, ps1
        psq_st ps2, 0(out4), 0, 0
        psq_st ps3, 8(out4), 0, 0
    }
}

#include "game/fn_80140FF4.h"

/**
 * @note Address: 0x80140FF4
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 *
 * Real paired-single 4-float multiply-accumulate: `dest4 += src4 *
 * scale` (each paired-single op covers 2 floats, 4 floats total), via
 * `ps_muls0`/`ps_add`. Was previously unclaimed, address-contiguous
 * right before this file's own LerpScreenFadeOverlay and
 * game/RandomAndFloatSplitUtils.c's own fn_80141024 (a sibling scale-
 * only variant landed earlier this session). No real caller
 * independently confirmed.
 */
void fn_80140FF4(register f32 *dest4, register f32 *src4, register f32 scale) {
    register f32 ps0, ps1, ps2, ps3, ps4;
    asm {
        fmr ps4, scale
        psq_l ps0, 0(src4), 0, 0
        psq_l ps1, 8(src4), 0, 0
        psq_l ps2, 0(dest4), 0, 0
        ps_muls0 ps0, ps0, ps4
        psq_l ps3, 8(dest4), 0, 0
        ps_muls0 ps1, ps1, ps4
        ps_add ps2, ps2, ps0
        ps_add ps3, ps3, ps1
        psq_st ps2, 0(dest4), 0, 0
        psq_st ps3, 8(dest4), 0, 0
    }
}
