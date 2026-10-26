#ifndef GAME_GROUNDPROBEASM_H
#define GAME_GROUNDPROBEASM_H

/*
 * Rotates a local tangent through a basis with paired-single math, used
 * throughout the ground/ledge-probe movement states
 * (UpdateYWindowMovementState, UpdateGroundLedgeProbeMovementState,
 * UpdateTrajectoryGroundNormalMovementState). Combines the 3-float `pSelf`
 * vector with the 3-float `pRow` vector in a cross-product blend and writes
 * the result to `dst`: `dst+0x0` as a scalar, then `dst+0x4`/`dst+0x8` as a
 * pair.
 *
 * `ra`/`rb` are scratch FPRs chosen by each call site (f24/f25 through
 * f30/f31), the same way game/PSMathAsm.h's macros take register names.
 */
#define GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst, ra, rb) \
    psq_l f1, 0x0(pSelf), 0, 0 ; \
    lfs rb, 0x8(pRow) ; \
    psq_l f2, 0x0(pRow), 0, 0 ; \
    ps_merge10 f0, f1, f1 ; \
    ps_mul rb, f1, rb ; \
    lfs ra, 0x8(pSelf) ; \
    ps_muls0 f1, f1, f2 ; \
    ps_msub rb, f2, ra, rb ; \
    ps_msub f2, f2, f0, f1 ; \
    ps_merge11 f1, rb, rb ; \
    ps_merge01 f2, rb, f2 ; \
    psq_st f1, 0x0(dst), 1, 0 ; \
    ps_neg f2, f2 ; \
    psq_st f2, 0x4(dst), 0, 0

#endif
