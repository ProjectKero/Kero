#ifndef _GAME_NOISE2D
#define _GAME_NOISE2D

#include <dolphin/types.h>

f32 Noise3D(f32 x, f32 y, f32 z);
f32 Noise2D(f32 x, f32 y);
f32 Noise1D(f32 x);
void InitNoiseTables(void);

#endif
