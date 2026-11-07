#ifndef _GAME_PSVEC
#define _GAME_PSVEC

#include <dolphin/types.h>
#include "game/ByteSwap.h"
#include "game/MathConstants.h"
#include <dolphin/mtx.h>
#include <dolphin/os/OSFastCast.h>
#include <dolphin/gx/GXStruct.h>
#include "game/Mtx44.h"

/* Plain `inline` under CodeWarrior; other compilers need `static inline` to
 * link. */
#ifdef __MWERKS__
#define PSVEC_INLINE inline
#else
#define PSVEC_INLINE static inline
#endif

/* Paired-single Vec helpers. Under CodeWarrior they are `inline` with asm
 * bodies on register variables. Elsewhere they call the SDK's portable
 * C_VEC* functions (e.g. libPorpoise's), or plain C where the SDK has no
 * equivalent.
 *
 * Paired-single instructions have no C form, the quantized loads and stores
 * through non-default GQRs exist only as psq_l/psq_st, and the GQRs
 * themselves (SetGQR6, SetGQR7) are special-purpose registers that only
 * mtspr can write. */

/* A pair of floats in one paired-single register (ps0, ps1). */
#ifdef __MWERKS__
typedef f32 PsPair;
#define PS_PAIR_FIRST(v) (v)
#else
typedef struct PsPair {
    f32 ps0;
    f32 ps1;
} PsPair;
#define PS_PAIR_FIRST(v) ((v).ps0)

/* v as s16 with `fracBits` fraction bits, as a quantized paired-single
 * store does it: truncated toward zero and saturated. */
static inline s16 PsQuantizeS16(f32 v, s32 fracBits) {
    v *= (f32) (1 << fracBits);
    if (v >= 32767.0f) {
        return 32767;
    }
    if (v <= -32768.0f) {
        return -32768;
    }
    return (s16) v;
}
#endif

/* a += b. TranslateCollisionTree (ActorTree) calls an out-of-line copy. */
PSVEC_INLINE void AddVecInPlace(register Vec *a, register Vec *b) {
#ifdef __MWERKS__ // clang-format off
    register f32 axy;
    register f32 az;
    register f32 bxy;
    register f32 bz;

    asm {
        psq_l  axy, 0(a), 0, 0
        psq_l  bxy, 0(b), 0, 0
        psq_l  az, 8(a), 1, 0
        psq_l  bz, 8(b), 1, 0
        ps_add axy, axy, bxy
        ps_add az, az, bz
        psq_st axy, 0(a), 0, 0
        psq_st az, 8(a), 1, 0
    }
#else // clang-format on
    C_VECAdd(a, b, a);
#endif
}

/* dst = a + b */
PSVEC_INLINE void AddVec(register Vec *dst, register Vec *a, register Vec *b) {
#ifdef __MWERKS__ // clang-format off
    register f32 axy;
    register f32 az;
    register f32 bxy;
    register f32 bz;

    asm {
        psq_l  axy, 0(a), 0, 0
        psq_l  az, 8(a), 1, 0
        psq_l  bxy, 0(b), 0, 0
        psq_l  bz, 8(b), 1, 0
        ps_add axy, axy, bxy
        ps_add az, az, bz
        psq_st axy, 0(dst), 0, 0
        psq_st az, 8(dst), 1, 0
    }
#else // clang-format on
    C_VECAdd(a, b, dst);
#endif
}

/* dst = src * k */
PSVEC_INLINE void ScaleVec(register Vec *dst, register Vec *src, register f32 k) {
#ifdef __MWERKS__ // clang-format off
    register f32 xy;
    register f32 z;

    asm {
        psq_l    xy, 0(src), 0, 0
        psq_l    z, 8(src), 1, 0
        ps_muls0 xy, xy, k
        ps_muls0 z, z, k
        psq_st   xy, 0(dst), 0, 0
        psq_st   z, 8(dst), 1, 0
    }
#else // clang-format on
    C_VECScale(src, dst, k);
#endif
}

/* dst = a - b */
PSVEC_INLINE void SubVec(register Vec *dst, register Vec *a, register Vec *b) {
#ifdef __MWERKS__ // clang-format off
    register f32 axy;
    register f32 az;
    register f32 bxy;
    register f32 bz;

    asm {
        psq_l  axy, 0(a), 0, 0
        psq_l  bxy, 0(b), 0, 0
        psq_l  az, 8(a), 1, 0
        psq_l  bz, 8(b), 1, 0
        ps_sub axy, axy, bxy
        ps_sub az, az, bz
        psq_st axy, 0(dst), 0, 0
        psq_st az, 8(dst), 1, 0
    }
#else // clang-format on
    C_VECSubtract(a, b, dst);
#endif
}

/* dst = a - b + c */
PSVEC_INLINE void SubAddVec(register Vec *dst, register Vec *a, register Vec *b, register Vec *c) {
#ifdef __MWERKS__ // clang-format off
    register f32 axy;
    register f32 az;
    register f32 bxy;
    register f32 bz;
    register f32 cxy;
    register f32 cz;

    asm {
        psq_l  axy, 0(a), 0, 0
        psq_l  bxy, 0(b), 0, 0
        psq_l  az, 8(a), 1, 0
        psq_l  bz, 8(b), 1, 0
        ps_sub axy, axy, bxy
        ps_sub az, az, bz
        psq_l  cxy, 0(c), 0, 0
        psq_l  cz, 8(c), 1, 0
        ps_add axy, axy, cxy
        ps_add az, az, cz
        psq_st axy, 0(dst), 0, 0
        psq_st az, 8(dst), 1, 0
    }
#else // clang-format on
    Vec diff;

    C_VECSubtract(a, b, &diff);
    C_VECAdd(&diff, c, dst);
#endif
}

/* dst = a * b, component by component */
PSVEC_INLINE void MulVec(register Vec *dst, register Vec *a, register Vec *b) {
#ifdef __MWERKS__ // clang-format off
    register f32 axy;
    register f32 az;
    register f32 bxy;
    register f32 bz;

    asm {
        psq_l  axy, 0(a), 0, 0
        psq_l  bxy, 0(b), 0, 0
        psq_l  az, 8(a), 1, 0
        psq_l  bz, 8(b), 1, 0
        ps_mul axy, axy, bxy
        ps_mul az, az, bz
        psq_st axy, 0(dst), 0, 0
        psq_st az, 8(dst), 1, 0
    }
#else // clang-format on
    dst->x = a->x * b->x;
    dst->y = a->y * b->y;
    dst->z = a->z * b->z;
#endif
}

