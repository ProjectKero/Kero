#ifndef DSP_SYNTHADSR_H
#define DSP_SYNTHADSR_H

#include <dolphin/types.h>
#include "game/RampState.h"

/* MusyX synth_ac.c / synth_adsr.c entry points (src/musyx/runtime), declared
 * with Kero's own types for callers not yet ported to MusyX headers. */
s32 sndPitchUpOne(u16 note);
u32 sndGetPitch(u8 key, u32 sInfo);
u32 adsrConvertTimeCents(s32 tc);
s32 salChangeADSRState(RampState *r);
s32 adsrSetup(RampState *r);
s32 adsrStartRelease(RampState *r, s32 duration);
s32 adsrRelease(RampState *r);
s32 adsrHandle(RampState *r, u16 *outHi, u16 *outLo);
u32 adsrHandleLowPrecision(void *arg0, void *outArg1, void *outArg2);

#endif
