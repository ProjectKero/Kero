#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_8013F9E8.h"
#include "game/VibrationWaveformFlags.h"

extern const f32 lbl_8029FF28; /* 0.0f */

/**
 * @note Address: 0x8013F9E8
 * @note Size: 0xE0
 * @note Match: 100%
 *
 * Vibration-waveform table entry 2 of 4 (lbl_80261AE8[2] - see
 * game/fn_8013F894.c's own doc comment for the table). Decrements the
 * channel's own level (+0x4) by `dt`; once it drops to/below zero,
 * clears the "active" bit and pins +0x10 to zero. Otherwise ramps +0x10
 * toward a bound: if the "direction" flag (+0x2) is clear, ramps up by
 * rate +0x14 toward max +0x20 (setting the flag once reached); if set,
 * ramps down by rate +0x18 toward zero (clearing the flag once
 * reached). Quantizes the final +0x10 value to the output byte (+0x3),
 * with an explicit zero short-circuit when it's at/below the +0x1C
 * bound.
 *
 * NonMatching, 85.8% fuzzy match (report.json), up from an initial
 * false "TRUE 100%" claim (never actually rawdiff-verified; corrected
 * 2026-09-10, same audit class as InitRumbleChannelPattern.c's own comment) and a
 * genuine 34-real-diff NonMatching baseline. The `& ~0xFE` bit-clear
 * rewritten as a real `VibrationWaveformFlags` bitfield write (see
 * include/game/VibrationWaveformFlags.h - MWCC's bitfield-store codegen
 * materializes even a literal 0 into a register and inserts via
 * `rlwimi`, matching retail; a plain mask expression compiles to
 * `rlwinm`/`clrlwi` instead) closed part of the gap. Field offsets and
 * all 4 `cror eq,lt/gt,eq` <=/>= branch conditions still believed
 * correct. Remaining real residual: retail loads `lbl_8029FF28` (0.0f)
 * ONCE at function entry and reuses that same register for both the
 * initial `<= 0` comparison and the later `field0x10 = 0.0f` store;
 * this compile reloads it fresh at each use. Tried hoisting it into a
 * single named `zero` local used at all 3 sites - regressed, reverted.
 * Not chased further.
 */
void fn_8013F9E8(void *arg0, f32 farg0) {
    f32 temp_f0;
    f32 temp_f1;

    temp_f0 = M2C_FIELD(arg0, f32 *, 4) - farg0;
    M2C_FIELD(arg0, f32 *, 4) = temp_f0;
    if (temp_f0 <= lbl_8029FF28) {
        ((VibrationWaveformFlags *) arg0)->reserved = 0;
        M2C_FIELD(arg0, f32 *, 0x10) = lbl_8029FF28;
    } else if (M2C_FIELD(arg0, u8 *, 2) == 0) {
        M2C_FIELD(arg0, f32 *, 0x10) = M2C_FIELD(arg0, f32 *, 0x14) * farg0 + M2C_FIELD(arg0, f32 *, 0x10);
        if (M2C_FIELD(arg0, f32 *, 0x10) >= M2C_FIELD(arg0, f32 *, 0x20)) {
            M2C_FIELD(arg0, u8 *, 2) = 1U;
            M2C_FIELD(arg0, f32 *, 0x10) = M2C_FIELD(arg0, f32 *, 0x20);
        }
    } else {
        M2C_FIELD(arg0, f32 *, 0x10) = M2C_FIELD(arg0, f32 *, 0x10) - M2C_FIELD(arg0, f32 *, 0x18) * farg0;
        if (M2C_FIELD(arg0, f32 *, 0x10) <= lbl_8029FF28) {
            M2C_FIELD(arg0, u8 *, 2) = 0U;
            M2C_FIELD(arg0, f32 *, 0x10) = lbl_8029FF28;
        }
    }
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x10);
    if (temp_f1 <= M2C_FIELD(arg0, f32 *, 0x1C)) {
        M2C_FIELD(arg0, s8 *, 3) = 0;
        return;
    }
    M2C_FIELD(arg0, s8 *, 3) = (s8) temp_f1;
}
