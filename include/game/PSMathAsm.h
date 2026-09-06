#ifndef GAME_PSMATHASM_H
#define GAME_PSMATHASM_H

/*
 * Shared paired-single "horizontal dot-fold" idiom, hand-transcribed at
 * several call sites from real Gekko disasm (m2c can't decode ps_* math -
 * see kero_ps_math_asm_blocks memory): game/TestSweepVsFacePlaneAndPolygonWithThreshold.c (dotA/dotB, each
 * preceded by its own 2 ps_sub deltas), game/MaybeSegmentIntersect2D.c
 * (dotA/dotB, direct dot of 2 already-loaded PS vectors), game/TestSphereVsOrientedBoxNode.c
 * (direct dot). All 5 call sites share this exact 3-instruction tail:
 *   mul_r  = mul_a * mul_b
 *   madd_r = madd_a * madd_b + mul_r
 *   sum_r  = madd_r.ps0 + mul_r.ps0     (ps_sum0: horizontal fold into ps0)
 * i.e. a 2-limb paired-single dot product, (mul_a,mul_b) contributing the
 * "x/z" pair and (madd_a,madd_b) the "y/w" pair. Callers pass literal
 * register names, so mul_r/madd_r/sum_r may alias each other exactly as
 * retail's own hand-scheduled code does at each real site (all 5 sites
 * reuse mul_r as their own running accumulator).
 *
 * Split into 2 macros, not 1, for a real (not stylistic) reason found while
 * converting the first call site: retail's own instruction scheduler only
 * keeps ps_mul/ps_madd/ps_sum0 truly ADJACENT at 2 of the 5 sites
 * (TestSweepVsFacePlaneAndPolygonWithThreshold's dotA/dotB) - the other 3 sites interleave 1-2 unrelated
 * loads (psq_l/lfs, for the NEXT operand needed after this dot) between the
 * ps_mul and ps_madd. An asm{} block emits instructions in exactly the
 * textual order written (no reordering), so those interleaved loads MUST
 * stay exactly where retail put them - a single monolithic 3-instruction
 * macro can't express that. PS_DOT_MADD_SUM0 covers just the tail 2
 * instructions (always adjacent at every site); PS_DOT_FOLD3 is a thin
 * wrapper adding the (also-adjacent-at-those-2-sites) ps_mul in front. Use
 * PS_DOT_FOLD3 at TestSweepVsFacePlaneAndPolygonWithThreshold's 2 sites; use PS_DOT_MADD_SUM0 elsewhere,
 * with a plain literal `ps_mul` line (plus whatever real loads retail
 * interleaves) left exactly where the disasm shows it.
 *
 * This is a PLAIN TEXTUAL MACRO, deliberately NOT a real C function: a prior
 * attempt this project made to extract this same math into a real function
 * body found MWCC's `-inline auto` does NOT reproduce byte-identical output
 * once the math sits behind an actual call boundary (confirmed empirically -
 * 102 raw instruction-word diffs appeared even though the total diff count
 * coincidentally stayed flat; reverted, see commit a33d0d0 and the doc
 * comments it left on game/TestSweepVsFacePlaneAndPolygonWithThreshold.c/game/HubTransitionUpdate.c/
 * game/DrawText.c). A preprocessor macro has no call boundary at all - it's
 * pure textual substitution before the compiler ever runs, so the compiler
 * sees exactly the same token stream as hand-copied asm text, which is why
 * this is safe where that wasn't.
 *
 * Gotcha found empirically (not obvious going in): a macro body written
 * with the usual backslash-newline continuation collapses to ONE physical
 * source line after preprocessing, but MWCC's inline assembler requires
 * one instruction per LINE and rejects a 2nd mnemonic appearing after the
 * first instruction's operands on that same line ("end of line expected").
 * Semicolons between instructions inside the macro body (as used below) do
 * work as MWCC asm-block statement separators - confirmed by compiling a
 * standalone test .c with this exact macro shape before touching any real
 * call site. Empirically verified byte-identical (tools/elfutil.py
 * raw_bytes_match) at every site it's actually used - see each call site's
 * own file for that verification.
 */
#define PS_DOT_MADD_SUM0(sum_r, madd_r, mul_r, madd_a, madd_b) \
    ps_madd  madd_r, madd_a, madd_b, mul_r ; \
    ps_sum0  sum_r, madd_r, mul_r, mul_r

#define PS_DOT_FOLD3(sum_r, madd_r, mul_r, madd_a, madd_b, mul_a, mul_b) \
    ps_mul   mul_r, mul_a, mul_b ; \
    PS_DOT_MADD_SUM0(sum_r, madd_r, mul_r, madd_a, madd_b)

#endif
