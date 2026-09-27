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

/*
 * Real "dot(normal, delta)" idiom - confirmed via ground-truth disasm of
 * game/fn_800CA310.c's own 2 main search loops (0x800CA398, 0x800CA65C).
 * Same paired-single w=1 dot-product trick as GROUND_PROBE_PLANE_DISTANCE
 * above (the spurious `1.0*1.0` w-lane term is dropped the same way), but
 * with no `+d` term - this is the ray-segment/plane-normal dot product
 * used both as the near-parallel/backface reject test AND as the ray/
 * segment-vs-plane intersection's own divisor. `normXY`/`normZW` are left
 * holding the record's own `normal.xy`/`normal.z,1.0` on exit - real
 * per-site scratch registers, reused (not reloaded) by
 * GROUND_PROBE_RAY_PLANE_T_FINISH below, matching retail's own register
 * program exactly.
 */
#define GROUND_PROBE_DOT_NORMAL_DELTA(delta, record, acc, normXY, scratch, normZW) \
    psq_l acc, 0x0(delta), 0, 0 ; \
    psq_l normXY, 0x10(record), 0, 0 ; \
    psq_l scratch, 0x8(delta), 1, 0 ; \
    ps_mul acc, acc, normXY ; \
    psq_l normZW, 0x18(record), 1, 0 ; \
    ps_madd scratch, scratch, normZW, acc ; \
    ps_sum0 acc, scratch, acc, acc

/*
 * Real ray-segment/plane intersection parameter finish - given
 * GROUND_PROBE_DOT_NORMAL_DELTA's own `normXY`/`normZW` still live (real
 * register reuse, not a reload), computes
 * `t = -(record->d + dot(record->normal, ptA)) / dotND` - confirmed via
 * ground-truth disasm at game/fn_800CA310.c's own 2 real call sites
 * (0x800CA3CC-0x800CA3F0, 0x800CA690-0x800CA6B4). `normXY` is
 * overwritten in place (first holds `normal.xy`, ends holding the
 * numerator) exactly matching retail's own register reuse.
 */
#define GROUND_PROBE_RAY_PLANE_T_FINISH(ptA, record, dotND, tOut, normXY, normZW, scratch1, scratch2) \
    psq_l scratch1, 0x0(ptA), 0, 0 ; \
    psq_l scratch2, 0x8(ptA), 1, 0 ; \
    ps_mul scratch1, scratch1, normXY ; \
    lfs normXY, 0x1c(record) ; \
    ps_madd scratch2, scratch2, normZW, scratch1 ; \
    ps_sum0 scratch1, scratch2, scratch1, scratch1 ; \
    fadds normXY, normXY, scratch1 ; \
    fneg normXY, normXY ; \
    fdivs tOut, normXY, dotND

/*
 * Same "dot(normal, delta)" idiom as GROUND_PROBE_DOT_NORMAL_DELTA above,
 * but for the quad array's own sub-triangle fallback retries (game/
 * fn_800CA310.c's own `quadFallbackFlags` path, 0x800CA900/0x800CABB4) -
 * `buf` is an ad-hoc `ComputeTriangleNormal` result (a plain `Vec`, not a
 * GroundProbePlaneRecord), so its components sit at `+0x0`/`+0x8` instead
 * of `record`'s own `+0x10`/`+0x18`. `bufXY`/`bufZW` are left live for
 * GROUND_PROBE_RAY_TRI_T_FINISH below, same reuse convention.
 */
#define GROUND_PROBE_DOT_BUF_DELTA(delta, buf, acc, bufXY, scratch, bufZW) \
    psq_l acc, 0x0(delta), 0, 0 ; \
    psq_l bufXY, 0x0(buf), 0, 0 ; \
    psq_l scratch, 0x8(delta), 1, 0 ; \
    ps_mul acc, acc, bufXY ; \
    psq_l bufZW, 0x8(buf), 1, 0 ; \
    ps_madd scratch, scratch, bufZW, acc ; \
    ps_sum0 acc, scratch, acc, acc

/*
 * Real ray-segment/ad-hoc-triangle-plane intersection finish for the
 * quad array's sub-triangle fallback retries - unlike
 * GROUND_PROBE_RAY_PLANE_T_FINISH there is no separate `d` field for an
 * ad-hoc triangle, so retail uses `vRef` (the diagonal's shared vertex,
 * a real point on the plane) in its place: computes
 * `t = (dot(buf, vRef) - dot(buf, ptA)) / dotND`, the 2 dot products
 * formed SEPARATELY then subtracted (matching game/FindLeafGroundHeight.c's own
 * GROUND_PROBE_QUAD_HEIGHT convention) - confirmed via ground-truth
 * disasm at game/fn_800CA310.c's own 2 real call sites
 * (0x800CA900-0x800CA97C, 0x800CABB4-0x800CAC30).
 */
#define GROUND_PROBE_RAY_TRI_T_FINISH(ptA, vRef, dotND, tOut, bufXY, bufZW, ra, rb, rc, rd) \
    psq_l ra, 0x0(ptA), 0, 0 ; \
    psq_l rb, 0x0(vRef), 0, 0 ; \
    psq_l rc, 0x8(vRef), 1, 0 ; \
    ps_mul ra, ra, bufXY ; \
    ps_mul bufXY, bufXY, rb ; \
    psq_l rd, 0x8(ptA), 1, 0 ; \
    ps_madd rd, rd, bufZW, ra ; \
    ps_madd bufZW, bufZW, rc, bufXY ; \
    ps_sum0 ra, rd, ra, ra ; \
    ps_sum0 bufXY, bufZW, bufXY, bufXY ; \
    fneg bufZW, bufXY ; \
    fadds bufZW, bufZW, ra ; \
    fneg bufZW, bufZW ; \
    fdivs tOut, bufZW, dotND

#endif
