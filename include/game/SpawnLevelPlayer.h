#ifndef _GAME_SPAWNLEVELPLAYER
#define _GAME_SPAWNLEVELPLAYER

#include <dolphin/types.h>
#include "game/LevelTransitionParams.h"

void SpawnLevelPlayer(void *ctx, s32 playerIndex, LevelTransitionPlayerRecord *entry);

#endif
