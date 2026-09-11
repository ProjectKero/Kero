#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_8013F718.h"

extern f32 lbl_8029FF1C; /* 0.0f */
extern f32 lbl_8029FF24; /* 0.001f */

/**
 * @note Address: 0x8013F718
 * @note Size: 0x4C
 *
 * Initializes one "channel" struct: stores the mode/slot byte `b` at
 * +0x0, zeroes +0x1/+0x2, sets +0x8/+0xC/+0x10 from `c`/`e`/`f`, +0x4 to
 * 0.0f, and +0x14 to 0.0f. +0x3C gets `d` unless `d <= 0.0f`, in which
 * case it gets a fallback 0.001f. Part of an 8-function cluster filling
 * the 0x8013F718-0x8013FC14 gap (see game/fn_8013F764.c,
 * game/fn_8013F7B8.c, game/fn_8013F894.c, game/fn_8013F924.c,
 * game/fn_8013F9E8.c, game/fn_8013FAC8.c, game/fn_8013FB74.c) - same
 * struct shape as the array-of-4 pad-rumble "channel" struct those
 * operate on (fn_8013F7B8/fn_8013F894 iterate `lbl_8029C068[0..3]`,
 * each entry 0x24 bytes), but called here on a single 0x40-byte
 * instance (`lbl_802624E0`, a shared UI fade-state widget - see
 * game/CharacterSelectState.c's own extern comment) from
 * game/ResultsState.c, game/CourseSelectStateInit.c,
 * game/MaybeUpdateCourseSelectTransitionOut.c and
 * game/ActorEventHandlerCluster_80029FFC.c: a shared "smoothed value
 * with two rates and a target" utility reused for both controller
 * rumble output and UI fade/transition timing.
 *
 * TRUE 100% - control flow and every field offset/argument confirmed
 * against ground-truth disasm, rawdiff IDENTICAL.
 */
void fn_8013F718(void *a, s32 b, f32 c, f32 d, f32 e, f32 f) {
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
