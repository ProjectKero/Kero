#ifndef _GAME_CALCPROJECTILERANGE
#define _GAME_CALCPROJECTILERANGE

#include <dolphin/types.h>

f32 CalcProjectileRange(f32 speed, f32 angle, f32 divisor);
f32 CalcProjectileSpeed(f32 range, f32 angle, f32 divisor);

#endif
