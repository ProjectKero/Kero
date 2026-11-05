#ifndef GAME_ACTORTYPECALLBACKS_H
#define GAME_ACTORTYPECALLBACKS_H

#include <dolphin/types.h>
#include "game/Scene.h"
#include "game/Actor.h"

s32 TickBranchActor(Scene *scene, Actor *actor);
s32 TickShapeActor(Scene *scene, Actor *actor);
void TickCollisionTreeSiblings(Scene *scene, Actor *node);
s32 CheckObjectTrigger(Scene *scene, Actor *trigger);
s32 StepActorTrailTasks(Scene *scene, Actor *actor);
s32 TickActorTrailPools(Scene *scene, Actor *actor);
s32 UpdateModelActor(Scene *scene, Actor *actor);

#endif
