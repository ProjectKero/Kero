#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/ComputeVibrationWaveformEntry3.h"
#include "game/VibrationWaveformFlags.h"

extern f32 lbl_8029FF28; /* 0.0f */
extern f32 lbl_8029FF2C; /* 0.5f */
extern f32 lbl_8029FF30; /* 255.0f */
f32 fn_80140A30(f32 a, f32 b);

/**
 * @note Address: 0x8013F924
 * @note Size: 0xC4
 * @note Match: 78.3%
 *
 * Vibration-waveform table entry 3 of 4 (lbl_80261AE8[3]). Advances the
 * channel's own smoothed level (+0x4, rate +0x14) and a 2nd tracked
 * value (+0x10, rate +0x18, decreasing). Once +0x10 drops to/below
 * zero, clears the "active" bit; otherwise calls
 * `fn_80140A30(level, rateDown)`, scales/clamps the result against the
 * min/max bounds (+0x1C/+0x20), and combines it with the +0x10 value
 * via a fixed 255.0f scale to produce the final quantized output byte
 * (+0x3).
 *
 * Residual: a register-caching tie on `lbl_8029FF28` (declaring it
 * `const`, which closes the identical residual on 2 sibling functions,
 * regresses this one instead - reverted); and a 16-byte stack-frame gap
 * (retail 0x20, this compile 0x30) from an extra saved f31 + `psq_st`,
 * likely tied to how `lbl_8029FF2C` survives across the `fn_80140A30`
 * call - not root-caused.
 */
void ComputeVibrationWaveformEntry3(void *arg0, f32 farg0) {
    f32 level;
    f32 result;

    level = M2C_FIELD(arg0, f32 *, 4) + M2C_FIELD(arg0, f32 *, 0x14) * farg0;
    M2C_FIELD(arg0, f32 *, 4) = level;
    M2C_FIELD(arg0, f32 *, 0x10) = M2C_FIELD(arg0, f32 *, 0x10) - M2C_FIELD(arg0, f32 *, 0x18) * farg0;
    if (M2C_FIELD(arg0, f32 *, 0x10) <= lbl_8029FF28) {
        ((VibrationWaveformFlags *) arg0)->reserved = 0;
    } else {
        result = lbl_8029FF2C * fn_80140A30(level, M2C_FIELD(arg0, f32 *, 0x18)) + lbl_8029FF2C;
        if (result < M2C_FIELD(arg0, f32 *, 0x1C)) {
            result = lbl_8029FF28;
        } else if (result > M2C_FIELD(arg0, f32 *, 0x20)) {
            result = M2C_FIELD(arg0, f32 *, 0x20);
        }
        result = lbl_8029FF30 * (result * M2C_FIELD(arg0, f32 *, 0x10));
    }
    M2C_FIELD(arg0, s8 *, 3) = (s8) result;
}