/* dst = (a - b) * k */
PSVEC_INLINE void SubScaleVec(register Vec *dst, register Vec *a, register Vec *b, register f32 k) {
#ifdef __MWERKS__ // clang-format off
    register f32 axy;
    register f32 az;
    register f32 bxy;
    register f32 bz;

    asm {
        psq_l    axy, 0(a), 0, 0
        psq_l    bxy, 0(b), 0, 0
        psq_l    az, 8(a), 1, 0
        psq_l    bz, 8(b), 1, 0
        ps_sub   axy, axy, bxy
        ps_sub   az, az, bz
        ps_muls0 axy, axy, k
        ps_muls0 az, az, k
        psq_st   axy, 0(dst), 0, 0
        psq_st   az, 8(dst), 1, 0
    }
#else // clang-format on
    C_VECSubtract(a, b, dst);
    C_VECScale(dst, dst, k);
#endif
}

/* dst[0..3] = (a[0..3] - b[0..3]) * k, two lanes at a time */
PSVEC_INLINE void SubScaleFloat4(register f32 *dst, register f32 *a, register f32 *b, register f32 k) {
#ifdef __MWERKS__ // clang-format off
    register f32 axy;
    register f32 azw;
    register f32 bxy;
    register f32 bzw;

    asm {
        psq_l    axy, 0(a), 0, 0
        psq_l    bxy, 0(b), 0, 0
        psq_l    azw, 8(a), 0, 0
        ps_sub   axy, axy, bxy
        psq_l    bzw, 8(b), 0, 0
        ps_sub   azw, azw, bzw
        ps_muls0 axy, axy, k
        ps_muls0 azw, azw, k
        psq_st   axy, 0(dst), 0, 0
        psq_st   azw, 8(dst), 0, 0
    }
#else // clang-format on
    s32 i;

    for (i = 0; i < 4; i++) {
        dst[i] = (a[i] - b[i]) * k;
    }
#endif
}

/* dst = a - b on two-float pairs */
PSVEC_INLINE void SubFloat2(register f32 *dst, register f32 *a, register f32 *b) {
#ifdef __MWERKS__ // clang-format off
    register f32 ap;
    register f32 bp;

    asm {
        psq_l  bp, 0(b), 0, 0
        psq_l  ap, 0(a), 0, 0
        ps_sub ap, ap, bp
        psq_st ap, 0(dst), 0, 0
    }
#else // clang-format on
    dst[0] = a[0] - b[0];
    dst[1] = a[1] - b[1];
#endif
}

/* a[0] * b[1] - a[1] * b[0]: the 2D cross product of two pairs. Its only
 * caller is TopFaceContains (SweepCollision.c). */
PSVEC_INLINE f32 CrossFloat2(register f32 *a, register f32 *b) {
#ifdef __MWERKS__ // clang-format off
    register f32 ap;
    register f32 t;
    register f32 bp;

    asm {
        psq_l      ap, 0(a), 0, 0
        psq_l      bp, 0(b), 0, 0
        ps_merge10 bp, bp, bp
        ps_mul     t, ap, bp
        ps_merge10 bp, t, t
        ps_sub     t, t, bp
    }
    return t;
#else // clang-format on
    return a[0] * b[1] - a[1] * b[0];
#endif
}

/* dst = {a.x - b.x, 0, a.z - b.z}: single-element loads fill y with 1.0
 * on both sides, so y subtracts to zero. */
PSVEC_INLINE void SubVecXZ(register Vec *dst, register Vec *a, register Vec *b) {
#ifdef __MWERKS__ // clang-format off
    register f32 ax;
    register f32 az;
    register f32 bx;
    register f32 bz;

    asm {
        psq_l  ax, 0(a), 1, 0
        psq_l  bx, 0(b), 1, 0
        psq_l  az, 8(a), 1, 0
        psq_l  bz, 8(b), 1, 0
        ps_sub ax, ax, bx
        ps_sub az, az, bz
        psq_st ax, 0(dst), 0, 0
        psq_st az, 8(dst), 1, 0
    }
#else // clang-format on
    dst->x = a->x - b->x;
    dst->y = 0.0f;
    dst->z = a->z - b->z;
#endif
}

/* dst = a - {b.x, 1.0, b.z}: b's x and z are single-element loads, which
 * fill y with 1.0, so dst.y is a.y - 1.0. */
PSVEC_INLINE void SubVecSingleXZ(register Vec *dst, register Vec *a, register Vec *b) {
#ifdef __MWERKS__ // clang-format off
    register f32 axy;
    register f32 az;
    register f32 bx;
    register f32 bz;

    asm {
        psq_l  axy, 0(a), 0, 0
        psq_l  bx, 0(b), 1, 0
        psq_l  az, 8(a), 1, 0
        psq_l  bz, 8(b), 1, 0
        ps_sub axy, axy, bx
        ps_sub az, az, bz
        psq_st axy, 0(dst), 0, 0
        psq_st az, 8(dst), 1, 0
    }
#else // clang-format on
    dst->x = a->x - b->x;
    dst->y = a->y - 1.0f;
    dst->z = a->z - b->z;
#endif
}

/* dst = (a + b) * 0.5 */
PSVEC_INLINE void MidpointVec(register Vec *dst, register Vec *a, register Vec *b) {
#ifdef __MWERKS__ // clang-format off
    register f32 axy;
    register f32 az;
    register f32 bxy;
    register f32 bz;

    asm {
        psq_l  axy, 0(a), 0, 0
        psq_l  bxy, 0(b), 0, 0
        psq_l  az, 8(a), 1, 0
        ps_add axy, axy, bxy
        psq_l  bz, 8(b), 1, 0
        lfs    bxy, kHalf
        ps_add az, az, bz
        ps_mul axy, axy, bxy
        ps_mul az, az, bxy
        psq_st axy, 0(dst), 0, 0
        psq_st az, 8(dst), 1, 0
    }
#else // clang-format on
    C_VECAdd(a, b, dst);
    C_VECScale(dst, dst, 0.5f);
#endif
}

/* dst = (a + b + c + d) * 0.25; `xy` is reused for the 0.25 */
PSVEC_INLINE void AverageVec4(register Vec *dst, register Vec *a, register Vec *b, register Vec *c, register Vec *d) {
#ifdef __MWERKS__ // clang-format off
    register f32 sumxy;
    register f32 sumz;
    register f32 xy;
    register f32 z;
    register const f32 *pQuarter = &kQuarter;

    asm {
        psq_l  sumxy, 0(a), 0, 0
        psq_l  xy, 0(b), 0, 0
        psq_l  sumz, 8(a), 1, 0
        ps_add sumxy, sumxy, xy
        psq_l  z, 8(b), 1, 0
        psq_l  xy, 0(c), 0, 0
        ps_add sumz, sumz, z
        psq_l  z, 8(c), 1, 0
        ps_add sumxy, sumxy, xy
        psq_l  xy, 0(d), 0, 0
        ps_add sumz, sumz, z
        psq_l  z, 8(d), 1, 0
        ps_add sumxy, sumxy, xy
        lfs    xy, 0(pQuarter)
        ps_add sumz, sumz, z
        ps_mul sumxy, sumxy, xy
        ps_mul sumz, sumz, xy
        psq_st sumxy, 0(dst), 0, 0
        psq_st sumz, 8(dst), 1, 0
    }
#else // clang-format on
    C_VECAdd(a, b, dst);
    C_VECAdd(dst, c, dst);
    C_VECAdd(dst, d, dst);
    C_VECScale(dst, dst, 0.25f);
#endif
}

