#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_8013F924.h"
#include "game/VibrationWaveformFlags.h"

extern f32 lbl_8029FF28; /* 0.0f */
extern f32 lbl_8029FF2C; /* 0.5f */
extern f32 lbl_8029FF30; /* 255.0f */
f32 fn_80140A30(f32 a, f32 b);

/**
 * @note Address: 0x8013F924
 * @note Size: 0xC4
 *
 * Vibration-waveform table entry 3 of 4 (lbl_80261AE8[3] - see
 * game/fn_8013F894.c's own doc comment for the table). Advances the
 * channel's own smoothed level (+0x4, rate +0x14) and a 2nd tracked
 * value (+0x10, rate +0x18, decreasing). Once +0x10 drops to/below
 * zero, clears the "active waveform" bits (+0x0 & ~0xFE); otherwise
 * calls `fn_80140A30(level, rateDown)` (the m2c-guessed 1-arg call was
 * wrong - ground-truth disasm shows f2 still holds +0x18's own just-
 * loaded value, live and unclobbered, at the call site: a real 2nd
 * argument the decompiler missed, not a bare 1-arg call - matches
 * fn_80140A30's own confirmed real signature, see
 * include/game/fn_80140A30.h), scales/clamps the result against the
 * min/max bounds (+0x1C/+0x20), and combines it with the +0x10 value
 * via a fixed 255.0f scale to produce the final quantized output byte
 * (+0x3).
 *
 * NonMatching, 78.3% fuzzy match (report.json), up from an initial
 * false "TRUE 100%" claim (never actually rawdiff-verified; corrected
 * 2026-09-10, same audit class as fn_8013F764.c's own comment) and a
 * genuine 49-real-diff NonMatching baseline. The `& ~0xFE` bit-clear
 * rewritten as a real `VibrationWaveformFlags` bitfield write (see
 * include/game/VibrationWaveformFlags.h - MWCC materializes even a
 * literal 0 into a register and inserts via `rlwimi` for a real
 * bitfield store, matching retail; a plain mask expression compiles to
 * `rlwinm`/`clrlwi` instead) closed part of the gap. Field offsets/
 * arguments (including the fn_80140A30 missing-arg fix) still believed
 * correct. Two stacked real residuals remain: the same lbl_8029FF28
 * register-caching class as fn_8013F9E8.c/fn_8013FAC8.c's own comments
 * (tried the same hoisted-local fix here too, zero effect); and a real
 * 16-byte stack-frame gap (retail 0x20, this compile 0x30) from an
 * extra saved f31 + `psq_st` our compile emits that retail doesn't,
 * likely tied to how `lbl_8029FF2C` (0.5f) survives across the
 * `fn_80140A30` call - not yet root-caused. Not chased further.
 */
void fn_8013F924(void *arg0, f32 farg0) {
    f32 level;
    f32 result;

    level = M2C_FIELD(arg0, f32 *, 4) + M2C_FIELD(arg0, f32 *, 0x14) * farg0;
    M2C_FIELD(arg0, f32 *, 4) = level;
    M2C_FIELD(arg0, f32 *, 0x10) = M2C_FIELD(arg0, f32 *, 0x10) - M2C_FIELD(arg0, f32 *, 0x18) * farg0;
    if (M2C_FIELD(arg0, f32 *, 0x10) <= lbl_8029FF28) {
        ((VibrationWaveformFlags *) arg0)->reserved = 0;
    } else {
        result = lbl_8029FF2C * fn_80140A30(level, M2C_FIELD(arg0, f32 *, 0x18)) + lbl_8029FF2C;
        if (result < M2C_FIELD(arg0, f32 *, 0x1C)) {
            result = lbl_8029FF28;
        } else if (result > M2C_FIELD(arg0, f32 *, 0x20)) {
            result = M2C_FIELD(arg0, f32 *, 0x20);
        }
        result = lbl_8029FF30 * (result * M2C_FIELD(arg0, f32 *, 0x10));
    }
    M2C_FIELD(arg0, s8 *, 3) = (s8) result;
}
