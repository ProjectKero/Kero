#include <dolphin/types.h>

/* Shared ramp/modulation-ramp state embedded at SlotRecord+0xA4 (passed as
 * "task+0xA4" throughout dsp/BuildDspCommandBuffer.c, which still keeps its
 * own extern declarations for these functions as raw `void *` per that
 * file's established convention - not touched here). 2 modes: mode 0 is a
 * classic 3-stage (attack/decay/sustain-depth) envelope; mode 1 is a
 * periodic/vibrato-style modulation driven by a phase accumulator into a
 * shared waveform table. Field offsets confirmed via ground-truth disasm
 * cross-check across all 5 functions in this file. */
typedef struct RampState {
    u8 mode;         /* 0 = 3-stage envelope, 1 = periodic/vibrato modulation */
    u8 phase;        /* current stage: 0/1/2 = envelope/vibrato stages, 3 = holding at a fixed value, 4 = "explicit fade" (set by MaybeStartRampFadeOut/MaybeRefreshRampFadeOut) */
    u8 pad2[2];
    s32 counter;     /* steps remaining until the next phase transition */
    s32 accum;       /* current output value, Q16.16 */
    s32 phaseAccum;  /* mode-1 phase accumulator into the waveform table (Q16.16); reused as scratch while retargeting */
    s32 rate;        /* per-step delta added to accum (mode 0) or phaseAccum (mode 1) */
    s32 dur1;        /* stage-1 duration in steps */
    s32 dur2;        /* stage-2 duration in steps */
    u16 depth;       /* target modulation depth (table index domain 0-0xC1) */
    u8 pad1e[2];
    s32 lastFadeDuration; /* +0x20: duration re-applied by MaybeRefreshRampFadeOut; where this gets written is not yet found in this cluster */
    u8 pad24[2];
    u8 useLinear;    /* +0x26: nonzero selects direct linear interpolation instead of the depth-curve/table path when retargeting mode 1 */
} RampState;

/* mode-1 waveform lookup table (u16 entries, valid index range 0-0xC1) */
extern u16 lbl_8025B788[0xC2];
/* mode-1 depth-curve lookup table (u8 entries, valid index range 0-0xC1),
 * consulted only when (re)targeting */
extern u8 lbl_8025B90C[0xC2];

/**
 * @note Address: 0x80113760
 * @note Size: 0x26C
 *
 * Advances a ramp to its next configured stage once its per-step counter
 * (see MaybeAdvanceRampStep) hits zero, or immediately (from
 * MaybeRestartRampAndCheckDone) to check whether it has any stages
 * configured at all. Mode 0 (envelope): stage 0 sets up a linear rise
 * over `dur1` steps if nonzero; else stage 2 sets up a linear fall to
 * `depth` over `dur2` steps if nonzero; else stage 3 holds at `depth` if
 * nonzero; else the envelope is fully done (accum reset to 0, returns 1).
 * Mode 1 (vibrato): stage 0 sets up a rise to full scale over `dur1`
 * steps (linear if `useLinear`, else phase-accumulator-driven through the
 * waveform table) if nonzero; else stage 2 sets up a fall to a
 * depth-curve-scaled sub-duration if nonzero; else stage 3 holds at a
 * depth-curve table value if `depth` is nonzero; else fully done (same
 * terminal reset, returns 1). Every other case (already-finished restart,
 * or a stage whose duration/depth is already exhausted) returns 0.
 *
 * NonMatching, 153/171 instructions differ (raw_bytes_match) despite
 * confirming both mode blocks really are `switch (phase)` statements with
 * real fallthrough (case 0 falls into case 1's dur2/sub-duration check,
 * which falls into case 2's depth check, which falls into case 4's
 * terminal reset - case 3 is the only real `default`) - written that way
 * here and it visibly improved the dispatch-cascade shape in a side-by-
 * side disasm read (retail's own `bt eq`/`bf lt` cascade matches a
 * sparse-case switch almost exactly), even though raw_bytes_match's own
 * count barely moved, because retail also keeps a fully separate literal
 * "li r3,<0|1>; blr" at EVERY case's return point instead of ours sharing
 * one epilogue via `b`. Every variant tried (per-case early return,
 * labelled blocks, restructuring the switches as if-chains) still gets
 * this identical-tail-folding from MWCC's own -O4 - the same class of gap
 * as dsp/AccumulateRampFieldChangedBit.c's single early-return case, just
 * repeated many more times in a function this size. Real logic/every
 * field offset/the depth-curve constant-193 divide and the 0xC1-entry
 * waveform table index math are all independently confirmed against
 * ground-truth disasm.
 */
