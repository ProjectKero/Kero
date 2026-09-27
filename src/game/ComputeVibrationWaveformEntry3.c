#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/ComputeVibrationWaveformEntry3.h"
#include "game/VibrationWaveformFlags.h"
#include "game/SinPoly.h"
#include "game/VibrationWaveformChannel.h"

extern const f32 lbl_8029FF28; /* 0.0f */

/**
 * @note Address: 0x8013F924
 * @note Size: 0xC4
 * @note Match: 96.33% (fuzzy)
 *
 * Vibration-waveform table entry 3 of 4 (lbl_80261AE8[3]). Advances the
 * channel's own smoothed level (+0x4, rate +0x14) and a 2nd tracked
 * value (+0x10, rate +0x18, decreasing). Once +0x10 drops to/below
 * zero, clears the "active" bit; otherwise calls
 * `SinPoly(level)`, scales/clamps the result against the
 * min/max bounds (+0x1C/+0x20), and combines it with the +0x10 value
 * via a fixed 255.0f scale to produce the final quantized output byte
 * (+0x3).
 *
 * Residual: RE-TESTED 2026-09-17 - the "declaring `lbl_8029FF28` const
 * regresses this function" claim above was stale, from an earlier pass
 * that didn't isolate it from the other 2 constants; re-tested with all 3
 * pooled constants (`lbl_8029FF28`/`0.5f`/`255.0f`)
 * declared `extern const` together, same 49-diff count as the bare-extern
 * baseline (net neutral, not a regression) - kept `const` per this
 * project's standing convention. A 16-byte stack-frame gap remains
 * (retail 0x20, this compile 0x30) from an extra saved f31 + `psq_st`,
 * likely tied to how `0.5f` survives across the `SinPoly`
 * call - not root-caused.
 */
void ComputeVibrationWaveformEntry3(VibrationWaveformChannel *arg0, f32 farg0) {
    f32 level;
    f32 result;

    level = arg0->level + arg0->rateUp * farg0;
    arg0->level = level;
    arg0->value = arg0->value - arg0->rateDown * farg0;
    if (arg0->value <= lbl_8029FF28) {
        arg0->flags.reserved = 0;
    } else {
        result = 0.5f * SinPoly(level) + 0.5f;
        if (result < arg0->bound) {
            result = lbl_8029FF28;
        } else if (result > arg0->max) {
            result = arg0->max;
        }
        result = 255.0f * (result * arg0->value);
    }
    arg0->output = (s8) result;
}
