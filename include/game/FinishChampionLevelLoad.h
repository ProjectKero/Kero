#ifndef GAME_FINISHCHAMPIONLEVELLOAD_H
#define GAME_FINISHCHAMPIONLEVELLOAD_H

#include <dolphin/types.h>

struct LevelData;

/* The champion level state's setup once its scene has loaded (see the .c). */
void FinishChampionLevelLoad(struct LevelData *level);

#endif
