#ifndef _GAME_GETACTORWORLDBOUNDS
#define _GAME_GETACTORWORLDBOUNDS

#include <dolphin/types.h>
#include "game/Actor.h"
#include "dolphin/mtx.h"

void GetActorWorldBounds(Actor *actor, Vec *box, f32 margin);

#endif
