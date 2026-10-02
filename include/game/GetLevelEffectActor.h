#ifndef GAME_GETLEVELEFFECTACTOR_H
#define GAME_GETLEVELEFFECTACTOR_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* The level's effect actor number `idx`, made on first use. */
Actor *GetLevelEffectActor(s32 idx);

#endif
