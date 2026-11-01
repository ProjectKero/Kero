#include <dolphin/types.h>

#include "game/PsVec.h"
#include "game/Mtx44Identity.h"
#include "game/Vec3Math.h"
#include "dolphin/mtx.h"
#include "game/MathConstants.h"

#include "game/AsmQualifier.h"

#ifndef __MWERKS__
#include <math.h>
#endif


/**
 * @note Address: 0x80140FF4
 * @note Size: 0x30
 * @note Match: 100%
 *
 * 4-float multiply-accumulate: `dest4 += src4 * scale`, two lanes at a
 * time. ScaleVec4 (RandomAndFloatSplitUtils.c) is the scale-only sibling.
 * No caller is known.
 *
 * Asm: paired-single instructions have no C form.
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
 * @note Match: 100%
 *
 * RGBA lerp: `out4 = in4 + (end4 - in4) * t`, two lanes at a time.
 *
 * Asm: paired-single instructions have no C form.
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
 * @note Match: 100%
 *
 * Component-wise multiplies a 4-float vector (2 paired-single pairs)
 * into `dst` in place: `dst[0..3] *= other[0..3]`.
 *
 * Asm: paired-single instructions have no C form.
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
 * @note Match: 100%
 *
 * `sqrt(delta[0]^2 + delta[1]^2 + delta[2]^2)`, the 3D length, by the same
 * refined reciprocal square root as ComputeXZDistance below (the w = 1
 * lane of the z load is left out of the sum by ps_sum0). Used by four of
 * OpQueryShot's cases (10, 13, 16 and 28).
 *
 * Asm: paired-single instructions have no C form. It takes the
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
        register const f32 *pZero = &kZeroFloat;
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

    return sq == kZeroFloat ? sq : sqrtf(sq);
#endif
}

/**
 * @note Address: 0x80140F1C
 * @note Size: 0x40
 * @note Match: 100%
 *
 * `sqrt(delta[0]^2 + delta[2]^2)` - a horizontal/XZ-plane distance
 * (`delta[1]`/y is never read). Computed via the same `x *
 * rsqrte(x)`-refined-by-one-Newton-Raphson-step idiom as Vec3NormalizeH (same
 * `kRsqrtNRCoeffs` coefficients, same `kZeroFloat` skip-if-already-zero gate
 * returning the exact input unchanged), just returning the length itself
 * rather than normalizing a vector in place. Used by four of OpQueryShot's
 * cases (9, 12, 15 and 27).
 *
 * Asm: paired-single instructions have no C form. It takes the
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
        register const f32 *pZero = &kZeroFloat;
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

    return sq == kZeroFloat ? sq : sqrtf(sq);
#endif
}

/**
 * @note Address: 0x80140EE0
 * @note Size: 0x3C
 * @note Match: 100%
 *
 * `1 / sqrt(delta[0]^2 + delta[2]^2)` - the reciprocal of the
 * horizontal/XZ-plane distance (`delta[1]`/y is never read).
 *
 * Asm: paired-single instructions have no C form. It takes the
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
        register const f32 *pZero = &kZeroFloat;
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

    return sq == kZeroFloat ? sq : 1.0f / sqrtf(sq);
#endif
}

/**
 * @note Address: 0x80140E6C
 * @note Size: 0x74
 * @note Match: 100%
 *
 * Scales the 3-float vector at `dir` to unit length and returns its
 * original length. The length is a paired-single rsqrte plus one
 * Newton-Raphson step (skipped when the squared length equals the 0.0f in
 * kZeroFloat); vectors shorter than 1e-07f (1e-7) are left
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
 * @note Match: 100%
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
 * @note Match: 100%
 *
 * Writes the direction from `from` to `to` into `dir` and returns the
 * distance; `dir` is normalized unless the distance is below
 * 1e-07f.
 */
f32 ComputeNormalizedDelta(Vec *dir, Vec *from, Vec *to) {
    f32 mag;

    SubVec(dir, to, from);
    mag = MagVec(dir);
    if (mag >= 1e-07f) {
        ScaleVec(dir, dir, kFloatOne / mag);
    }
    return mag;
}

/**
 * @note Address: 0x80140CB4
 * @note Size: 0x9C
 * @note Match: 100%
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
 * @note Match: 100%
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
 * @note Match: 100%
 *
 * Writes the normal of triangle p0,p1,p2 to `outNormal`: the cross product
 * of the consecutive edges p1-p0 and p2-p1, normalized as NormalizeVec3
 * does (left unnormalized when shorter than 1e-07f).
 * TestSphereVsOrientedBoxNode passes three corners of a quad face.
 */
void ComputeTriangleNormal(Vec *outNormal, Vec *v0, Vec *v1, Vec *v2) {
    Vec edgeA;
    Vec edgeB;
    f32 mag;

    SubVec(&edgeA, v1, v0);
    SubVec(&edgeB, v2, v1);
    CrossVec(&edgeA, &edgeB, outNormal);
    mag = MagVec(outNormal);
    if (mag >= 1e-07f) {
        ScaleVec(outNormal, outNormal, kFloatOne / mag);
    }
}
