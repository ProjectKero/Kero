#ifndef _DSP_ACCUMULATERAMPFIELDCHANGEDBIT
#define _DSP_ACCUMULATERAMPFIELDCHANGEDBIT

#include <dolphin/types.h>

s32 MaybeAccumulateRampFieldChangedBit(u16 *out, u16 *changed, u16 *current, u16 target, s16 *bits, s16 mask);

#endif
