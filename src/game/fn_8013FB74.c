#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_8013FB74.h"

extern f32 lbl_8029FF28; /* 0.0f */

/**
 * @note Address: 0x8013FB74
 * @note Size: 0xA0
 *
 * Vibration-waveform table entry 0 of 4 (lbl_80261AE8[0] - see
 * game/fn_8013F894.c's own doc comment for the table; also
 * game/fn_8013F764.c's own hardcoded default pattern). Ramps +0x10
 * toward a bound: if the "direction" flag (+0x2) is clear, ramps up by
 * rate +0x14 toward max +0x20 (setting the flag once reached); if set,
 * ramps down by rate +0x18 toward the +0x1C bound, clearing the
 * "active" bit and pinning +0x10 to zero once reached. Quantizes the
 * final +0x10 value to the output byte (+0x3).
 *
 * NonMatching, 14 real diffs - the "TRUE 100%" claim here was never
 * actually rawdiff-verified and was false; corrected 2026-09-10, same
 * audit/false-claim class as fn_8013F764.c's own comment. Field offsets
 * and both `cror eq,gt/lt,eq` >=/<= branch conditions still believed
 * correct. Real residual: the `& ~0xFE` bit-clear compiles to retail's
 * `li r4,0; rlwimi r0,r4,1,24,30` here but a plain `clrlwi r0,r0,31` in
 * this compile - tried the shifted-literal form (`~(0x7F << 1)`) per
 * this project's usual bit-clear lever, zero effect. Also one small
 * branch-target/length shift upstream of that. Not chased further.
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
            M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) & ~0xFE);
            M2C_FIELD(arg0, f32 *, 0x10) = lbl_8029FF28;
        }
    }
    M2C_FIELD(arg0, s8 *, 3) = (s8) M2C_FIELD(arg0, f32 *, 0x10);
}
