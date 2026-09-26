#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/ComputeVibrationWaveformEntry1.h"
#include "game/VibrationWaveformFlags.h"
#include "game/VibrationWaveformChannel.h"

extern const f32 lbl_8029FF28; /* 0.0f */

/**
 * @note Address: 0x8013FAC8
 * @note Size: 0xAC
 * @note Match: 93.37% (fuzzy)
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
 * `lbl_8029FF28`, plus an indexed-`lwzx`-vs-immediate-offset-`lfs`
 * addressing-mode difference on the toggle-indexed re-seed reads (a
 * struct-subscript rewrite of that access regressed further, reverted).
 */
void ComputeVibrationWaveformEntry1(VibrationWaveformChannel *arg0, f32 farg0) {
    f32 temp_f0;
    f32 temp_f0_2;

    temp_f0 = arg0->value - arg0->rateDown * farg0;
    arg0->value = temp_f0;
    if (temp_f0 <= lbl_8029FF28) {
        arg0->value = lbl_8029FF28;
        arg0->flags.reserved = 0;
        arg0->rateUp = lbl_8029FF28;
    } else {
        temp_f0_2 = arg0->level - farg0;
        arg0->level = temp_f0_2;
        if (temp_f0_2 <= lbl_8029FF28) {
            arg0->direction = (u8) (arg0->direction == 0);
            /* Variable-offset loads (arg0 + direction*4 + 8 / +0x1C) - not fixed
             * fields, so they stay raw. */
            arg0->level = M2C_FIELD((u8 *) arg0 + arg0->direction * 4, f32 *, 8);
            arg0->rateUp = M2C_FIELD((u8 *) arg0 + arg0->direction * 4, f32 *, 0x1C);
        }
    }
    arg0->output = (s8) arg0->rateUp;
}
