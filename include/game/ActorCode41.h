#ifndef GAME_ACTORCODE41_H
#define GAME_ACTORCODE41_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"

void TickActorCode41(Scene *scene, Actor *actor);
void SetActorCode41Catcher(Actor *actor, Actor *catcher);
Actor *InitActorCode41(Actor *actor, s32 param);

#endif
