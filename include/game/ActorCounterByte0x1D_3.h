#ifndef _GAME_ACTORCOUNTERBYTE0X1D_3
#define _GAME_ACTORCOUNTERBYTE0X1D_3

#include <dolphin/types.h>
#include "game/Actor.h"

void MaybeDecrementActorCounterByte0x1D_3(Actor *actor);
void MaybeIncrementActorCounterByte0x1D_3(Actor *actor);

void MaybeSetActorExtraDataFloatFields0x3CAnd0x40(Actor *actor, f32 a, f32 b);

#endif
