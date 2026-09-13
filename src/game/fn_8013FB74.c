#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_8013FB74.h"
#include "game/VibrationWaveformFlags.h"

extern const f32 lbl_8029FF28; /* 0.0f */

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
 * TRUE 100% (byte-identical, confirmed 2026-09-13 via direct objdump
 * diff against the extracted target.o - not just report.json's fuzzy
 * score). Field offsets and both `cror eq,gt/lt,eq` >=/<= branch
 * conditions confirmed correct. The `& ~0xFE` bit-clear closed most of
 * an earlier 14-diff gap once rewritten as a real
 * `VibrationWaveformFlags` bitfield write (see
 * include/game/VibrationWaveformFlags.h) - MWCC's bitfield-store
 * codegen materializes the assigned value into a register and inserts
 * via `rlwimi` even for a literal 0, matching retail exactly; a plain
 * `&=`/mask expression compiles to `rlwinm`/`clrlwi` instead. The final
 * 2-instruction residual (retail interleaves the `lbl_8029FF28` load
 * between the `rlwimi` bitfield compute and the `stb` that stores it,
 * i.e. `rlwimi; lfs; stb; stfs`, while a plain `extern f32` here
 * scheduled the load AFTER the `stb` instead) was closed by declaring
 * the extern `const` (`extern const f32 lbl_8029FF28;`): telling MWCC
 * the load has no aliasing side effects let its -O4 scheduler hoist it
 * to the exact same slot retail uses. Swapping the 2 C statements'
 * source order outright (tried previously) is a different, wrong fix -
 * it regressed to 85%. See kero_register-tiebreak's "anonymous-vs-named
 * pooled constant" section: a bare non-`const` extern on a read-only
 * pooled constant is a real scheduling hazard, not a cosmetic choice.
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
