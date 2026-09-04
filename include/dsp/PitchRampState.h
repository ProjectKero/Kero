#ifndef _DSP_PITCHRAMPSTATE
#define _DSP_PITCHRAMPSTATE

#include <dolphin/types.h>
#include "game/RampState.h"

/* The 5 functions of dsp/PitchRampState.c's ramp/modulation-ramp state
 * machine (see that file's own top comment for the full writeup) - all
 * called from dsp/BuildDspCommandBuffer.c, which used to redeclare each
 * one under its own stale fn_XXXXXXXX address name via local extern
 * instead of these real, already-identified names. */
s32 MaybeAdvanceRampPhase(RampState *r);
s32 MaybeRestartRampAndCheckDone(RampState *r);
s32 MaybeStartRampFadeOut(RampState *r, s32 duration);
s32 MaybeRefreshRampFadeOut(RampState *r);
s32 MaybeAdvanceRampStep(RampState *r, u16 *outHi, u16 *outLo);

#endif
