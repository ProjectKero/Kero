#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_8013FAC8.h"
#include "game/VibrationWaveformFlags.h"

extern f32 lbl_8029FF28; /* 0.0f */

/**
 * @note Address: 0x8013FAC8
 * @note Size: 0xAC
 *
 * Vibration-waveform table entry 1 of 4 (lbl_80261AE8[1] - see
 * game/fn_8013F894.c's own doc comment for the table). Ramps +0x10
 * down by rate +0x18 each call; once it drops to/below zero, clears
 * the "active" bit and pins both +0x10 and +0x14 to zero. Otherwise
 * decrements the level (+0x4) by `dt`, and once THAT drops to/below
 * zero, flips a 2-state toggle (+0x2, 0/1) and re-seeds +0x4/+0x14 from
 * one of 2 fixed alternate sub-records at `arg0 + toggle*4` (+0x8/
 * +0x1C respectively) - a real 2-entry pooled sub-table this cluster's
 * struct shape doesn't otherwise reference; not independently
 * confirmed/named. Quantizes the final +0x14 value to the output byte
 * (+0x3).
 *
 * NonMatching, 73.2% fuzzy match (report.json), up from an initial
 * false "TRUE 100%" claim (never actually rawdiff-verified; corrected
 * 2026-09-10, same audit class as fn_8013F764.c's own comment) and a
 * genuine 40-real-diff NonMatching baseline. The `& ~0xFE` bit-clear
 * rewritten as a real `VibrationWaveformFlags` bitfield write (see
 * include/game/VibrationWaveformFlags.h - MWCC materializes even a
 * literal 0 into a register and inserts via `rlwimi` for a real
 * bitfield store, matching retail; a plain mask expression compiles to
 * `rlwinm`/`clrlwi` instead) closed part of the gap. Field offsets and
 * both `cror eq,lt,eq` <= branch conditions still believed correct.
 * Remaining real residual, same class as fn_8013F9E8.c's own comment:
 * retail loads `lbl_8029FF28` (0.0f) once and reuses the register
 * across the whole function; this compile reloads it at each use.
 * Tried the same hoisted-local fix as that sibling - zero effect here.
 * Not chased further.
 */
void fn_8013FAC8(void *arg0, f32 farg0) {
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
