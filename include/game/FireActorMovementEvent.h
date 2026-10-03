#ifndef _GAME_FN_800224DC
#define _GAME_FN_800224DC

#include <dolphin/types.h>
#include "game/Actor.h"

/* Real 1st param is Actor* - confirmed via game/AbandonGroundMovement.c's own
 * actor->rot[1]/rot[2]/posX field reads feeding this exact argument,
 * and this function's own actor->extraData/posX field accesses. */
void FireActorMovementEvent(Actor *actor, s32 b);

void FireActorMovementEvent(Actor *actor, s32 b);

#endif
