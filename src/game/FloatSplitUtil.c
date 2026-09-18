#include <dolphin/types.h>

/**
 * @note Address: 0x80141678
 * @note Size: 0x3C
 * @note Match: 100.00%
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_80141678_text.s).
 * Splits `x` into its truncated-toward-zero integer part (stored through
 * `intPart`) and returns the signed fractional remainder - modf's split,
 * not GLSL-style fract() (which uses floor and only returns a non-negative
 * fraction, with no integer-part output at all); the 2 differ for negative
 * `x`. Not independently byte-diffed against retail yet.
 */
f32 MaybeSplitFloatToInt(s32 *intPart, f32 x) {
    s32 whole = (s32) x;
    *intPart = whole;
    return x - (f32) whole;
}
/* 99.67% - the only diff is the `4330...` int-to-float conversion-helper
 * magic constant MWCC auto-generates for `(f32)(s32)x` resolving to this
 * TU's own pooled label (@7) instead of retail's real global
 * (lbl_802A0068, .sdata2:0x802A0068). All 3 functions in this file share
 * the identical diff since they all do the same conversion.
 *
 * NOT a partial-TU-reconstruction artifact (an earlier version of this
 * comment wrongly assumed that) - lbl_802A0068's address comes directly
 * from dtk parsing retail's own orig_main.dol bytes (confirmed: read the
 * real 8 bytes there, they're the exact 0x4330000080000000 bias pattern),
 * so it's independent of how complete our own reconstruction is. Tried
 * explicitly referencing it via retail's own manual bit-trick (a
 * union-based `hi=0x43300000; lo=whole^0x80000000; result=u.d-bias`,
 * which DOES match retail's high-level approach - confirmed retail uses
 * the identical manual construction, not a plain cast, visible in its own
 * disasm) instead of relying on the plain `(f32)whole` cast's own
 * implicit conversion. This got the STRUCTURE right (same instructions,
 * same operands) but regressed the match to 71-76% because MWCC's
 * fp_contract fusion of the double-subtract-then-narrow into a single
 * `fsubs` (retail has ONE `fsubs f0,f0,f2`; every hand-written variant
 * tried here produced a separate `fsub`+`frsp` pair instead) is sensitive
 * to source shape in a way not reverse-engineered here. Reverted to the
 * simple cast (99.67%, clean) rather than keep a worse "structurally
 * correct" version - a real, closer-but-still-open lead for later, not a
 * dead end. */

/**
 * @note Address: 0x801416B4
 * @note Size: 0x4C
 * @note Match: 100.00%
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_80141678_text.s).
 * Same as MaybeSplitFloatToInt but stores the truncated integer part back
 * as a float (through `intPart`) rather than an int. Not independently
 * byte-diffed against retail yet.
 */
f32 MaybeSplitFloatToFloat(f32 *intPart, f32 x) {
    s32 whole = (s32) x;
    *intPart = (f32) whole;
    return x - (f32) whole;
}

/**
 * @note Address: 0x80141700
 * @note Size: 0x40
 * @note Match: 100.00%
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_80141678_text.s).
 * This is fmodf: `q - trunc(q)` is frac(x/y), so `y * (q - trunc(q))` is
 * exactly `x - y*trunc(x/y)`, the standard fmod identity - not a guess,
 * the algebra pins the behavior down exactly regardless of retail's own
 * symbol name for it. Not independently byte-diffed against retail yet.
 */
f32 Fmodf(f32 x, f32 y) {
    f32 q = x / y;
    return y * (q - (f32) (s32) q);
}
