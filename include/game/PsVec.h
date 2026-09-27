#ifndef _GAME_PSVEC
#define _GAME_PSVEC

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/SharedConstants.h"

/* Paired-single Vec helpers. They are `inline` with asm bodies on register
 * variables, so MWCC allocates their registers freely and schedules them
 * together with the surrounding code. */

/* 0x800B19D8: TranslateCollisionTree (game/ActorTree.c) needs the out-of-line
 * copy, which MWCC emits right after it. */
inline void AddVecInPlace(register Vec *a, register Vec *b) {
    register f32 axy;
    register f32 az;
    register f32 bxy;
    register f32 bz;

#ifdef __MWERKS__ // clang-format off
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
#endif // clang-format on
}

/* dst = a + b */
inline void AddVec(register Vec *dst, register Vec *a, register Vec *b) {
    register f32 axy;
    register f32 az;
    register f32 bxy;
    register f32 bz;

#ifdef __MWERKS__ // clang-format off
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
#endif // clang-format on
}

/* dst = src * k */
inline void ScaleVec(register Vec *dst, register Vec *src, register f32 k) {
    register f32 xy;
    register f32 z;

#ifdef __MWERKS__ // clang-format off
    asm {
        psq_l    xy, 0(src), 0, 0
        psq_l    z, 8(src), 1, 0
        ps_muls0 xy, xy, k
        ps_muls0 z, z, k
        psq_st   xy, 0(dst), 0, 0
        psq_st   z, 8(dst), 1, 0
    }
#endif // clang-format on
}

/* dst = a - b */
inline void SubVec(register Vec *dst, register Vec *a, register Vec *b) {
    register f32 axy;
    register f32 az;
    register f32 bxy;
    register f32 bz;

#ifdef __MWERKS__ // clang-format off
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
#endif // clang-format on
}

/* dst = a * k + b */
inline void ScaleAddVec(register Vec *dst, register Vec *a, register f32 k, register Vec *b) {
    register f32 axy;
    register f32 az;
    register f32 bxy;
    register f32 bz;

#ifdef __MWERKS__ // clang-format off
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
#endif // clang-format on
}

/* p = (p - pivot) * k + pivot, for one {x, y} pair */
inline void ScalePointAboutPivot(register f32 *p, register f32 *pivot, register f32 k) {
    register f32 xy;
    register f32 pivotXY;

#ifdef __MWERKS__ // clang-format off
    asm {
        psq_l     xy, 0(p), 0, 0
        psq_l     pivotXY, 0(pivot), 0, 0
        ps_sub    xy, xy, pivotXY
        ps_madds0 xy, xy, k, pivotXY
        psq_st    xy, 0(p), 0, 0
    }
#endif // clang-format on
}

inline f32 DotVec(register Vec *a, register Vec *b) {
    register f32 axy;
    register f32 az;
    register f32 bxy;
    register f32 bz;

#ifdef __MWERKS__ // clang-format off
    asm {
        psq_l   axy, 0(a), 0, 0
        psq_l   bxy, 0(b), 0, 0
        psq_l   az, 8(a), 1, 0
        psq_l   bz, 8(b), 1, 0
        ps_mul  axy, axy, bxy
        ps_madd az, az, bz, axy
        ps_sum0 axy, az, axy, axy
    }
#endif // clang-format on
    return axy;
}

/* |v|: rsqrte plus one Newton-Raphson step, times the squared length
 * (a zero vector gives 0). `w` holds z, then the zero gate, then the
 * reciprocal root, as retail's register does. */
inline f32 MagVec(register Vec *v) {
    register f32 xy;
    register f32 w;
    register f32 t;
    register f32 coef;
    register f32 *pZero = &lbl_8029C898;
    register const f32 *pCoef = &kRsqrtNRCoeffs;

#ifdef __MWERKS__ // clang-format off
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
#endif // clang-format on
    return xy;
}

/* dst = a x b, PSVECCrossProduct's sequence */
inline void CrossVec(register Vec *a, register Vec *b, register Vec *dst) {
    register f32 axy;
    register f32 az;
    register f32 bxy;
    register f32 bz;
    register f32 byx;

#ifdef __MWERKS__ // clang-format off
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
#endif // clang-format on
}

#endif
