#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_8013FB74.h"
#include "game/VibrationWaveformFlags.h"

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
void fn_8013FB74(void *arg0, f32 farg0) {
    if (M2C_FIELD(arg0, u8 *, 2) == 0) {
        M2C_FIELD(arg0, f32 *, 0x10) = M2C_FIELD(arg0, f32 *, 0x14) * farg0 + M2C_FIELD(arg0, f32 *, 0x10);
        if (M2C_FIELD(arg0, f32 *, 0x10) >= M2C_FIELD(arg0, f32 *, 0x20)) {
            M2C_FIELD(arg0, u8 *, 2) = 1U;
            M2C_FIELD(arg0, f32 *, 0x10) = M2C_FIELD(arg0, f32 *, 0x20);
        }
    } else {
        M2C_FIELD(arg0, f32 *, 0x10) = M2C_FIELD(arg0, f32 *, 0x10) - M2C_FIELD(arg0, f32 *, 0x18) * farg0;
        if (M2C_FIELD(arg0, f32 *, 0x10) <= M2C_FIELD(arg0, f32 *, 0x1C)) {
            ((VibrationWaveformFlags *) arg0)->reserved = 0;
            M2C_FIELD(arg0, f32 *, 0x10) = lbl_8029FF28;
        }
    }
    M2C_FIELD(arg0, s8 *, 3) = (s8) M2C_FIELD(arg0, f32 *, 0x10);
}