s32 MaybeAdvanceRampPhase(RampState *r) {
    if (r->mode == 0) {
        switch (r->phase) {
        case 0:
            r->counter = r->dur1;
            if (r->dur1 != 0) {
                r->phase = 1;
                r->accum = 0;
                r->rate = (s32) (0x7FFF0000U / (u32) r->dur1);
                return 0;
            }
            /* fallthrough */
        case 1:
            r->counter = r->dur2;
            if (r->dur2 != 0) {
                r->phase = 2;
                r->accum = 0x7FFF0000;
                r->rate = -(s32) ((0x7FFF0000U - ((u32) r->depth << 16)) / (u32) r->dur2);
                return 0;
            }
            /* fallthrough */
        case 2:
            if (r->depth != 0) {
                r->phase = 3;
                r->accum = (s32) r->depth << 16;
                r->rate = 0;
                return 0;
            }
            /* fallthrough */
        case 4:
            r->accum = 0;
            return 1;
        default:
            return 0;
        }
    }

    switch (r->phase) {
    case 0:
        r->counter = r->dur1;
        if (r->dur1 != 0) {
            r->phase = 1;
            if (r->useLinear != 0) {
                r->phaseAccum = 0;
                r->rate = (s32) (0x7FFF0000U / (u32) r->dur1);
            } else {
                r->phaseAccum = 0;
                r->rate = (s32) (0xC10000U / (u32) r->dur1);
            }
            return 0;
        }
        /* fallthrough */
    case 1: {
        u32 t = ((u32) (0xC1 - r->depth) << 16) / 193U;
        u32 subDur = (t * (u32) r->dur2) >> 16;
        r->counter = (s32) subDur;
        if (subDur != 0) {
            r->phase = 2;
            r->accum = 0x7FFF0000;
            r->phaseAccum = 0xC10000;
            r->rate = -(s32) (((u32) (0xC1 - r->depth) << 16) / subDur);
            return 0;
        }
    }
        /* fallthrough */
    case 2:
        if (r->depth != 0) {
            s32 idx = 0xC1 - r->depth;
            if (idx < 0) {
                idx = 0;
            }
            r->phase = 3;
            r->accum = (s32) lbl_8025B788[idx] << 16;
            r->rate = 0;
            return 0;
        }
        /* fallthrough */
    case 4:
        r->accum = 0;
        return 1;
    default:
        return 0;
    }
}

/**
 * @note Address: 0x801139CC
 * @note Size: 0x28
 *
 * Forces a ramp's stage back to 0 (leaving its mode untouched) and
 * immediately tries to advance it - effectively "does this ramp have any
 * stages configured at all right now." Every caller in
 * dsp/BuildDspCommandBuffer.c tests the result against 0, so despite the
 * body below reading like a void tail-call, the real effective return
 * value is MaybeAdvanceRampPhase's own result (raw_bytes_match confirmed
 * true 100% either way, since retail's own code never touches r3 again
 * after the `bl` - the callee's return value is already sitting there).
 */
s32 MaybeRestartRampAndCheckDone(RampState *r) {
    r->phase = 0;
    return MaybeAdvanceRampPhase(r);
}

/* Shared "set a new fade/target duration" body for MaybeStartRampFadeOut
 * and MaybeRefreshRampFadeOut - both mark the ramp as an explicit stage-4
 * fade and (re)compute its rate, mode 0 linearly toward 0 and mode 1 via
 * the same float-based scale as retail (phase accumulator or depth-curve
 * index times a fixed constant, cast through double to match retail's
 * `__cvt_fp2unsigned`-based unsigned round). Compiled separately at both
 * call sites per this project's established MWCC -O4 branch-shape
 * plateau (see IntegrateDspParamDeltas.c's ClampFieldToS24 for the same
 * class of "first inlined copy is exact, later ones aren't" gap) - not
 * chased further given this is one static helper feeding 2 sites in the
 * SAME translation unit, same as that precedent. */
static s32 SetRampFadeDuration(RampState *r, s32 duration) {
    if (r->mode == 1) {
        if (r->useLinear == 0 || r->phase != 1) {
            r->phaseAccum = (s32) ((0xC1 - lbl_8025B90C[r->accum >> 21]) << 16);
        }

        {
            double phase = (double) (u32) r->phaseAccum;
            double dur = (double) duration;
            r->counter = (s32) ((u32) (phase * 0.00032383418874815106 * dur) >> 12);
        }
        r->phase = 4;

        if (r->counter != 0) {
            r->rate = -(r->phaseAccum / r->counter);
        } else {
            r->counter = 1;
            r->accum = 0;
            r->phaseAccum = 0;
            r->rate = 0;
            return 1;
        }
        return 0;
    }

    r->phase = 4;
    r->counter = duration;
    if (duration != 0) {
        r->rate = -(s32) ((u32) r->accum / (u32) duration);
        return 0;
    }
    r->counter = 1;
    r->rate = 0;
    return 1;
}

