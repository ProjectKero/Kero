#include <dolphin/types.h>
#include "m2c_macros.h"
#include "dsp/fn_80109800.h"

extern u8 lbl_8027DDC4[0x600]; /* real 0x20-slot, 0x30-byte-stride voice-fade table, see game/MaybeStartVoiceFade.c's own top comment for the confirmed per-slot field map */
extern u32 lbl_8029C5D0; /* bitfield: bit N set means slot N of lbl_8027DDC4 has a fade just (re)started - see game/MaybeStartVoiceFade.c's own extern comment */

/**
 * @note Address: 0x80109800
 * @note Size: 0x54
 *
 * First-time decompile of a previously fully-unclaimed gap. Returns 1
 * only if ALL of: the slot's own `type` byte (+0x2D) isn't 4 (outside
 * the real 0-3 category range game/MaybeStartVoiceFade.c's own comment
 * documents - likely an "unallocated slot" sentinel), `lbl_8029C5D0`'s
 * own bit `arg0` is set (a fade was started), and the slot's own
 * `start` (+0x8) is still above its own `target` (+0x4) - i.e. an
 * active downward fade hasn't yet reached its target. Returns 0
 * otherwise.
 *
 * TRUE 100% match (report.json). Writing the 3 checks as one combined
 * `&&` condition with a single trailing `return 1;`/`return 0;` (over
 * an initial 3-separate-early-return form) was needed to match
 * retail's real shape: all 3 real short-circuit failures share ONE
 * `return 0` epilogue, and the final float comparison compiles to a
 * plain `ble`/fallthrough branch pair instead of the branchless
 * `cror`/`mfcr`/`cntlzw` boolean-synthesis sequence 3 separate early
 * returns produced.
 */
s8 fn_80109800(u8 arg0) {
    u8 *slot = &lbl_8027DDC4[arg0 * 0x30];

    if (M2C_FIELD(slot, u8 *, 0x2D) != 4 && (lbl_8029C5D0 & (1 << arg0)) &&
        M2C_FIELD(slot, f32 *, 8) > M2C_FIELD(slot, f32 *, 4)) {
        return 1;
    }
    return 0;
}