/* dst = a * k + b */
PSVEC_INLINE void ScaleAddVec(register Vec *dst, register Vec *a, register f32 k, register Vec *b) {
#ifdef __MWERKS__ // clang-format off
    register f32 axy;
    register f32 az;
    register f32 bxy;
    register f32 bz;

    asm {
        psq_l     axy, 0(a), 0, 0
        psq_l     az, 8(a), 1, 0
        psq_l     bxy, 0(b), 0, 0
        psq_l     bz, 8(b), 1, 0
        ps_madds0 axy, axy, k, bxy
        ps_madds0 az, az, k, bz
        psq_st    axy, 0(dst), 0, 0
        psq_st    az, 8(dst), 1, 0
    }
#else // clang-format on
    dst->x = a->x * k + b->x;
    dst->y = a->y * k + b->y;
    dst->z = a->z * k + b->z;
#endif
}

/* dst = a * ka + b * kb + c * kc + d * kd, accumulated in registers */
PSVEC_INLINE void BlendVec4(register Vec *dst, register Vec *a, register f32 ka, register Vec *b, register f32 kb,
                            register Vec *c, register f32 kc, register Vec *d, register f32 kd) {
#ifdef __MWERKS__ // clang-format off
    register f32 pxy;
    register f32 pz;
    register f32 accxy;
    register f32 accz;

    asm {
        psq_l     pxy, 0(a), 0, 0
        psq_l     pz, 8(a), 1, 0
        ps_muls0  accxy, pxy, ka
        psq_l     pxy, 0(b), 0, 0
        ps_muls0  accz, pz, ka
        psq_l     pz, 8(b), 1, 0
        ps_madds0 accxy, pxy, kb, accxy
        psq_l     pxy, 0(c), 0, 0
        ps_madds0 accz, pz, kb, accz
        psq_l     pz, 8(c), 1, 0
        ps_madds0 accxy, pxy, kc, accxy
        psq_l     pxy, 0(d), 0, 0
        ps_madds0 accz, pz, kc, accz
        psq_l     pz, 8(d), 1, 0
        ps_madds0 accxy, pxy, kd, accxy
        ps_madds0 accz, pz, kd, accz
        psq_st    accxy, 0(dst), 0, 0
        psq_st    accz, 8(dst), 1, 0
    }
#else // clang-format on
    dst->x = a->x * ka + b->x * kb + c->x * kc + d->x * kd;
    dst->y = a->y * ka + b->y * kb + c->y * kc + d->y * kd;
    dst->z = a->z * ka + b->z * kb + c->z * kc + d->z * kd;
#endif
}

/* BlendVec4 as a statement macro. The caller's arguments must be `register`
 * variables. */
#ifdef __MWERKS__ // clang-format off
#define BLEND_VEC4(dst, a, ka, b, kb, c, kc, d, kd)                         \
    {                                                                        \
        register f32 pxy;                                                    \
        register f32 pz;                                                     \
        register f32 accxy;                                                  \
        register f32 accz;                                                   \
        asm {                                                                \
            psq_l     pxy, 0(a), 0, 0;                                       \
            psq_l     pz, 8(a), 1, 0;                                        \
            ps_muls0  accxy, pxy, ka;                                        \
            psq_l     pxy, 0(b), 0, 0;                                       \
            ps_muls0  accz, pz, ka;                                          \
            psq_l     pz, 8(b), 1, 0;                                        \
            ps_madds0 accxy, pxy, kb, accxy;                                 \
            psq_l     pxy, 0(c), 0, 0;                                       \
            ps_madds0 accz, pz, kb, accz;                                    \
            psq_l     pz, 8(c), 1, 0;                                        \
            ps_madds0 accxy, pxy, kc, accxy;                                 \
            psq_l     pxy, 0(d), 0, 0;                                       \
            ps_madds0 accz, pz, kc, accz;                                    \
            psq_l     pz, 8(d), 1, 0;                                        \
            ps_madds0 accxy, pxy, kd, accxy;                                 \
            ps_madds0 accz, pz, kd, accz;                                    \
            psq_st    accxy, 0(dst), 0, 0;                                   \
            psq_st    accz, 8(dst), 1, 0                                     \
        }                                                                    \
    }
#else // clang-format on
#define BLEND_VEC4(dst, a, ka, b, kb, c, kc, d, kd) BlendVec4(dst, a, ka, b, kb, c, kc, d, kd)
#endif

/* p = (p - pivot) * k + pivot, for one {x, y} pair */
PSVEC_INLINE void ScalePointAboutPivot(register f32 *p, register f32 *pivot, register f32 k) {
#ifdef __MWERKS__ // clang-format off
    register f32 pivotXY;
    register f32 xy;

    asm {
        psq_l     pivotXY, 0(pivot), 0, 0
        psq_l     xy, 0(p), 0, 0
        ps_sub    xy, xy, pivotXY
        ps_madds0 xy, xy, k, pivotXY
        psq_st    xy, 0(p), 0, 0
    }
#else // clang-format on
    p[0] = (p[0] - pivot[0]) * k + pivot[0];
    p[1] = (p[1] - pivot[1]) * k + pivot[1];
#endif
}

PSVEC_INLINE f32 DotVec(register Vec *a, register Vec *b) {
#ifdef __MWERKS__ // clang-format off
    register f32 axy;
    register f32 az;
    register f32 bxy;
    register f32 bz;

    asm {
        psq_l   axy, 0(a), 0, 0
        psq_l   bxy, 0(b), 0, 0
        psq_l   az, 8(a), 1, 0
        psq_l   bz, 8(b), 1, 0
        ps_mul  axy, axy, bxy
        ps_madd az, az, bz, axy
        ps_sum0 axy, az, axy, axy
    }
    return axy;
#else // clang-format on
    return C_VECDotProduct(a, b);
#endif
}

