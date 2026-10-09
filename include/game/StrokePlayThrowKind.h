#ifndef _GAME_STROKEPLAYTHROWKIND
#define _GAME_STROKEPLAYTHROWKIND

#include <dolphin/types.h>

extern u8 g_strokePlayThrowKind;

extern u8 g_strokePlayCameraStarted;

extern f32 g_strokePlayFrozenPower; /* the power meter value the stop press froze */

extern f32 g_strokePlayPhaseTime;   /* seconds in the current stroke-play phase, reset on each phase entry */

extern f32 g_strokePlayRamp;        /* eases toward 1.0 or 0.0 as g_strokePlayRampUp selects */

#endif
