#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/ComputeVibrationWaveformEntry1.h"
#include "game/VibrationWaveformFlags.h"

extern const f32 lbl_8029FF28; /* 0.0f */

/**
 * @note Address: 0x8013FAC8
 * @note Size: 0xAC
 * @note Match: 93.4% (fuzzy)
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
void ComputeVibrationWaveformEntry1(void *arg0, f32 farg0) {
    f32 temp_f0;
    f32 temp_f0_2;

    temp_f0 = M2C_FIELD(arg0, f32 *, 0x10) - M2C_FIELD(arg0, f32 *, 0x18) * farg0;
    M2C_FIELD(arg0, f32 *, 0x10) = temp_f0;
    if (temp_f0 <= lbl_8029FF28) {
        M2C_FIELD(arg0, f32 *, 0x10) = lbl_8029FF28;
        ((VibrationWaveformFlags *) arg0)->reserved = 0;
        M2C_FIELD(arg0, f32 *, 0x14) = lbl_8029FF28;
    } else {
        temp_f0_2 = M2C_FIELD(arg0, f32 *, 4) - farg0;
        M2C_FIELD(arg0, f32 *, 4) = temp_f0_2;
        if (temp_f0_2 <= lbl_8029FF28) {
            M2C_FIELD(arg0, u8 *, 2) = (u8) (M2C_FIELD(arg0, u8 *, 2) == 0);
            M2C_FIELD(arg0, f32 *, 4) = M2C_FIELD((u8 *) arg0 + M2C_FIELD(arg0, u8 *, 2) * 4, f32 *, 8);
            M2C_FIELD(arg0, f32 *, 0x14) = M2C_FIELD((u8 *) arg0 + M2C_FIELD(arg0, u8 *, 2) * 4, f32 *, 0x1C);
        }
    }
    M2C_FIELD(arg0, s8 *, 3) = (s8) M2C_FIELD(arg0, f32 *, 0x14);
}
