#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/InitSmoothedRumbleValue.h"

extern f32 lbl_8029FF1C; /* 0.0f */
extern f32 lbl_8029FF24; /* 0.001f */

/**
 * @note Address: 0x8013F718
 * @note Size: 0x4C
 * @note Match: 21.05% (fuzzy)
 *
 * Initializes one "channel" struct: stores the mode/slot byte `b` at
 * +0x0, zeroes +0x1/+0x2, sets +0x8/+0xC/+0x10 from `c`/`e`/`f`, +0x4 to
 * 0.0f, and +0x14 to 0.0f. +0x3C gets `d` unless `d <= 0.0f`, in which
 * case it gets a fallback 0.001f. Part of an 8-function cluster filling
 * the 0x8013F718-0x8013FC14 gap (see game/InitRumbleChannelPattern.c,
 * game/DriveRumbleMotor.c, game/fn_8013F894.c, game/ComputeVibrationWaveformEntry3.c,
 * game/fn_8013F9E8.c, game/ComputeVibrationWaveformEntry1.c, game/fn_8013FB74.c) - same
 * struct shape as the array-of-4 pad-rumble "channel" struct those
 * operate on (DriveRumbleMotor/fn_8013F894 iterate `lbl_8029C068[0..3]`,
 * each entry 0x24 bytes), but called here on a single 0x40-byte
 * instance (`g_fadeState`, a shared UI fade-state struct - see
 * game/CharacterSelectState.c's own extern comment) from
 * game/ResultsState.c, game/CourseSelectStateInit.c,
 * game/MaybeUpdateCourseSelectTransitionOut.c and
 * game/ActorEventHandlerCluster_80029FFC.c: a shared "smoothed value
 * with two rates and a target" utility reused for both controller
 * rumble output and UI fade/transition timing.
 *
 * NonMatching (17/27 raw diffs, 76 vs 80 bytes) - the earlier "TRUE 100%"
 * claim here was never actually verified via rawdiff and was false;
 * corrected 2026-09-10. Control flow/field offsets are still believed
 * correct (every store target and the fallback threshold match retail's
 * own field writes 1:1), but the instruction SCHEDULING differs: retail
 * interleaves the `d <= 0.0f` comparison (and its `lfs
 * lbl_8029FF1C@sda21` load) between the individual field stores, while
 * this compile groups every field store together first and evaluates
 * the comparison only afterward - real -O4 scheduling divergence, not a
 * logic difference (every individual instruction retail has, this
 * compile also has, just reordered). Also genuinely puzzling: retail's
 * compiled code has NO instruction writing field 0x3C in the `d > 0`
 * (keep-d) path at all - only the `d <= 0.0f` fallback branch stores to
 * it - yet the function is still 4 bytes LONGER than this compile's
 * unconditional-single-shared-store version, so the length gap isn't
 * explained by that difference alone. Tried removing the unconditional
 * shared store (writing 0x3C only inside the fallback branch, matching
 * retail's own instruction placement exactly) - made length WORSE, not
 * better (80 -> 84), so reverted; the real structural cause of retail's
 * interleaved scheduling is still unidentified. Not chased further this
 * pass - a fresh source-shape hypothesis or a permuter run is the next
 * lever, not more statement-order guessing.
 */
void InitSmoothedRumbleValue(void *a, s32 b, f32 c, f32 d, f32 e, f32 f) {
    f32 level;

    M2C_FIELD(a, s8 *, 0) = (s8) b;
    M2C_FIELD(a, s8 *, 1) = 0;
    M2C_FIELD(a, s8 *, 2) = 0;
    M2C_FIELD(a, f32 *, 8) = c;
    M2C_FIELD(a, f32 *, 4) = lbl_8029FF1C;
    M2C_FIELD(a, f32 *, 0xC) = e;
    M2C_FIELD(a, f32 *, 0x10) = f;
    level = d;
    if (level <= lbl_8029FF1C) {
        level = lbl_8029FF24;
    }
    M2C_FIELD(a, f32 *, 0x3C) = level;
    M2C_FIELD(a, s8 *, 3) = 0;
    M2C_FIELD(a, f32 *, 0x14) = lbl_8029FF1C;
}
