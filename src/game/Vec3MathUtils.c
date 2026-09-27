#include <dolphin/types.h>
#include "game/PsVec.h"
#include "game/SharedConstants.h"

#ifdef __MWERKS__
#define ASM asm
#else
#include <math.h>
#endif
#include "game/ComputeDistanceHelpers.h"
#include "game/MulVec4InPlace.h"
#include "game/LerpScreenFadeOverlay.h"


extern const f32 kRsqrtNRCoeffs; /* real {3.0f, 0.5f} pair, the classic paired-single Newton-Raphson rsqrt refinement coefficients */
extern f32 lbl_8029C898;         /* a real .sbss global, always 0.0f at runtime since nothing decompiled writes it, not a compiled literal - a "skip if already zero" magnitude gate */
extern const f32 kNormalizeEpsilon; /* 1.0e-7f, a near-zero magnitude floor */

/**
 * @note Address: 0x80140DE4
 * @note Size: 0x88
 * @note Match: 100% (fuzzy)
 *
 * Writes `src` scaled to unit length into `dest` and returns its length.
 * The threshold is a bit-pattern test on the length (0x3089705F, about
 * 1e-9); shorter vectors leave `dest` untouched.
 */
f32 NormalizeVec3Into(void *dest, void *src) {
    f32 mag = MagVec(src);
    union {
        f32 f;
        s32 i;
    } bits;

    bits.f = mag;
    if (bits.i >= 0x3089705F) {
        ScaleVec(dest, src, kFloatOne / mag);
    }
    return bits.f;
}

/**
 * @note Address: 0x80140E6C
 * @note Size: 0x74
 * @note Match: 100% (fuzzy)
 *
 * Scales the 3-float vector at `dir` to unit length and returns its
 * original length. The length is a paired-single rsqrte plus one
 * Newton-Raphson step (skipped when the squared length equals the 0.0f in
 * lbl_8029C898); vectors shorter than kNormalizeEpsilon (1e-7) are left
 * as they are.
 */
f32 NormalizeVec3(void *v) {
    f32 mag = MagVec(v);

    if (mag >= kNormalizeEpsilon) {
        ScaleVec(v, v, kFloatOne / mag);
    }
    return mag;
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
#ifdef __MWERKS__ // clang-format off
    register f32 ps_0, ps_1, ps_2, ps_3;
    register const f32 *pNRCoef = &kRsqrtNRCoeffs;

    ASM {
        lfs      ps_1, 0(delta)
        psq_l    ps_3, 0(pNRCoef), 0, 0
        lfs      ps_0, 8(delta)
        fmuls    ps_1, ps_1, ps_1
        fmadds   ps_1, ps_0, ps_0, ps_1
    }
    {
        register f32 *pZero = &lbl_8029C898;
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
    }
    return ps_1;
#else // clang-format on
    f32 sq = delta[0] * delta[0] + delta[2] * delta[2];

    return sq == lbl_8029C898 ? sq : 1.0f / sqrtf(sq);
#endif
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
#ifdef __MWERKS__ // clang-format off
    register f32 ps_0, ps_1, ps_2, ps_3;
    register const f32 *pNRCoef = &kRsqrtNRCoeffs;

    ASM {
        lfs      ps_1, 0(delta)
        psq_l    ps_3, 0(pNRCoef), 0, 0
        lfs      ps_0, 8(delta)
        fmuls    ps_1, ps_1, ps_1
        fmadds   ps_1, ps_0, ps_0, ps_1
    }
    {
        register f32 *pZero = &lbl_8029C898;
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
    }
    return ps_1;
#else // clang-format on
    f32 sq = delta[0] * delta[0] + delta[2] * delta[2];

    return sq == lbl_8029C898 ? sq : sqrtf(sq);
#endif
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
#ifdef __MWERKS__ // clang-format off
    register f32 ps_0, ps_1, ps_2, ps_3;
    register const f32 *pNRCoef = &kRsqrtNRCoeffs;

    ASM {
        psq_l    ps_1, 0(delta), 0, 0
        psq_l    ps_0, 8(delta), 1, 0
        ps_mul   ps_1, ps_1, ps_1
        psq_l    ps_3, 0(pNRCoef), 0, 0
        ps_madd  ps_0, ps_0, ps_0, ps_1
        ps_sum0. ps_1, ps_0, ps_1, ps_1
    }
    {
        register f32 *pZero = &lbl_8029C898;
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
    }
    return ps_1;
#else // clang-format on
    f32 sq = delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2];

    return sq == lbl_8029C898 ? sq : sqrtf(sq);
#endif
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
#ifdef __MWERKS__ // clang-format off
    register f32 ps_0, ps_1, ps_2, ps_3;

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
#else // clang-format on
    dst[0] *= other[0];
    dst[1] *= other[1];
    dst[2] *= other[2];
    dst[3] *= other[3];
#endif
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
#ifdef __MWERKS__ // clang-format off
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
#else // clang-format on
    s32 i;

    for (i = 0; i < 4; i++) {
        out4[i] = (end4[i] - in4[i]) * t + in4[i];
    }
#endif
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
#ifdef __MWERKS__ // clang-format off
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
#else // clang-format on
    s32 i;

    for (i = 0; i < 4; i++) {
        dest4[i] += src4[i] * scale;
    }
#endif
}