/* dst = {src.x, src.y, src.z, 1}: the quaternion with `src` as its vector part and w = 1 */
PSVEC_INLINE void VecToQuatW1(register Quaternion *dst, register const Vec *src) {
#ifdef __MWERKS__ // clang-format off
    register f32 xy;
    register f32 zw;

    asm {
        psq_l  xy, 0(src), 0, 0
        psq_l  zw, 8(src), 1, 0
        psq_st xy, 0(dst), 0, 0
        psq_st zw, 8(dst), 0, 0
    }
#else // clang-format on
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = 1.0f;
#endif
}

/* a . b over all four components of two quaternions */
PSVEC_INLINE f32 DotQuat(register Quaternion *a, register Quaternion *b) {
#ifdef __MWERKS__ // clang-format off
    register f32 axy;
    register f32 azw;
    register f32 bxy;
    register f32 bzw;

    asm {
        psq_l   axy, 0(a), 0, 0
        psq_l   bxy, 0(b), 0, 0
        psq_l   azw, 8(a), 0, 0
        ps_mul  axy, axy, bxy
        psq_l   bzw, 8(b), 0, 0
        ps_madd azw, azw, bzw, axy
        ps_sum0 azw, azw, azw, azw
    }
    return azw;
#else // clang-format on
    return a->x * b->x + a->y * b->y + a->z * b->z + a->w * b->w;
#endif
}

/* proj = n * (v . n); dst = v - proj */
PSVEC_INLINE void RejectVec(register Vec *dst, register Vec *proj, register Vec *v, register Vec *n) {
#ifdef __MWERKS__ // clang-format off
    register f32 vxy;
    register f32 rz;
    register f32 t;
    register f32 vz;
    register f32 nxy;
    register f32 nz;

    asm {
        psq_l    t, 0(v), 0, 0
        psq_l    nxy, 0(n), 0, 0
        psq_l    vz, 8(v), 1, 0
        ps_mul   t, t, nxy
        psq_l    nz, 8(n), 1, 0
        ps_mr    rz, vz
        psq_l    vxy, 0(v), 0, 0
        ps_madd  vz, vz, nz, t
        ps_sum0  t, vz, t, t
        ps_muls0 nxy, nxy, t
        ps_muls0 vz, nz, t
        ps_sub   vxy, vxy, nxy
        psq_st   nxy, 0(proj), 0, 0
        ps_sub   rz, rz, vz
        psq_st   vz, 8(proj), 1, 0
        psq_st   vxy, 0(dst), 0, 0
        psq_st   rz, 8(dst), 1, 0
    }
#else // clang-format on
    C_VECScale(n, proj, C_VECDotProduct(v, n));
    C_VECSubtract(v, proj, dst);
#endif
}

/* RejectVec, scaling the normal's z in its own register for the projection's
 * z. */
PSVEC_INLINE void RejectVecScaleNz(register Vec *dst, register Vec *proj, register Vec *v, register Vec *n) {
#ifdef __MWERKS__ // clang-format off
    register f32 vxy;
    register f32 rz;
    register f32 t;
    register f32 vz;
    register f32 nxy;
    register f32 nz;

    asm {
        psq_l    t, 0(v), 0, 0
        psq_l    nxy, 0(n), 0, 0
        psq_l    vz, 8(v), 1, 0
        ps_mul   t, t, nxy
        psq_l    nz, 8(n), 1, 0
        ps_mr    rz, vz
        psq_l    vxy, 0(v), 0, 0
        ps_madd  vz, vz, nz, t
        ps_sum0  t, vz, t, t
        ps_muls0 nxy, nxy, t
        ps_muls0 nz, nz, t
        ps_sub   vxy, vxy, nxy
        psq_st   nxy, 0(proj), 0, 0
        ps_sub   rz, rz, nz
        psq_st   nz, 8(proj), 1, 0
        psq_st   vxy, 0(dst), 0, 0
        psq_st   rz, 8(dst), 1, 0
    }
#else // clang-format on
    C_VECScale(n, proj, C_VECDotProduct(v, n));
    C_VECSubtract(v, proj, dst);
#endif
}

/* RejectVecScaleNz, building the projection's xy in the register that held
 * v's z once the dot product is done. */
PSVEC_INLINE void RejectVecScaleNzReuseVz(register Vec *dst, register Vec *proj, register Vec *v, register Vec *n) {
#ifdef __MWERKS__ // clang-format off
    register f32 vxy;
    register f32 rz;
    register f32 t;
    register f32 vz;
    register f32 nxy;
    register f32 nz;

    asm {
        psq_l    t, 0(v), 0, 0
        psq_l    nxy, 0(n), 0, 0
        psq_l    vz, 8(v), 1, 0
        ps_mul   t, t, nxy
        psq_l    nz, 8(n), 1, 0
        ps_mr    rz, vz
        psq_l    vxy, 0(v), 0, 0
        ps_madd  vz, vz, nz, t
        ps_sum0  t, vz, t, t
        ps_muls0 vz, nxy, t
        ps_muls0 nz, nz, t
        ps_sub   vxy, vxy, vz
        psq_st   vz, 0(proj), 0, 0
        ps_sub   rz, rz, nz
        psq_st   nz, 8(proj), 1, 0
        psq_st   vxy, 0(dst), 0, 0
        psq_st   rz, 8(dst), 1, 0
    }
#else // clang-format on
    C_VECScale(n, proj, C_VECDotProduct(v, n));
    C_VECSubtract(v, proj, dst);
#endif
}

/* proj = n * (n . v); dst = v - proj: RejectVec's result, with `n` loaded
 * twice (once for the dot product, once for the scaling) */
PSVEC_INLINE void RejectVecByNormal(register Vec *dst, register Vec *proj, register Vec *v, register Vec *n) {
#ifdef __MWERKS__ // clang-format off
    register f32 t;
    register f32 nz;
    register f32 vxy;
    register f32 nxy;
    register f32 vz;
    register f32 rz;

    asm {
        psq_l    t, 0(n), 0, 0
        psq_l    nz, 8(n), 1, 0
        psq_l    vxy, 0(v), 0, 0
        ps_mul   t, t, vxy
        psq_l    nxy, 0(n), 0, 0
        ps_mr    rz, nz
        psq_l    vz, 8(v), 1, 0
        ps_madd  nz, nz, vz, t
        ps_sum0  t, nz, t, t
        ps_muls0 nxy, nxy, t
        ps_muls0 rz, rz, t
        ps_sub   vxy, vxy, nxy
        psq_st   nxy, 0(proj), 0, 0
        ps_sub   vz, vz, rz
        psq_st   rz, 8(proj), 1, 0
        psq_st   vxy, 0(dst), 0, 0
        psq_st   vz, 8(dst), 1, 0
    }
#else // clang-format on
    C_VECScale(n, proj, C_VECDotProduct(n, v));
    C_VECSubtract(v, proj, dst);
#endif
}

