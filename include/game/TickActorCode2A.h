#ifndef GAME_TICKACTORCODE2A_H
#define GAME_TICKACTORCODE2A_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ActorCode2AExtraData.h"
#include "game/Scene.h"

void TickActorCode2A(Scene *scene, Actor *actor);
s32 TickActorCode2AIdle(Scene *scene, Actor *actor, ActorCode2AExtraData *extra);

#endif
