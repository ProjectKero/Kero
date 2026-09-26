#ifndef _GAME_ACTORCOUNTERBYTE0X1E_2
#define _GAME_ACTORCOUNTERBYTE0X1E_2

#include <dolphin/types.h>
#include "game/Actor.h"

void MaybeDecrementActorCounterByte0x1E_2(Actor *actor);
void MaybeIncrementActorCounterByte0x1E_2(Actor *actor);
s32 MaybeResetActorCounterByte0x1EToOne_2(Actor *actor);

#endif