/* proj = n * -(v . n); dst = v - proj (that is, v + n * (v . n)) */
PSVEC_INLINE void AddProjectionVec(register Vec *dst, register Vec *proj, register Vec *v, register Vec *n) {
#ifdef __MWERKS__ // clang-format off
    register f32 rxy;
    register f32 rz;
    register f32 vz;
    register f32 nxy;
    register f32 nz;
    register f32 t;
    register f32 k;

    asm {
        psq_l    nxy, 0(n), 0, 0
        psq_l    nz, 8(n), 1, 0
        psq_l    vz, 8(v), 1, 0
        ps_mr    rz, vz
        psq_l    t, 0(v), 0, 0
        ps_mr    rxy, t
        ps_mul   t, t, nxy
        ps_madd  vz, vz, nz, t
        ps_sum0  t, vz, t, t
        fneg     k, t
        ps_muls0 nxy, nxy, k
        ps_muls0 t, nz, k
        ps_sub   rxy, rxy, nxy
        psq_st   nxy, 0(proj), 0, 0
        ps_sub   rz, rz, t
        psq_st   t, 8(proj), 1, 0
        psq_st   rxy, 0(dst), 0, 0
        psq_st   rz, 8(dst), 1, 0
    }
#else // clang-format on
    C_VECScale(n, proj, -C_VECDotProduct(v, n));
    C_VECSubtract(v, proj, dst);
#endif
}

/* dst = v - n * (v . n), with -(v . n) as the madd scale */
PSVEC_INLINE void ProjectToPlaneVec(register Vec *dst, register Vec *v, register Vec *n) {
#ifdef __MWERKS__ // clang-format off
    register f32 nxy;
    register f32 rz;
    register f32 t;
    register f32 nz;
    register f32 vxy;
    register f32 vz;
    register f32 k;

    asm {
        psq_l     vxy, 0(v), 0, 0
        psq_l     vz, 8(v), 1, 0
        psq_l     t, 0(n), 0, 0
        psq_l     nz, 8(n), 1, 0
        ps_mul    t, t, vxy
        psq_l     nxy, 0(n), 0, 0
        ps_mr     rz, nz
        ps_madd   nz, nz, vz, t
        ps_sum0   t, nz, t, t
        fneg      k, t
        ps_madds0 nxy, nxy, k, vxy
        ps_madds0 rz, rz, k, vz
        psq_st    nxy, 0(dst), 0, 0
        psq_st    rz, 8(dst), 1, 0
    }
#else // clang-format on
    Vec proj;

    C_VECScale(n, &proj, C_VECDotProduct(v, n));
    C_VECSubtract(v, &proj, dst);
#endif
}

/* |a - b|^2 */
PSVEC_INLINE f32 SquareDistVec(register Vec *a, register Vec *b) {
#ifdef __MWERKS__ // clang-format off
    register f32 axy;
    register f32 az;
    register f32 bxy;
    register f32 bz;

    asm {
        psq_l   axy, 0(a), 0, 0
        psq_l   bxy, 0(b), 0, 0
        ps_sub  axy, axy, bxy
        psq_l   az, 8(a), 1, 0
        psq_l   bz, 8(b), 1, 0
        ps_sub  az, az, bz
        ps_mul  axy, axy, axy
        ps_madd az, az, az, axy
        ps_sum0 axy, az, axy, axy
    }
    return axy;
#else // clang-format on
    return C_VECSquareDistance(a, b);
#endif
}

/* a.x * b.x + a.z * b.z. */
PSVEC_INLINE f32 DotVecXZ(register Vec *a, register Vec *b) {
#ifdef __MWERKS__ // clang-format off
    register f32 ax;
    register f32 az;
    register f32 bx;
    register f32 bz;

    ax = a->x;
    az = a->z;
    bx = b->x;
    bz = b->z;
    asm {
        fmuls   ax, ax, bx
        fmadds  ax, az, bz, ax
    }
    return ax;
#else // clang-format on
    return a->x * b->x + a->z * b->z;
#endif
}

/* v.x * v.x + v.z * v.z. */
PSVEC_INLINE f32 SquareLengthXZ(register Vec *v) {
#ifdef __MWERKS__ // clang-format off
    register f32 x;
    register f32 z;

    x = v->x;
    z = v->z;
    asm {
        fmuls   x, x, x
        fmadds  x, z, z, x
    }
    return x;
#else // clang-format on
    return v->x * v->x + v->z * v->z;
#endif
}

/* (a->x - b->x)^2 + (a->z - b->z)^2: SquareDistVec in the ground plane.
 * The one shared XZ distance. Its loads are inside the asm, so callers
 * reload what it reads. */
PSVEC_INLINE f32 SquareDistXZ(register Vec *a, register Vec *b) {
#ifdef __MWERKS__ // clang-format off
    register f32 dx;
    register f32 dz;
    register f32 bx;
    register f32 bz;

    asm {
        lfs     dx, 0(a)
        lfs     bx, 0(b)
        lfs     dz, 8(a)
        lfs     bz, 8(b)
        fsubs   dx, dx, bx
        fsubs   dz, dz, bz
        fmuls   dx, dx, dx
        fmadds  dx, dz, dz, dx
    }
    return dx;
#else // clang-format on
    f32 dx = a->x - b->x;
    f32 dz = a->z - b->z;

    return dx * dx + dz * dz;
#endif
}

/* dst = src * k per channel, through GQR2 (u8 loads and saturating u8
 * stores, set up by the game at boot). */
PSVEC_INLINE void ScaleColor(register GXColor *dst, register GXColor *src, register f32 k) {
#ifdef __MWERKS__ // clang-format off
    register f32 rg;
    register f32 ba;

    asm {
        psq_l    rg, 0(src), 0, 2
        psq_l    ba, 2(src), 0, 2
        ps_muls0 rg, rg, k
        ps_muls0 ba, ba, k
        psq_st   rg, 0(dst), 0, 2
        psq_st   ba, 2(dst), 0, 2
    }
#else // clang-format on
    u8 *in = (u8 *) src;
    u8 *out = (u8 *) dst;
    s32 i;

    for (i = 0; i < 4; i++) {
        f32 v = in[i] * k;

        out[i] = v <= 0.0f ? 0 : v >= 255.0f ? 255 : (u8) v;
    }
#endif
}

/* dst = a + (b - a) * t per channel, through GQR2 (u8 loads and saturating u8
 * stores). The multiply is a full ps_madd, so `t` is applied to both halves
 * of each pair. */
