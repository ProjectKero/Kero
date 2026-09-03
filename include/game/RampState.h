#ifndef _GAME_RAMPSTATE
#define _GAME_RAMPSTATE

#include <dolphin/types.h>

/* Ramp/modulation-ramp state machine embedded at SlotRecord+0xA4 (see
 * game/SlotRecord.h's `ramp` field) and manipulated exclusively by
 * dsp/PitchRampState.c's 5 functions - see that file's own top comment for
 * the full 2-mode (envelope/vibrato) writeup. 2 modes: mode 0 is a classic
 * 3-stage (attack/decay/sustain-depth) envelope; mode 1 is a
 * periodic/vibrato-style modulation driven by a phase accumulator into a
 * shared waveform table. Field offsets confirmed via ground-truth disasm
 * cross-check across all 5 functions in dsp/PitchRampState.c. Moved to this
 * shared header (from being local to PitchRampState.c) so SlotRecord.h can
 * use the real type for its `ramp` field instead of a raw byte blob. */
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

#endif
