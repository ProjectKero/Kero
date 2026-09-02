#include <dolphin/types.h>

extern f32 fn_80140A30(f32 a, f32 b);
extern f32 lbl_8029E6D8;

/**
 * @note Address: 0x8008A840
 * @note Size: 0x74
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
 * NonMatching: 5/29 words differ. Two separate register-scheduling
 * gaps: retail saves both incoming pointers (r31/r30) before either of
 * the first 2 float loads, this compile interleaves them; and retail's
 * final fmadds uses operand order (end-start, eased), this compile
 * produces (eased, end-start) regardless of the multiplication's
 * written order in source (tried both). Not chased further.
 */
s32 MaybeInterpolateEasedValue(void *ctx, f32 *out) {
    f32 start = *(f32 *) ((u8 *) ctx + 0x68);
    f32 eased = fn_80140A30(lbl_8029E6D8 * (out[1] / out[0]), lbl_8029E6D8);
    f32 end = *(f32 *) ((u8 *) ctx + 0x70);

    out[2] = (end - start) * eased + start;
    return 1;
}
