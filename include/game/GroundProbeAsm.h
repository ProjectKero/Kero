#ifndef GAME_GROUNDPROBEASM_H
#define GAME_GROUNDPROBEASM_H

/*
 * Shared "rotate a local tangent through a basis" paired-single idiom,
 * confirmed byte-for-byte identical at every one of its many real call
 * sites across this ground/ledge-probe cluster (game/UpdateYWindowMovementState.c's own
 * `pRow`/`pSelf` block was the first one landed; game/UpdateGroundLedgeProbeMovementState.c and
 * game/UpdateTrajectoryGroundNormalMovementState.c each have several more). Combines a 3-float
 * `pSelf` vector with a 3-float `pRow` vector via a cross-style blend
 * (`ps_merge10`/`ps_mul`/`ps_muls0`/`ps_msub`/`ps_merge11`/`ps_merge01`/
 * `ps_neg`) and writes the result to `dst` in the idiosyncratic
 * single-then-pair order the merge instructions naturally produce
 * (`dst+0x0` first as a scalar, then `dst+0x4`/`dst+0x8` as a pair).
 *
 * `ra`/`rb` are real per-site scratch FPRs (retail picks whichever
 * caller-saved pair is free at each individual call site - f24/f25,
 * f26/f27, f28/f29, f30/f31 all seen in practice) - callers must pass
 * the literal register names matching their own site's real disasm, the
 * same way game/PSMathAsm.h's own macros take register-name arguments.
 *
 * This is a PLAIN TEXTUAL MACRO, not a real C function, for the same
 * reason game/PSMathAsm.h's own macros are: MWCC's `-inline auto` does
 * NOT reproduce byte-identical output once math like this sits behind a
 * real call boundary (see that header's own comment for the confirming
 * experiment).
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
