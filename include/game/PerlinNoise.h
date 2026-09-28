#ifndef _GAME_PERLINNOISE
#define _GAME_PERLINNOISE

#include <dolphin/types.h>

f32 noise3(f32 x, f32 y, f32 z);
f32 noise2(f32 x, f32 y);
f32 noise1(f32 x);
void InitNoiseTables(void);

#endif
