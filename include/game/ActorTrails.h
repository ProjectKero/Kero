#ifndef GAME_ACTORTRAILS_H
#define GAME_ACTORTRAILS_H

#include <dolphin/types.h>
#include "game/Scene.h"
#include "game/Actor.h"

s32 TreeStateCallbackNoop1(Scene *scene, Actor *actor);
s32 TreeStateCallbackNoop2(Scene *scene, Actor *actor);
void TickCollisionTreeSiblings(Scene *scene, Actor *node);
s32 CheckObjectTrigger(Scene *scene, Actor *trigger);
s32 StepActorTrailTasks(Scene *scene, Actor *actor);
s32 TickActorTrailPools(Scene *scene, Actor *actor);
s32 UpdateModelActor(Scene *scene, Actor *actor);

#endif
