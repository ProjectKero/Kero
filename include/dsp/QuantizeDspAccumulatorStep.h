#ifndef _DSP_QUANTIZEDSPACCUMULATORSTEP
#define _DSP_QUANTIZEDSPACCUMULATORSTEP

#include <dolphin/types.h>

void MaybeQuantizeDspAccumulatorStep(s32 *oldValueOut, s16 *stepOut, s32 *accum);

#endif