PSVEC_INLINE void LerpColor(register GXColor *dst, register GXColor *a, register GXColor *b, register f32 t) {
#ifdef __MWERKS__ // clang-format off
    register f32 lo;
    register f32 hi;

    asm {
        psq_l    lo, 0(a), 0, 2
        psq_l    hi, 0(b), 0, 2
        ps_sub   hi, hi, lo
        ps_madd  lo, hi, t, lo
        psq_st   lo, 0(dst), 0, 2
        psq_l    lo, 2(a), 0, 2
        psq_l    hi, 2(b), 0, 2
        ps_sub   hi, hi, lo
        ps_madd  lo, hi, t, lo
        psq_st   lo, 2(dst), 0, 2
    }
#else // clang-format on
    u8 *in = (u8 *) a;
    u8 *to = (u8 *) b;
    u8 *out = (u8 *) dst;
    s32 i;

    for (i = 0; i < 4; i++) {
        f32 v = in[i] + (to[i] - in[i]) * t;

        out[i] = v <= 0.0f ? 0 : v >= 255.0f ? 255 : (u8) v;
    }
#endif
}

/* The pair every u8 -> float color dequantize multiplies by (StepTrailPool and
 * the level-state color blend). */

/* dst[0..3] = the r, g, b, a bytes of the packed color at `src` as floats times `scale` (a pair), through
 * GQR2 (u8 loads). Returns the scale pair it loaded, for UnpackColor4fK. */
PSVEC_INLINE PsPair UnpackColor4f(register f32 *dst, register void *src, f32 *scale) {
#ifdef __MWERKS__ // clang-format off
    register f32 rg;
    register f32 ba;
    register PsPair k;
    register f32 *kp;

    asm {
        psq_l    rg, 0(src), 0, 2
        psq_l    ba, 2(src), 0, 2
    }
    kp = scale;
    asm {
        psq_l    k, 0(kp), 0, 0
        ps_mul   rg, rg, k
        ps_mul   ba, ba, k
        psq_st   rg, 0(dst), 0, 0
        psq_st   ba, 8(dst), 0, 0
    }
    return k;
#else // clang-format on
    u32 packed;
    const u8 *rgba;
    PsPair k;

    __builtin_memcpy(&packed, src, 4); /* `src` may be a GXColor */
    rgba = KERO_COLOR_BYTES(packed);

    k.ps0 = scale[0];
    k.ps1 = scale[1];
    dst[0] = rgba[0] * scale[0];
    dst[1] = rgba[1] * scale[1];
    dst[2] = rgba[2] * scale[0];
    dst[3] = rgba[3] * scale[1];
    return k;
#endif
}

/* UnpackColor4f with the scale pair already loaded (the one UnpackColor4f
 * returned). */
PSVEC_INLINE void UnpackColor4fK(register f32 *dst, register void *src, register PsPair k) {
#ifdef __MWERKS__ // clang-format off
    register f32 rg;
    register f32 ba;

    asm {
        psq_l    rg, 0(src), 0, 2
        psq_l    ba, 2(src), 0, 2
        ps_mul   rg, rg, k
        ps_mul   ba, ba, k
        psq_st   rg, 0(dst), 0, 0
        psq_st   ba, 8(dst), 0, 0
    }
#else // clang-format on
    u32 packed;
    const u8 *rgba;

    __builtin_memcpy(&packed, src, 4); /* `src` may be a GXColor */
    rgba = KERO_COLOR_BYTES(packed);
    dst[0] = rgba[0] * k.ps0;
    dst[1] = rgba[1] * k.ps1;
    dst[2] = rgba[2] * k.ps0;
    dst[3] = rgba[3] * k.ps1;
#endif
}

/* dst = color[0..3] * 255 as a packed 0xRRGGBBAA color, through GQR2 (set up for u8 stores
 * by the game at boot), which saturates. */
PSVEC_INLINE void QuantizeColor4f(register void *dst, register f32 *color) {
#ifdef __MWERKS__ // clang-format off
    register f32 rg;
    register f32 ba;
    register f32 scale;
    register const f32 *pScale = g_colorQuantizeScale255;

    asm {
        psq_l  rg, 0(color), 0, 0
        psq_l  scale, 0(pScale), 0, 0
        psq_l  ba, 8(color), 0, 0
        ps_mul rg, rg, scale
        ps_mul ba, ba, scale
        psq_st rg, 0(dst), 0, 2
        psq_st ba, 2(dst), 0, 2
    }
#else // clang-format on
    u8 rgba[4];
    s32 i;

    for (i = 0; i < 4; i++) {
        f32 v = color[i] * g_colorQuantizeScale255[0];

        rgba[i] = v <= 0.0f ? 0 : v >= 255.0f ? 255 : (u8) v;
    }
    {
        u32 packed = (u32) rgba[0] << 24 | (u32) rgba[1] << 16 | (u32) rgba[2] << 8 | rgba[3];

        __builtin_memcpy(dst, &packed, 4);
    }
#endif
}

/* `rgba` (0..1 per channel) quantized to bytes through GQR2. */
static inline GXColor QuantizedColor(f32 *rgba) {
    GXColor quantized;

    QuantizeColor4f(&quantized, rgba);
    return quantized;
}

/* QuantizeColor4f with the scale pair already loaded (PsLoadPair of
 * g_colorQuantizeScale255). */
PSVEC_INLINE void QuantizeColor4fK(register void *dst, register f32 *color, register PsPair scale) {
#ifdef __MWERKS__ // clang-format off
    register f32 rg;
    register f32 ba;

    asm {
        psq_l  rg, 0(color), 0, 0
        psq_l  ba, 8(color), 0, 0
        ps_mul rg, rg, scale
        ps_mul ba, ba, scale
        psq_st rg, 0(dst), 0, 2
        psq_st ba, 2(dst), 0, 2
    }
#else // clang-format on
    u8 rgba[4];
    s32 i;

    for (i = 0; i < 4; i++) {
        f32 v = color[i] * (i & 1 ? scale.ps1 : scale.ps0);

        rgba[i] = v <= 0.0f ? 0 : v >= 255.0f ? 255 : (u8) v;
    }
    {
        u32 packed = (u32) rgba[0] << 24 | (u32) rgba[1] << 16 | (u32) rgba[2] << 8 | rgba[3];

        __builtin_memcpy(dst, &packed, 4);
    }
#endif
}

/* |v|: rsqrte plus one Newton-Raphson step, times the squared length
 * (a zero vector gives 0). `w` holds z, then the zero gate, then the
 * reciprocal root. */
