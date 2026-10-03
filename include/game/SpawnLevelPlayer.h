#ifndef _GAME_SPAWNLEVELPLAYER
#define _GAME_SPAWNLEVELPLAYER

#include <dolphin/types.h>
#include "game/LevelTransitionParams.h"

struct LevelData;
void SpawnLevelPlayer(struct LevelData *level, s32 playerIndex, LevelTransitionPlayerRecord *entry);

#endif
