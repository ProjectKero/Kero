#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/ScaleRecord.h"

extern f32 lbl_8029EC60; /* confirmed 30.0f constant, .sdata2:0x8029EC60 - reads
                             like a frames-per-second scalar given its use below */

/**
 * @note Address: 0x800A1E6C
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Returns TRUE if `arg0` is a live/in-use ScaleRecord: non-NULL, with a
 * nonzero `type` and a nonzero `count`. Used alongside
 * IsScaleRecordFinished below by callers such as ResultsStateUpdate.c's
 * per-player widget tick loop to gate "still animating" work on an
 * active-but-not-yet-finished record.
 */
s32 IsScaleRecordActive(ScaleRecord *arg0) {
    if ((arg0 != NULL) && (arg0->type != 0) && (arg0->count != 0)) {
        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x800A1E9C
 * @note Size: 0xB0
 * @note Match: 100% (fuzzy)
 *
 * Retail never keeps `rec` live across all 5 checkpoint checks below:
 * it re-derives `arg0[i]->+0x20` from scratch for checks 2-5 instead
 * of reusing the pointer from check 1 - do not hoist that read.
 *
 * The "has this fn_800A2114/MaybeAppendCurveSampleRef descriptor's
 * pointer-list schedule finished?" check - the only consumer that reads
 * the contents of the records that descriptor family points at (both
 * fn_800A2114 and MaybeAppendCurveSampleRef only ever collect/store the
 * raw pointers, never dereference them). Called from 6 sites project-wide
 * (game/UpdateChampionCompletionPhase.c among them), all passing the same
 * kind of "resolved course handle" pointer fn_800A2114 fills.
 *
 * `arg0` NULL is treated as an automatic pass (returns TRUE). Otherwise:
 * reads the descriptor's own u16 "count" field (+0x1A, the same field
 * MaybeAppendCurveSampleRef increments) and a single f32 at +0x0 - a
 * plain per-frame elapsed-time accumulator living at the START of this
 * same "resolved course handle" blob (see game/AccumulateOptionalFloat.c),
 * incremented by delta-time every frame independent of this curve/
 * descriptor subsystem. Multiplying that elapsed-seconds value by
 * `lbl_8029EC60` (30.0f) and truncating to an integer converts it to an
 * elapsed FRAME COUNT - i.e. this is a timed-schedule gate, not a curve
 * evaluation.
 *
 * If count <= 0, automatic pass. Otherwise walks the descriptor's own
 * capped pointer array (+0x20, one raw record pointer per entry, exactly
 * `count` of them) and, for EACH referenced record, checks 5 different
 * SIGNED 16-BIT fields at a fixed arithmetic offset sequence (+0x2, +0xA,
 * +0x12, +0x1A, +0x22 - each exactly 8 bytes past the last) against the
 * elapsed-frame-count threshold: if ANY of the 5 exceeds it, returns
 * FALSE immediately (schedule not yet complete). Only once every
 * referenced record's every one of its 5 checkpoints has elapsed does
 * this return TRUE.
 *
 * These 5 read offsets do NOT cleanly line up with SweepCurveSample's own
 * currently-declared field layout (game/sweep_data/sweep_data_8017BC5C.c:
 * `rangeStart`/`rangeEnd` f32 at +0/+4, `step` u8 at +27, `flag` u8 at
 * +31, everything else declared `reserved`) - e.g. +0x2 falls INSIDE
 * `rangeStart`'s own 4 bytes, and +0x1A(=26)/+0x1B(=27, `step`) straddle
 * the reserved0/step boundary. Every pointer fn_800A2114 collects lands
 * inside a real SweepCurveSample[] array, so this isn't a wrong-struct-
 * family read - it strongly suggests SweepCurveSample's "reserved" byte
 * ranges actually hide 5 real, evenly (8-byte-)spaced s16 "checkpoint"
 * fields (at +2, +10, +18, +26, +34, i.e. the same +2 sub-offset repeated
 * every 8 bytes) that the struct's current field list doesn't yet name -
 * left as raw offset casts here rather than forcing an unverified struct
 * correction. */
s32 IsScaleRecordFinished(ScaleRecord *arg0) {
    if (arg0 != NULL) {
        s32 count = arg0->count;
        s32 threshold = (s32) (lbl_8029EC60 * arg0->elapsed);
        s32 i;

        for (i = 0; i < count; i++) {
            u8 *rec = (u8 *) arg0->records[i];

            if (M2C_FIELD(rec, s16 *, 0x2) > threshold) {
                return FALSE;
            }
            if (M2C_FIELD((u8 *) arg0->records[i], s16 *, 0xA) > threshold) {
                return FALSE;
            }
            if (M2C_FIELD((u8 *) arg0->records[i], s16 *, 0x12) > threshold) {
                return FALSE;
            }
            if (M2C_FIELD((u8 *) arg0->records[i], s16 *, 0x1A) > threshold) {
                return FALSE;
            }
            if (M2C_FIELD((u8 *) arg0->records[i], s16 *, 0x22) > threshold) {
                return FALSE;
            }
        }
    }
    return TRUE;
}
