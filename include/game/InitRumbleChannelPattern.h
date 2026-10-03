#ifndef _GAME_INITRUMBLECHANNELPATTERN
#define _GAME_INITRUMBLECHANNELPATTERN

#include <dolphin/types.h>
#include "game/VibrationWaveformChannel.h"

void InitRumbleChannelPattern(PadRumbleTable *table, s32 index, f32 rateUp, f32 rateDown, f32 max, f32 bound);

#endif
