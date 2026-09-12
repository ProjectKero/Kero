#include <dolphin/types.h>
#include "m2c_macros.h"

extern f32 lbl_8029EC60; /* confirmed 30.0f constant, .sdata2:0x8029EC60 - reads
                             like a frames-per-second scalar given its use below */

/* Auto-integrated by tools/m2c_sweep.py: byte-exact match confirmed by
 * objdiff against the retail DOL. Names/types/locals are m2c's raw
 * guesses, not verified. Address-contiguous with fn_800A1E9C below,
 * fused into this file. */
s32 fn_800A1E6C(void *arg0) {
    if ((arg0 != NULL) && ((u16) M2C_FIELD(arg0, u16 *, 0x1C) != 0) && ((u16) M2C_FIELD(arg0, u16 *, 0x1A) != 0)) {
        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x800A1E9C
 * @note Size: 0xB0
 * TRUE 100% (found by decomp-permuter, iteration 29, zero score, then
 * verified with a real rebuild + report regen). The prior register
 * tie-break diagnosis (`threshold`/`rec` swapped r4/r5) was a red
 * herring - the real fix is that retail never keeps `rec` live across
 * all 5 checkpoint checks: it re-derives `arg0[i]->+0x20` from scratch
 * for checks 2-5 instead of reusing the pointer from check 1.
 *
 * The real "does this fn_800A2114/MaybeAppendCurveSampleRef descriptor's
 * pointer list pass?" check - the first CONFIRMED code that actually
 * READS the contents of records that descriptor family points at
 * (fn_800A2114 itself and MaybeAppendCurveSampleRef only ever collect/
 * store raw pointers, never dereference them - see both functions' own
 * headers). 6 real `bl` callers found project-wide (game/fn_800085E0.c
 * among them), all passing the SAME kind of "resolved course handle"
 * pointer fn_800A2114 fills.
 *
 * `arg0` NULL is treated as an automatic pass (returns TRUE). Otherwise:
 * reads the descriptor's own u16 "count" field (+0x1A, the exact field
 * MaybeAppendCurveSampleRef increments) and a single f32 at +0x0 -
 * NEVER written anywhere in fn_800A2114 itself (confirmed via grep - that
 * function only memsets it to 0 as part of its initial 0x88-byte
 * zero-fill), but confirmed elsewhere (game/AccumulateOptionalFloat.c's
 * own doc comment + its real caller in game/LevelStateUpdate.c) to be a
 * plain per-frame elapsed-time accumulator living at the START of this
 * same "resolved course handle" blob, incremented by delta-time every
 * frame independent of this whole curve/descriptor subsystem. Multiplying
 * that elapsed-seconds value by `lbl_8029EC60` (30.0f) and truncating to
 * an integer converts it to an elapsed FRAME COUNT - i.e. this is a timed-
 * schedule gate, not a curve evaluation.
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
 * IMPORTANT OPEN DISCREPANCY: these 5 read offsets do NOT cleanly line up
 * with SweepCurveSample's own currently-declared field layout (game/
 * sweep_data/sweep_data_8017BC5C.c: `rangeStart`/`rangeEnd` f32 at +0/+4,
 * `step` u8 at +27, `flag` u8 at +31, everything else declared
 * `reserved`) - e.g. +0x2 falls INSIDE `rangeStart`'s own 4 bytes, and
 * +0x1A(=26)/+0x1B(=27, `step`) straddle the reserved0/step boundary.
 * Every pointer fn_800A2114 collects is independently confirmed (via a
 * whole-DOL sample check) to land inside a real SweepCurveSample[] array,
 * so this isn't a wrong-struct-family read - but it strongly suggests
 * SweepCurveSample's "reserved" byte ranges actually hide 5 real, evenly
 * (8-byte-)spaced s16 "checkpoint" fields (at +2, +10, +18, +26, +34,
 * i.e. the SAME +2 sub-offset repeated every 8 bytes) that the struct's
 * current field list doesn't yet name - left as raw offset casts here
 * rather than forcing an unverified struct correction; a real one would
 * need the actual retail data bytes checked at all 5 spots across many
 * records first, not just this one consumer's read pattern. Either way:
 * still integer frame-count "milestone" comparisons, not floats or
 * per-vertex colors - no evidence here either for a rainbow ballistic
 * trajectory arc (color ramp / arc-length parameterization) at this
 * level of the chain. */
s32 fn_800A1E9C(void *arg0) {
    if (arg0 != NULL) {
        s32 count = M2C_FIELD(arg0, u16 *, 0x1A);
        s32 threshold = (s32) (lbl_8029EC60 * M2C_FIELD(arg0, f32 *, 0x0));
        s32 i;

        for (i = 0; i < count; i++) {
            u8 *rec = M2C_FIELD((u8 *) arg0 + i * 4, u8 **, 0x20);

            if (M2C_FIELD(rec, s16 *, 0x2) > threshold) {
                return FALSE;
            }
            if (M2C_FIELD(M2C_FIELD((u8 *) arg0 + i * 4, u8 **, 0x20), s16 *, 0xA) > threshold) {
                return FALSE;
            }
            if (M2C_FIELD(M2C_FIELD((u8 *) arg0 + i * 4, u8 **, 0x20), s16 *, 0x12) > threshold) {
                return FALSE;
            }
            if (M2C_FIELD(M2C_FIELD((u8 *) arg0 + i * 4, u8 **, 0x20), s16 *, 0x1A) > threshold) {
                return FALSE;
            }
            if (M2C_FIELD(M2C_FIELD((u8 *) arg0 + i * 4, u8 **, 0x20), s16 *, 0x22) > threshold) {
                return FALSE;
            }
        }
    }
    return TRUE;
}
