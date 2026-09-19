#ifndef DSP_PITCHRATE_H
#define DSP_PITCHRATE_H

#include <dolphin/types.h>

s32 ScaleBySemitone(u16 value);
u32 KeyToPitchStep(u8 key, u32 sample);
u32 CentsToMilliRatio(s32 cents);

#endif
