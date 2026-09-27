#ifndef _GAME_PSVEC
#define _GAME_PSVEC

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/SharedConstants.h"

/* MWCC's plain `inline` emits an out-of-line copy where one is needed (see
 * ScaleVec); other compilers need `static inline` to link. */
#ifdef __MWERKS__
#define PSVEC_INLINE inline
#else
#define PSVEC_INLINE static inline
#endif

/* Paired-single Vec helpers. Under MWCC they are `inline` with asm bodies
 * on register variables, so MWCC allocates their registers freely and
 * schedules them together with the surrounding code, as retail's inlined
 * math is. Elsewhere they call the SDK's portable C_VEC* functions (e.g.
 * libPorpoise's), or plain C where the SDK has no equivalent. */

/* 0x800B19D8: TranslateCollisionTree (game/ActorTree.c) needs the out-of-line
 * copy, which MWCC emits right after it. */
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
        psq_l  bxy, 0(b), 0, 0
        psq_l  az, 8(a), 1, 0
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

/* dst = a * k + b */
PSVEC_INLINE void ScaleAddVec(register Vec *dst, register Vec *a, register f32 k, register Vec *b) {
#ifdef __MWERKS__ // clang-format off
    register f32 axy;
    register f32 az;
    register f32 bxy;
    register f32 bz;

    asm {
        psq_l     axy, 0(a), 0, 0
        psq_l     bxy, 0(b), 0, 0
        psq_l     az, 8(a), 1, 0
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

/* p = (p - pivot) * k + pivot, for one {x, y} pair */
PSVEC_INLINE void ScalePointAboutPivot(register f32 *p, register f32 *pivot, register f32 k) {
#ifdef __MWERKS__ // clang-format off
    register f32 xy;
    register f32 pivotXY;

    asm {
        psq_l     xy, 0(p), 0, 0
        psq_l     pivotXY, 0(pivot), 0, 0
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

/* |v|: rsqrte plus one Newton-Raphson step, times the squared length
 * (a zero vector gives 0). `w` holds z, then the zero gate, then the
 * reciprocal root, as retail's register does. */
PSVEC_INLINE f32 MagVec(register Vec *v) {
#ifdef __MWERKS__ // clang-format off
    register f32 xy;
    register f32 w;
    register f32 t;
    register f32 coef;
    register f32 *pZero = &lbl_8029C898;
    register const f32 *pCoef = &kRsqrtNRCoeffs;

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
    register f32 az;
    register f32 bxy;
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

#endif
