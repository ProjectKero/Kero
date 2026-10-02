#ifndef _GAME_ACTORCOUNTERBYTE0X1E_2
#define _GAME_ACTORCOUNTERBYTE0X1E_2

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

void DecrementActorCounterByte0x1E_2(Actor *actor);
void IncrementActorCounterByte0x1E_2(Actor *actor);
s32 ResetActorCounterByte0x1EToOne_2(Actor *target, Actor *mover, Vec *moverPos);

#endif
