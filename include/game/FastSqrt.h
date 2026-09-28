#ifndef GAME_FASTSQRT_H
#define GAME_FASTSQRT_H

#include <dolphin/types.h>
#include "game/SharedConstants.h"

/* sqrt(x) as x * rsqrt(x), with three Newton-Raphson refinements of the
 * paired-single estimate. */
static inline f32 FastSqrt(register f32 x) {
    register f32 sq, est, coeffs;
    register const f32 *pCoeffs = &kRsqrtNRCoeffs;
#ifdef __MWERKS__ // clang-format off
    asm {
        psq_l     coeffs, 0(pCoeffs), 0, 0
        ps_rsqrte est, x
        fmuls     sq, est, est
        ps_muls1  est, est, coeffs
        fnmsubs   sq, sq, x, coeffs
        fmuls     est, sq, est
        fmuls     sq, est, est
        ps_muls1  est, est, coeffs
        fnmsubs   sq, sq, x, coeffs
        fmuls     est, sq, est
        fmuls     sq, est, est
        ps_muls1  est, est, coeffs
        fnmsubs   sq, sq, x, coeffs
        fmuls     sq, sq, est
        fmuls     sq, sq, x
    }
#endif // clang-format on
    return sq;
}

/* 1 / sqrt(x): FastSqrt's refinement without the final multiply by x. */
static inline f32 FastInvSqrt(register f32 x) {
    register f32 sq, est, coeffs;
    register const f32 *pCoeffs = &kRsqrtNRCoeffs;
#ifdef __MWERKS__ // clang-format off
    asm {
        psq_l     coeffs, 0(pCoeffs), 0, 0
        ps_rsqrte est, x
        fmuls     sq, est, est
        ps_muls1  est, est, coeffs
        fnmsubs   sq, sq, x, coeffs
        fmuls     est, sq, est
        fmuls     sq, est, est
        ps_muls1  est, est, coeffs
        fnmsubs   sq, sq, x, coeffs
        fmuls     est, sq, est
        fmuls     sq, est, est
        ps_muls1  est, est, coeffs
        fnmsubs   sq, sq, x, coeffs
        fmuls     sq, sq, est
    }
#endif // clang-format on
    return sq;
}

#endif
