#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/ComputeVibrationWaveformEntry3.h"
#include "game/VibrationWaveformFlags.h"
#include "game/SinPoly.h"
#include "game/VibrationWaveformChannel.h"
#include "game/fn_8013F9E8.h"
#include "game/ComputeVibrationWaveformEntry1.h"
#include "game/fn_8013FB74.h"



 /* 0.0f */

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
 * Residual: a 16-byte stack-frame gap (retail 0x20, this compile 0x30)
 * from an extra saved f31 + `psq_st`, likely tied to how `0.5f` survives
 * across the `SinPoly` call - not root-caused.
 */
void ComputeVibrationWaveformEntry3(VibrationWaveformChannel *arg0, f32 farg0) {
    f32 level;
    f32 result;

    level = arg0->level + arg0->rateUp * farg0;
    arg0->level = level;
    arg0->value = arg0->value - arg0->rateDown * farg0;
    if (arg0->value <= 0.0f) {
        arg0->flags.reserved = 0;
    } else {
        result = 0.5f * SinPoly(level) + 0.5f;
        if (result < arg0->bound) {
            result = 0.0f;
        } else if (result > arg0->max) {
            result = arg0->max;
        }
        result = 255.0f * (result * arg0->value);
    }
    arg0->output = (s8) result;
}

 /* 0.0f */

/**
 * @note Address: 0x8013F9E8
 * @note Size: 0xE0
 * @note Match: 100.00% (fuzzy)
 *
 * Vibration-waveform table entry 2 of 4 (lbl_80261AE8[2] - see
 * game/fn_8013F894.c's own doc comment for the table). Decrements the
 * channel's own level (+0x4) by `dt`; once it drops to/below zero, clears the
 * "active" bit and pins +0x10 to zero. Otherwise ramps +0x10 toward a bound:
 * if the "direction" flag (+0x2) is clear, ramps up by rate +0x14 toward max
 * +0x20 (setting the flag once reached); if set, ramps down by rate +0x18
 * toward zero (clearing the flag once reached). Quantizes the final +0x10
 * value to the output byte (+0x3), with an explicit zero short-circuit when
 * it's at/below the +0x1C bound.
 */
void fn_8013F9E8(VibrationWaveformChannel *arg0, f32 farg0) {
    f32 temp_f0;
    f32 temp_f1;

    temp_f0 = arg0->level - farg0;
    arg0->level = temp_f0;
    if (temp_f0 <= 0.0f) {
        arg0->flags.reserved = 0;
        arg0->value = 0.0f;
    } else if (arg0->direction == 0) {
        arg0->value = arg0->rateUp * farg0 + arg0->value;
        if (arg0->value >= arg0->max) {
            arg0->direction = 1U;
            arg0->value = arg0->max;
        }
    } else {
        arg0->value = arg0->value - arg0->rateDown * farg0;
        if (arg0->value <= 0.0f) {
            arg0->direction = 0U;
            arg0->value = 0.0f;
        }
    }
    temp_f1 = arg0->value;
    if (temp_f1 <= arg0->bound) {
        arg0->output = 0;
        return;
    }
    arg0->output = (s8) temp_f1;
}

 /* 0.0f */

/**
 * @note Address: 0x8013FAC8
 * @note Size: 0xAC
 * @note Match: 94.19% (fuzzy)
 *
 * Vibration-waveform table entry 1 of 4 (lbl_80261AE8[1]). Ramps +0x10
 * down by rate +0x18 each call; once it drops to/below zero, clears
 * the "active" bit and pins both +0x10 and +0x14 to zero. Otherwise
 * decrements the level (+0x4) by `dt`, and once THAT drops to/below
 * zero, flips a 2-state toggle (+0x2, 0/1) and re-seeds +0x4/+0x14 from
 * one of 2 fixed alternate sub-records at `arg0 + toggle*4` (+0x8/
 * +0x1C respectively). Quantizes the final +0x14 value to the output
 * byte (+0x3).
 *
 * Residual: a register-preference tie on which register holds
 * `0.0f`, plus an indexed-`lwzx`-vs-immediate-offset-`lfs`
 * addressing-mode difference on the toggle-indexed re-seed reads (a
 * struct-subscript rewrite of that access regressed further, reverted).
 */
void ComputeVibrationWaveformEntry1(VibrationWaveformChannel *arg0, f32 farg0) {
    f32 temp_f0;
    f32 temp_f0_2;

    temp_f0 = arg0->value - arg0->rateDown * farg0;
    arg0->value = temp_f0;
    if (temp_f0 <= 0.0f) {
        arg0->value = 0.0f;
        arg0->flags.reserved = 0;
        arg0->rateUp = 0.0f;
    } else {
        temp_f0_2 = arg0->level - farg0;
        arg0->level = temp_f0_2;
        if (temp_f0_2 <= 0.0f) {
            arg0->direction = (u8) (arg0->direction == 0);
            /* Variable-offset loads (arg0 + direction*4 + 8 / +0x1C) - not fixed
             * fields, so they stay raw. */
            arg0->level = M2C_FIELD((u8 *) arg0 + arg0->direction * 4, f32 *, 8);
            arg0->rateUp = M2C_FIELD((u8 *) arg0 + arg0->direction * 4, f32 *, 0x1C);
        }
    }
    arg0->output = (s8) arg0->rateUp;
}

 /* 0.0f */

/**
 * @note Address: 0x8013FB74
 * @note Size: 0xA0
 * @note Match: 100.00% (fuzzy)
 *
 * Vibration-waveform table entry 0 of 4 (lbl_80261AE8[0]). Ramps +0x10
 * toward a bound: if the "direction" flag (+0x2) is clear, ramps up by
 * rate +0x14 toward max +0x20 (setting the flag once reached); if set,
 * ramps down by rate +0x18 toward the +0x1C bound, clearing the
 * "active" bit and pinning +0x10 to zero once reached. Quantizes the
 * final +0x10 value to the output byte (+0x3).
 */
void fn_8013FB74(VibrationWaveformChannel *arg0, f32 farg0) {
    if (arg0->direction == 0) {
        arg0->value = arg0->rateUp * farg0 + arg0->value;
        if (arg0->value >= arg0->max) {
            arg0->direction = 1U;
            arg0->value = arg0->max;
        }
    } else {
        arg0->value = arg0->value - arg0->rateDown * farg0;
        if (arg0->value <= arg0->bound) {
            arg0->flags.reserved = 0;
            arg0->value = 0.0f;
        }
    }
    arg0->output = (s8) arg0->value;
}
