#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_8013F9E8.h"

extern f32 lbl_8029FF28; /* 0.0f */

/**
 * @note Address: 0x8013F9E8
 * @note Size: 0xE0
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
 * NonMatching, 34 real diffs - the "TRUE 100%" claim here was never
 * actually rawdiff-verified and was false; corrected 2026-09-10, same
 * audit/false-claim class as fn_8013F764.c's own comment. Field offsets
 * and all 4 `cror eq,lt/gt,eq` <=/>= branch conditions still believed
 * correct. Real residual: retail loads `lbl_8029FF28` (0.0f) ONCE at
 * function entry and reuses that same register for both the initial
 * `<= 0` comparison and the later `field0x10 = 0.0f` store; this
 * compile reloads it fresh at each use. Tried hoisting it into a single
 * named `zero` local used at all 3 sites - regressed (34 -> 50 diffs),
 * reverted. Not chased further.
 */
void fn_8013F9E8(void *arg0, f32 farg0) {
    f32 temp_f0;
    f32 temp_f1;

    temp_f0 = M2C_FIELD(arg0, f32 *, 4) - farg0;
    M2C_FIELD(arg0, f32 *, 4) = temp_f0;
    if (temp_f0 <= lbl_8029FF28) {
        M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) & ~0xFE);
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