/**
 * @note Address: 0x801139F4
 * @note Size: 0x150
 *
 * Starts an explicit fade of a ramp over `duration` steps (called with
 * the literal constant 10 from BuildDspCommandBuffer.c when a task is
 * killed - `fn_801139F4(temp_r29 + 0xA4, 0xA)`), overriding whatever
 * envelope/vibrato stage it was in. See SetRampFadeDuration for the
 * shared body.
 *
 * NonMatching, 34/56 instructions differ (raw_bytes_match) - real logic
 * 100% confirmed via direct raw-bytes disassembly (not just diff_symbol's
 * own display, which mis-aligns badly on this function - always cross-
 * check with a direct `raw_symbol_bytes`+`disasm` read when its output
 * looks implausible, e.g. showing an `fctiwz` that isn't really there).
 * 2 real signature/type fixes found this way and applied: the phase-
 * accumulator/depth-curve-index shift stays SIGNED (`srawi`, matching
 * `accum`'s real s32 type - an earlier `(u32)` cast here was wrong), and
 * the final double-to-int conversion and the mode-0 divide are both
 * genuinely UNSIGNED (retail calls `__cvt_fp2unsigned` and uses `divwu`).
 * Remaining gap is retail checking `mode == 1` first (placing that
 * branch's body out-of-line, mode 0's body inline) while every source
 * shape tried here (implicit else, explicit `else if`, goto) either
 * reproduces that layout for THIS call site while regressing
 * MaybeRefreshRampFadeOut's copy of the same shared body, or vice versa -
 * the same "one shared static helper, two inlined copies, MWCC treats
 * them independently" class already documented in
 * dsp/IntegrateDspParamDeltas.c.
 */
s32 MaybeStartRampFadeOut(RampState *r, s32 duration) {
    return SetRampFadeDuration(r, duration);
}

/**
 * @note Address: 0x80113B44
 * @note Size: 0x168
 *
 * Re-applies the same fade duration as the last MaybeStartRampFadeOut
 * call, reading it back from +0x20 instead of taking a new one - "refresh
 * the current fade" (called from BuildDspCommandBuffer.c whenever a
 * task's own +0x24 bit 0x40 flag is set). Where +0x20 itself gets written
 * is not yet found in this cluster - likely set directly by
 * BuildDspCommandBuffer.c or a caller not yet identified.
 *
 * NonMatching, 38/56 instructions differ (raw_bytes_match) - same shared
 * body/gap as MaybeStartRampFadeOut (see SetRampFadeDuration).
 */
s32 MaybeRefreshRampFadeOut(RampState *r) {
    return SetRampFadeDuration(r, r->lastFadeDuration);
}

/**
 * @note Address: 0x80113CAC
 * @note Size: 0x198
 *
 * Advances a ramp by one step, writing the current output value's high
 * word to `*outHi` and a small signed per-step delta to `*outLo`, then
 * counting down `counter` and calling MaybeAdvanceRampPhase once it hits
 * zero (propagating ITS return value - 1 only once every configured
 * stage has fully run out). Stage 3 ("hold") in either mode just reports
 * the frozen value and 0, without touching counter/accum at all. Mode 1's
 * non-hold stages either integrate accum linearly (when `useLinear` and
 * in stage 1) or advance the phase accumulator through the waveform
 * table each step, reporting the OLD (pre-step) value.
 *
 * NonMatching, 94/121 instructions differ (raw_bytes_match) - real logic
 * 100% confirmed via direct raw-bytes disassembly on both sides (see
 * MaybeStartRampFadeOut's own note on why that's more trustworthy here
 * than diff_symbol's own display for this function). Same "mode == 1
 * checked/placed first" block-ordering gap as MaybeAdvanceRampPhase and
 * SetRampFadeDuration; tried checking mode 1 first (both with an explicit
 * `else if` and with `goto`) and it does NOT reliably help here either
 * (94/121 either way) since MaybeAdvanceRampPhase's fallthrough calls
 * also shift the surrounding register allocation - not chased further.
 */
s32 MaybeAdvanceRampStep(RampState *r, u16 *outHi, u16 *outLo) {
    s32 result = 0;

    if (r->mode == 0) {
        if (r->phase == 3) {
            *outHi = (u16) (r->accum >> 16);
            *outLo = 0;
            return 0;
        }

        *outHi = (u16) (r->accum >> 16);
        r->accum += r->rate;
        *outLo = (s16) (r->rate >= 0 ? r->rate >> 21 : -(-r->rate >> 21));

        if (--r->counter == 0) {
            result = MaybeAdvanceRampPhase(r);
        }
        return result;
    }

    if (r->phase == 3) {
        *outHi = (u16) (r->accum >> 16);
        *outLo = 0;
        return 0;
    }

    {
        s32 oldAccum = r->accum;

        if (r->useLinear != 0 && r->phase == 1) {
            r->accum += r->rate;
        } else {
            s32 idx;
            r->phaseAccum += r->rate;
            idx = 0xC1 - (((r->phaseAccum + 0x8000) >> 16));
            if (idx < 0) {
                idx = 0;
            }
            r->accum = (s32) lbl_8025B788[idx] << 16;
        }

        *outHi = (u16) (oldAccum >> 16);
        {
            s32 delta = r->accum - oldAccum;
            *outLo = (s16) (delta >= 0 ? delta >> 21 : -(-delta >> 21));
        }

        if (--r->counter == 0) {
            result = MaybeAdvanceRampPhase(r);
        }
        return result;
    }
}
