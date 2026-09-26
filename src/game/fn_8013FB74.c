#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_8013FB74.h"
#include "game/VibrationWaveformFlags.h"
#include "game/VibrationWaveformChannel.h"

extern const f32 lbl_8029FF28; /* 0.0f */

/**
 * @note Address: 0x8013FB74
 * @note Size: 0xA0
 * @note Match: 100% (fuzzy)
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
            arg0->value = lbl_8029FF28;
        }
    }
    arg0->output = (s8) arg0->value;
}
