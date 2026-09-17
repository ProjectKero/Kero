#ifndef GAME_GROUNDPROBEASM_H
#define GAME_GROUNDPROBEASM_H

/*
 * Shared "rotate a local tangent through a basis" paired-single idiom,
 * confirmed byte-for-byte identical at every one of its many real call
 * sites across this ground/ledge-probe cluster (game/UpdateYWindowMovementState.c's own
 * `pRow`/`pSelf` block was the first one landed; game/UpdateGroundLedgeProbeMovementState.c and
 * game/UpdateCorridorGroundNormalMovementState.c each have several more). Combines a 3-float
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

/*
 * Shared "plane-distance = d + dot3(normal, point)" idiom, confirmed via
 * ground-truth disasm at fn_800C99F0's own 2 real call sites (0x800C9A44,
 * 0x800C9CB0 - the same instruction shape, only the scratch FPRs differ).
 * A Gekko paired-single load with W=1 (`psq_l ..., 1, qr0`) loads only
 * `ps0` from memory and synthesizes `ps1 = 1.0` - MWCC's own
 * paired-single auto-vectorizer exploits this to fold the 3-term dot
 * product (`record`'s normal.xyz vs `point`'s x/y/z) into 2 paired
 * multiplies plus a horizontal sum, at the cost of both operands' "w"
 * lanes multiplying together as a harmless `1.0*1.0` term that the final
 * `record->d` scalar re-load (`re`) does NOT need to compensate for -
 * the `1.0*1.0` lands in `ra`'s otherwise-unused ps1 lane and is dropped
 * by `ps_sum0` reading only `ra`'s own ps0+ps1 (both real dot terms) into
 * its result, never `rc`'s ps1 lane where the spurious product actually
 * ends up... instructions kept in retail's own literal order/register
 * roles regardless. `ra`-`re` are real per-site scratch FPRs - callers
 * pass the literal registers matching their own site's disasm, same
 * convention as GROUND_PROBE_TANGENT_ROTATE and game/PSMathAsm.h above.
 */
#define GROUND_PROBE_PLANE_DISTANCE(record, point, result, ra, rb, rc, rd, re) \
    psq_l ra, 0x10(record), 0, 0 ; \
    psq_l rb, 0x0(point), 0, 0 ; \
    psq_l rc, 0x18(record), 1, 0 ; \
    ps_mul ra, ra, rb ; \
    psq_l rd, 0x8(point), 1, 0 ; \
    lfs re, 0x1c(record) ; \
    ps_madd rc, rc, rd, ra ; \
    ps_sum0 ra, rc, ra, ra ; \
    fadds result, re, ra

#endif
