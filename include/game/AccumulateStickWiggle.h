#ifndef _GAME_ACCUMULATELEVELTICKANDCSTICKDELTA
#define _GAME_ACCUMULATELEVELTICKANDCSTICKDELTA

#include <dolphin/types.h>

struct LevelData;

void AccumulateStickWiggle(s32 unused, s32 ticks, struct LevelData *level);

#endif
