#ifndef GAME_PSMATHASM_H
#define GAME_PSMATHASM_H

/*
 * Paired-single "horizontal dot-fold" used by TestSweepVsFacePlaneAndPolygonWithThreshold
 * (dotA/dotB, each preceded by its own 2 ps_sub deltas), SegmentHitsPlane
 * (dotA/dotB, direct dot of 2 already-loaded PS vectors) and
 * TestSphereVsOrientedBoxNode (direct dot):
 *   mul_r  = mul_a * mul_b
 *   madd_r = madd_a * madd_b + mul_r
 *   sum_r  = madd_r.ps0 + mul_r.ps0     (ps_sum0: horizontal fold into ps0)
 * i.e. a 2-limb paired-single dot product, (mul_a,mul_b) contributing the
 * "x/z" pair and (madd_a,madd_b) the "y/w" pair. Callers pass register
 * names, so mul_r/madd_r/sum_r may alias each other (every caller reuses
 * mul_r as its running accumulator).
 *
 * PS_DOT_MADD_SUM0 is just the ps_madd/ps_sum0 tail, so a caller can place
 * loads for its next operand between its own ps_mul and the tail;
 * PS_DOT_FOLD3 adds the ps_mul in front for callers with nothing to
 * interleave.
 *
 * The inline assembler takes one instruction per line, and a
 * backslash-continued macro body becomes one line, so the instructions are
 * separated with semicolons.
 */
#define PS_DOT_MADD_SUM0(sum_r, madd_r, mul_r, madd_a, madd_b) \
    ps_madd  madd_r, madd_a, madd_b, mul_r ; \
    ps_sum0  sum_r, madd_r, mul_r, mul_r

#define PS_DOT_FOLD3(sum_r, madd_r, mul_r, madd_a, madd_b, mul_a, mul_b) \
    ps_mul   mul_r, mul_a, mul_b ; \
    PS_DOT_MADD_SUM0(sum_r, madd_r, mul_r, madd_a, madd_b)

#endif
