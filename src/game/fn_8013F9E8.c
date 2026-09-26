#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_8013F9E8.h"
#include "game/VibrationWaveformFlags.h"
#include "game/VibrationWaveformChannel.h"

extern const f32 lbl_8029FF28; /* 0.0f */

/**
 * @note Address: 0x8013F9E8
 * @note Size: 0xE0
 * @note Match: 100% (fuzzy)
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
    if (temp_f0 <= lbl_8029FF28) {
        arg0->flags.reserved = 0;
        arg0->value = lbl_8029FF28;
    } else if (arg0->direction == 0) {
        arg0->value = arg0->rateUp * farg0 + arg0->value;
        if (arg0->value >= arg0->max) {
            arg0->direction = 1U;
            arg0->value = arg0->max;
        }
    } else {
        arg0->value = arg0->value - arg0->rateDown * farg0;
        if (arg0->value <= lbl_8029FF28) {
            arg0->direction = 0U;
            arg0->value = lbl_8029FF28;
        }
    }
    temp_f1 = arg0->value;
    if (temp_f1 <= arg0->bound) {
        arg0->output = 0;
        return;
    }
    arg0->output = (s8) temp_f1;
}
