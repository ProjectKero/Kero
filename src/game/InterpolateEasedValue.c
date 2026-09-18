#include <dolphin/types.h>
#include "game/fn_80140A30.h"
extern f32 lbl_8029E6D8;

/**
 * @note Address: 0x8008A840
 * @note Size: 0x74
 * @note Match: 86.21% (fuzzy)
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly,
 * including the real 2-argument call to fn_80140A30 - f2 is loaded
 * once with lbl_8029E6D8 and left untouched while f1 is separately
 * computed, so both survive to the call). Interpolates from ctx+0x68
 * to ctx+0x70 using an eased ratio: computes progress = arg1[1]/arg1[0]
 * (a 0..1-ish ratio) scaled by lbl_8029E6D8, runs it through
 * fn_80140A30 (still auto-blob passthrough, not independently landed -
 * likely an easing/curve function given the 2-float signature), and
 * writes the interpolated result into arg1[2]. Always returns 1. No
 * direct `bl` callers found - likely referenced only through a
 * function-pointer table. Real struct/field names unconfirmed.
 *
 * NonMatching: 4/31 words differ (was 5/29 before the `delta` local
 * below fixed the fmadds operand-order tie - splitting `end - start`
 * into its own local made MWCC emit `fmadds f0,f0,f1,f31` matching
 * retail, instead of `fmadds f0,f1,f0,f31` from the inline
 * `(end-start)*eased+start`/`eased*(end-start)+start` forms, both
 * tried). Remaining gap is a pure register-scheduling tie: retail
 * copies both incoming pointers to their callee-saved regs (r31/r30)
 * back-to-back immediately after the prologue stores, before either of
 * the first 2 float loads (`out[1]`/`out[0]`); this compile always
 * interleaves one load between the two copies regardless of local
 * variable declaration order or introducing explicit local pointer
 * copies (both tried, no change). Ran tools/permuter with a plain
 * randomization search (no reorderable statement pair maps onto this -
 * it's an MWCC register-allocator scheduling choice, not a source-level
 * statement order); RE-RAN 2026-09-04 for a full ~3170 iterations
 * (up from the earlier 240s/short run) - best score never beat the
 * base (420). RE-RAN AGAIN 2026-09-06 for ~28,500 iterations (testing
 * for the false-negative-short-run pattern found elsewhere this
 * session) - found exactly one candidate scoring 415, but it's
 * undefined-behavior C (dereferences a local pointer variable before
 * its only assignment, which sits unreachably after a `return`) that
 * happens to score marginally better on the permuter's own text-
 * similarity metric - not a real fix, discarded. Confirming this is a
 * genuine plateau, not a short-run
 * false negative. Not chased further.
 */
s32 MaybeInterpolateEasedValue(void *ctx, f32 *out) {
    f32 start = *(f32 *) ((u8 *) ctx + 0x68);
    f32 eased = fn_80140A30(lbl_8029E6D8 * (out[1] / out[0]), lbl_8029E6D8);
    f32 end = *(f32 *) ((u8 *) ctx + 0x70);

    f32 delta = end - start;
    out[2] = delta * eased + start;
    return 1;
}
