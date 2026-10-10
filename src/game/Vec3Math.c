#include <dolphin/types.h>
#include "game/PsVec.h"
#include "game/SharedConstants.h"
#include "game/Mtx44Identity.h"
#include "game/BlizzardMonster.h"
#include "game/Vec3Math.h"

#ifdef __MWERKS__
#define ASM asm
#else
#include <math.h>
#endif


#include "game/ActorGroundFrame.h"

/**
 * @note Address: 0x80140FF4
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 *
 * Real paired-single 4-float multiply-accumulate: `dest4 += src4 *
 * scale` (each paired-single op covers 2 floats, 4 floats total), via
 * `ps_muls0`/`ps_add`. Was previously unclaimed, address-contiguous
 * right before this file's own LerpScreenFadeOverlay and
 * game/RandomAndFloatSplitUtils.c's own ScaleVec4 (a sibling scale-
 * only variant landed earlier this session). No real caller
 * independently confirmed.
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C).
 */
void AddScaledVec4(register f32 *dest4, register f32 *src4, register f32 scale) {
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

/**
 * @note Address: 0x80140FC4
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 *
 * Real paired-single RGBA lerp: `out4 = in4 + (end4 - in4) * t`, computed
 * as 2 lots of `ps_sub`/`ps_madds0` (each paired-single op covers 2
 * floats, 4 floats total). `t` is a genuine 4th argument passed in `f1`.
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C).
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

/**
 * @note Address: 0x80140FA0
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * Component-wise multiplies a 4-float vector (2 paired-single pairs)
 * into `dst` in place: `dst[0..3] *= other[0..3]`. Real Gekko
 * paired-single SIMD, hand-transcribed directly from disasm.
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C).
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
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C). It takes the
 * ps_rsqrte estimate.
 */
f32 ComputeDistance3D(register f32 *delta) {
#ifdef __MWERKS__ // clang-format off
    register f32 ps_0, ps_1, ps_2, ps_3;
    register const f32 *pNRCoef = kRsqrtNRCoeffs;

    ASM {
        psq_l    ps_1, 0(delta), 0, 0
        psq_l    ps_0, 8(delta), 1, 0
        ps_mul   ps_1, ps_1, ps_1
        psq_l    ps_3, 0(pNRCoef), 0, 0
        ps_madd  ps_0, ps_0, ps_0, ps_1
        ps_sum0. ps_1, ps_0, ps_1, ps_1
    }
    {
        register const f32 *pZero = &g_zeroFloat;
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

    return sq == g_zeroFloat ? sq : sqrtf(sq);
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
 * `g_zeroFloat` skip-if-already-zero gate returning the exact input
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
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C). It takes the
 * ps_rsqrte estimate.
 */
f32 ComputeXZDistance(register f32 *delta) {
#ifdef __MWERKS__ // clang-format off
    register f32 ps_0, ps_1, ps_2, ps_3;
    register const f32 *pNRCoef = kRsqrtNRCoeffs;

    ASM {
        lfs      ps_1, 0(delta)
        psq_l    ps_3, 0(pNRCoef), 0, 0
        lfs      ps_0, 8(delta)
        fmuls    ps_1, ps_1, ps_1
        fmadds   ps_1, ps_0, ps_0, ps_1
    }
    {
        register const f32 *pZero = &g_zeroFloat;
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

    return sq == g_zeroFloat ? sq : sqrtf(sq);
#endif
}

/**
 * @note Address: 0x80140EE0
 * @note Size: 0x3C
 * @note Match: 100.00% (fuzzy)
 *
 * `1 / sqrt(delta[0]^2 + delta[2]^2)` - the reciprocal of the
 * horizontal/XZ-plane distance (`delta[1]`/y is never read). Real
 * Gekko paired-single SIMD, hand-transcribed directly from disasm.
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C). It takes the
 * ps_rsqrte estimate.
 */
f32 ComputeXZInverseDistance(register f32 *delta) {
#ifdef __MWERKS__ // clang-format off
    register f32 ps_0, ps_1, ps_2, ps_3;
    register const f32 *pNRCoef = kRsqrtNRCoeffs;

    ASM {
        lfs      ps_1, 0(delta)
        psq_l    ps_3, 0(pNRCoef), 0, 0
        lfs      ps_0, 8(delta)
        fmuls    ps_1, ps_1, ps_1
        fmadds   ps_1, ps_0, ps_0, ps_1
    }
    {
        register const f32 *pZero = &g_zeroFloat;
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

    return sq == g_zeroFloat ? sq : 1.0f / sqrtf(sq);
#endif
}

/**
 * @note Address: 0x80140E6C
 * @note Size: 0x74
 * @note Match: 100% (fuzzy)
 *
 * Scales the 3-float vector at `dir` to unit length and returns its
 * original length. The length is a paired-single rsqrte plus one
 * Newton-Raphson step (skipped when the squared length equals the 0.0f in
 * g_zeroFloat); vectors shorter than 1e-07f (1e-7) are left
 * as they are.
 */
f32 NormalizeVec3(Vec *v) {
    f32 mag = MagVec(v);

    if (mag >= 1e-07f) {
        ScaleVec(v, v, kFloatOne / mag);
    }
    return mag;
}

/**
 * @note Address: 0x80140DE4
 * @note Size: 0x88
 * @note Match: 100% (fuzzy)
 *
 * Writes `src` scaled to unit length into `dest` and returns its length.
 * The threshold is a bit-pattern test on the length (0x3089705F, about
 * 1e-9); shorter vectors leave `dest` untouched.
 */
f32 NormalizeVec3Into(Vec *dest, Vec *src) {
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
 * @note Address: 0x80140D50
 * @note Size: 0x94
 * @note Match: 100% (fuzzy)
 *
 * Writes the direction from `a` to `b` into `dir` and returns the
 * distance; `dir` is normalized unless the distance is below
 * 1e-07f.
 */
f32 ComputeNormalizedDelta(Vec *dir, Vec *a, Vec *b) {
    f32 mag;

    SubVec(dir, b, a);
    mag = MagVec(dir);
    if (mag >= 1e-07f) {
        ScaleVec(dir, dir, kFloatOne / mag);
    }
    return mag;
}

/**
 * @note Address: 0x80140CB4
 * @note Size: 0x9C
 * @note Match: 100% (fuzzy)
 *
 * Writes the horizontal (XZ-plane) direction from `from` to `to` into
 * `dir`, with Y zeroed, normalized unless shorter than 1e-07f,
 * and returns its length.
 */
f32 ComputeNormalizedXZDelta(Vec *dir, Vec *from, Vec *to) {
    f32 mag;

    dir->x = to->x - from->x;
    dir->z = to->z - from->z;
    dir->y = 0.0f;
    mag = MagVec(dir);
    if (mag >= 1e-07f) {
        ScaleVec(dir, dir, kFloatOne / mag);
    }
    return mag;
}

/**
 * @note Address: 0x80140C38
 * @note Size: 0x7C
 * @note Match: 100% (fuzzy)
 *
 * The cross product of triangle p0,p1,p2's consecutive edges, p1-p0 and
 * p2-p1, into `dst` (ComputeTriangleNormal without the normalize).
 */
void ComputeTriangleCross(Vec *dst, Vec *p0, Vec *p1, Vec *p2) {
    Vec edgeA;
    Vec edgeB;

    SubVec(&edgeA, p1, p0);
    SubVec(&edgeB, p2, p1);
    CrossVec(&edgeA, &edgeB, dst);
}

/**
 * @note Address: 0x80140B4C
 * @note Size: 0xEC
 * @note Match: 100% (fuzzy)
 *
 * Writes the normal of triangle p0,p1,p2 to `outNormal`: the cross product
 * of the consecutive edges p1-p0 and p2-p1, normalized as NormalizeVec3
 * does (left unnormalized when shorter than 1e-07f).
 * TestSphereVsOrientedBoxNode passes three corners of a quad face.
 */
void ComputeTriangleNormal(Vec *outNormal, Vec *p0, Vec *p1, Vec *p2) {
    Vec edgeA;
    Vec edgeB;
    f32 mag;

    SubVec(&edgeA, p1, p0);
    SubVec(&edgeB, p2, p1);
    CrossVec(&edgeA, &edgeB, outNormal);
    mag = MagVec(outNormal);
    if (mag >= 1e-07f) {
        ScaleVec(outNormal, outNormal, kFloatOne / mag);
    }
}