PSVEC_INLINE f32 MagVec(register Vec *v) {
#ifdef __MWERKS__ // clang-format off
    register f32 xy;
    register f32 w;
    register f32 t;
    register f32 coef;
    register const f32 *pZero = &kZeroFloat;
    register const f32 *pCoef = kRsqrtNRCoeffs;

    asm {
        psq_l     xy, 0(v), 0, 0
        psq_l     w, 8(v), 1, 0
        ps_mul    xy, xy, xy
        psq_l     coef, 0(pCoef), 0, 0
        ps_madd   w, w, w, xy
        ps_sum0.  xy, w, xy, xy
        lfs       w, 0(pZero)
        ps_cmpo0  cr0, w, xy
        beq       done
        ps_rsqrte w, xy
        fmuls     t, w, xy
        ps_nmsub  t, t, w, coef
        ps_muls1  w, w, coef
        fmuls     w, w, t
        fmuls     xy, xy, w
    done:
    }
    return xy;
#else // clang-format on
    return C_VECMag(v);
#endif
}

/* dst = a x b, PSVECCrossProduct's sequence */
PSVEC_INLINE void CrossVec(register Vec *a, register Vec *b, register Vec *dst) {
#ifdef __MWERKS__ // clang-format off
    register f32 axy;
    register f32 bxy;
    register f32 az;
    register f32 bz;
    register f32 byx;

    asm {
        psq_l      bxy, 0(b), 0, 0
        lfs        az, 8(a)
        psq_l      axy, 0(a), 0, 0
        ps_merge10 byx, bxy, bxy
        lfs        bz, 8(b)
        ps_mul     az, bxy, az
        ps_muls0   bxy, bxy, axy
        ps_msub    az, axy, bz, az
        ps_msub    axy, axy, byx, bxy
        ps_merge11 bxy, az, az
        ps_merge01 axy, az, axy
        psq_st     bxy, 0(dst), 1, 0
        ps_neg     axy, axy
        psq_st     axy, 4(dst), 0, 0
    }
#else // clang-format on
    C_VECCrossProduct(a, b, dst);
#endif
}

/* q = conjugate of q (x, y and z negated, w kept), in place */
PSVEC_INLINE void ConjugateQuatInPlace(register Quaternion *q) {
#ifdef __MWERKS__ // clang-format off
    register f32 xy;
    register f32 zw;
    register f32 negZw;

    asm {
        psq_l      zw, 8(q), 0, 0
        psq_l      xy, 0(q), 0, 0
        ps_neg     negZw, zw
        ps_neg     xy, xy
        ps_merge01 zw, negZw, zw
        psq_st     xy, 0(q), 0, 0
        psq_st     zw, 8(q), 0, 0
    }
#else // clang-format on
    q->x = -q->x;
    q->y = -q->y;
    q->z = -q->z;
#endif
}

/* dst = src, dequantized through the OS_FASTCAST_S16 GQR */
PSVEC_INLINE void S16VecToVec(register Vec *dst, register S16Vec *src) {
#ifdef __MWERKS__ // clang-format off
    register f32 xy;
    register f32 z;

    asm {
        psq_l  xy, 0(src), 0, OS_FASTCAST_S16
        psq_l  z, 4(src), 1, OS_FASTCAST_S16
        psq_st xy, 0(dst), 0, 0
        psq_st z, 8(dst), 1, 0
    }
#else // clang-format on
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
#endif
}

/* dst = a + (b - a) * t */
PSVEC_INLINE void LerpVec(register Vec *dst, register Vec *a, register Vec *b, register f32 t) {
#ifdef __MWERKS__ // clang-format off
    register f32 bxy;
    register f32 bz;
    register f32 az;
    register f32 axy;

    asm {
        psq_l     axy, 0(a), 0, 0
        psq_l     bxy, 0(b), 0, 0
        psq_l     az, 8(a), 1, 0
        psq_l     bz, 8(b), 1, 0
        ps_sub    bxy, bxy, axy
        ps_sub    bz, bz, az
        ps_madds0 bxy, bxy, t, axy
        ps_madds0 bz, bz, t, az
        psq_st    bxy, 0(dst), 0, 0
        psq_st    bz, 8(dst), 1, 0
    }
#else // clang-format on
    dst->x = a->x + (b->x - a->x) * t;
    dst->y = a->y + (b->y - a->y) * t;
    dst->z = a->z + (b->z - a->z) * t;
#endif
}

/* dst = a + (b - a) * t on s16 triples quantized through GQR6 (as
 * PSVEC_GQR6_FIXED14 sets it), loaded and stored */
PSVEC_INLINE void LerpS16VecGQR6(register s16 *dst, register s16 *a, register s16 *b, register f32 t) {
#ifdef __MWERKS__ // clang-format off
    register f32 bxy;
    register f32 bz;
    register f32 az;
    register f32 axy;

    asm {
        psq_l     axy, 0(a), 0, 6
        psq_l     az, 4(a), 1, 6
        psq_l     bxy, 0(b), 0, 6
        psq_l     bz, 4(b), 1, 6
        ps_sub    bxy, bxy, axy
        ps_sub    bz, bz, az
        ps_madds0 bxy, bxy, t, axy
        ps_madds0 bz, bz, t, az
        psq_st    bxy, 0(dst), 0, 6
        psq_st    bz, 4(dst), 1, 6
    }
#else // clang-format on
    dst[0] = (s16) (a[0] + (b[0] - a[0]) * t);
    dst[1] = (s16) (a[1] + (b[1] - a[1]) * t);
    dst[2] = (s16) (a[2] + (b[2] - a[2]) * t);
#endif
}

/* dst = src, dequantized through GQR6 (PSVEC_GQR6_FIXED14 sets it) */
PSVEC_INLINE void S16VecToVecGQR6(register Vec *dst, register S16Vec *src) {
#ifdef __MWERKS__ // clang-format off
    register f32 xy;
    register f32 z;

    asm {
        psq_l  xy, 0(src), 0, 6
        psq_l  z, 4(src), 0, 6
        psq_st xy, 0(dst), 0, 0
        psq_st z, 8(dst), 1, 0
    }
#else // clang-format on
    dst->x = src->x / 16384.0f;
    dst->y = src->y / 16384.0f;
    dst->z = src->z / 16384.0f;
#endif
}

/* dst = src, quantized through GQR6; the s16 after the triple is written as
 * well, as 1.0 (0x4000) */
PSVEC_INLINE void VecToS16VecGQR6(register S16Vec *dst, register Vec *src) {
#ifdef __MWERKS__ // clang-format off
    register f32 xy;
    register f32 z;

    asm {
        psq_l  xy, 0(src), 0, 0
        psq_l  z, 8(src), 1, 0
        psq_st xy, 0(dst), 0, 6
        psq_st z, 4(dst), 0, 6
    }
#else // clang-format on
    s16 *out = (s16 *) dst;

    out[0] = PsQuantizeS16(src->x, 14);
    out[1] = PsQuantizeS16(src->y, 14);
    out[2] = PsQuantizeS16(src->z, 14);
    out[3] = 0x4000;
#endif
}

