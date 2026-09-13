#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_8013FB74.h"
#include "game/VibrationWaveformFlags.h"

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
 * NonMatching, 95.0% fuzzy match (report.json), up from an initial
 * false "TRUE 100%" claim (never actually rawdiff-verified; corrected
 * 2026-09-10) and then a genuine partial fix. Field offsets and both
 * `cror eq,gt/lt,eq` >=/<= branch conditions confirmed correct. The
 * `& ~0xFE` bit-clear closed most of the original 14-diff gap once
 * rewritten as a real `VibrationWaveformFlags` bitfield write (see
 * include/game/VibrationWaveformFlags.h) - MWCC's bitfield-store
 * codegen materializes the assigned value into a register and inserts
 * via `rlwimi` even for a literal 0, matching retail exactly; a plain
 * `&=`/mask expression compiles to `rlwinm`/`clrlwi` instead, which is
 * what every earlier attempt (including the shifted-literal `~(0x7F <<
 * 1)` form) produced. Remaining 2-instruction residual: retail loads
 * `lbl_8029FF28` between computing the new flags value and storing it
 * (`rlwimi` then `lfs` then `stb`), while this compile's own bitfield
 * write and the following `lbl_8029FF28` store don't interleave that
 * way - tried swapping the 2 statements' order outright (regressed to
 * 85%, reverted), a genuine "compute now, delay the store" scheduling
 * shape with no C-level lever found yet.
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