/* A GQR value quantizing both loads and stores as s16 with `scale`
 * fractional bits. */
#define PSVEC_GQR_S16(scale) (((scale) << 24) | (OS_GQR_S16 << 16) | ((scale) << 8) | OS_GQR_S16)

/* GQR6/GQR7 as the model code sets them: 1/16384 (rotations, normals) and
 * 1/1024 (positions) fixed point. */
#define PSVEC_GQR6_FIXED14 PSVEC_GQR_S16(14)
#define PSVEC_GQR7_FIXED10 PSVEC_GQR_S16(10)

PSVEC_INLINE void SetGQR6(register u32 value) {
#ifdef __MWERKS__ // clang-format off
    asm {
        mtspr GQR6, value
    }
#else // clang-format on
    /* No quantization registers here: the C versions of the GQR6 loads and
     * stores apply the scale themselves. */
    (void) value;
#endif
}

PSVEC_INLINE void SetGQR7(register u32 value) {
#ifdef __MWERKS__ // clang-format off
    asm {
        mtspr GQR7, value
    }
#else // clang-format on
    /* No quantization registers here: the C versions of the GQR7 loads and
     * stores apply the scale themselves. */
    (void) value;
#endif
}

/* {src[0], src[1]} */
PSVEC_INLINE PsPair PsLoadPair(register const f32 *src) {
#ifdef __MWERKS__ // clang-format off
    register PsPair v;

    asm { psq_l v, 0(src), 0, 0 }
    return v;
#else // clang-format on
    PsPair v;

    v.ps0 = src[0];
    v.ps1 = src[1];
    return v;
#endif
}

/* {src[0], src[1]} dequantized through GQR6, which must be set to
 * PSVEC_GQR_S16(fracBits) */
PSVEC_INLINE PsPair PsLoadS16PairGQR6(register s16 *src, s32 fracBits) {
#ifdef __MWERKS__ // clang-format off
    register PsPair v;

    asm { psq_l v, 0(src), 0, 6 }
    return v;
#else // clang-format on
    PsPair v;

    v.ps0 = (f32) src[0] / (1 << fracBits);
    v.ps1 = (f32) src[1] / (1 << fracBits);
    return v;
#endif
}

/* *src dequantized through GQR6 (a one-element load), which must be set to
 * PSVEC_GQR_S16(fracBits) */
PSVEC_INLINE f32 PsLoadS16GQR6(register s16 *src, s32 fracBits) {
#ifdef __MWERKS__ // clang-format off
    register f32 v;

    asm { psq_l v, 0(src), 1, 6 }
    return v;
#else // clang-format on
    return (f32) src[0] / (1 << fracBits);
#endif
}

/* dst[0..1] = v quantized through GQR6, which must be set to
 * PSVEC_GQR_S16(fracBits) */
PSVEC_INLINE void PsStoreS16PairGQR6(register s16 *dst, register PsPair v, s32 fracBits) {
#ifdef __MWERKS__ // clang-format off
    asm { psq_st v, 0(dst), 0, 6 }
#else // clang-format on
    dst[0] = PsQuantizeS16(v.ps0, fracBits);
    dst[1] = PsQuantizeS16(v.ps1, fracBits);
#endif
}

/* {*(s16 *) (base + offset), *(s16 *) (base + offset + 2)} dequantized
 * through GQR6, which must be set to PSVEC_GQR_S16(fracBits); the indexed form
 * adds the byte offset itself instead of taking an address. */
PSVEC_INLINE PsPair PsLoadS16PairIndexedGQR6(register u8 *base, register s32 offset, s32 fracBits) {
#ifdef __MWERKS__ // clang-format off
    register PsPair v;

    asm { psq_lx v, base, offset, 0, 6 }
    return v;
#else // clang-format on
    return PsLoadS16PairGQR6((s16 *) (base + offset), fracBits);
#endif
}

/* dst[0..1] = v */
PSVEC_INLINE void PsStorePair(register f32 *dst, register PsPair v) {
#ifdef __MWERKS__ // clang-format off
    asm { psq_st v, 0(dst), 0, 0 }
#else // clang-format on
    dst[0] = v.ps0;
    dst[1] = v.ps1;
#endif
}

/* a * b per element */
PSVEC_INLINE PsPair PsMul(register PsPair a, register PsPair b) {
#ifdef __MWERKS__ // clang-format off
    register PsPair v;

    asm { ps_mul v, a, b }
    return v;
#else // clang-format on
    PsPair v;

    v.ps0 = a.ps0 * b.ps0;
    v.ps1 = a.ps1 * b.ps1;
    return v;
#endif
}

/* a * b + c per element */
PSVEC_INLINE PsPair PsMadd(register PsPair a, register PsPair b, register PsPair c) {
#ifdef __MWERKS__ // clang-format off
    register PsPair v;

    asm { ps_madd v, a, b, c }
    return v;
#else // clang-format on
    PsPair v;

    v.ps0 = a.ps0 * b.ps0 + c.ps0;
    v.ps1 = a.ps1 * b.ps1 + c.ps1;
    return v;
#endif
}

/* {a.ps1, a.ps0} */
PSVEC_INLINE PsPair PsSwap(register PsPair a) {
#ifdef __MWERKS__ // clang-format off
    register PsPair v;

    asm { ps_merge10 v, a, a }
    return v;
#else // clang-format on
    PsPair v;

    v.ps0 = a.ps1;
    v.ps1 = a.ps0;
    return v;
#endif
}

/* dst = a + (b - a) * t, with a and b dequantized through the
 * OS_FASTCAST_S16 GQR */
PSVEC_INLINE void LerpS16Vec(register Vec *dst, register S16Vec *a, register S16Vec *b, register f32 t) {
#ifdef __MWERKS__ // clang-format off
    register f32 axy;
    register f32 az;
    register f32 bxy;
    register f32 bz;

    asm {
        psq_l     axy, 0(a), 0, OS_FASTCAST_S16
        psq_l     az, 4(a), 1, OS_FASTCAST_S16
        psq_l     bxy, 0(b), 0, OS_FASTCAST_S16
        psq_l     bz, 4(b), 1, OS_FASTCAST_S16
        ps_sub    bxy, bxy, axy
        ps_sub    bz, bz, az
        ps_madds0 bxy, bxy, t, axy
        ps_madds0 bz, bz, t, az
        psq_st    bxy, 0(dst), 0, 0
        psq_st    bz, 8(dst), 1, 0
    }
#else // clang-format on
    dst->x = a->x + (b->x - a->x) * t;
    dst->y = a->y + (b->y - a->y) * t;
    dst->z = a->z + (b->z - a->z) * t;
#endif
}

#endif
