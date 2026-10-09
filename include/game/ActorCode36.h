#ifndef GAME_ACTORCODE36_H
#define GAME_ACTORCODE36_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/PathExtraData.h"

void TickActorCode36(Scene *scene, Actor *actor);
void StepRailRide(Actor *player, PathExtraData *path, Scene *scene);
void SetActorExtraDataFloats0x1C0x200x24(Actor *actor, f32 x, f32 y, f32 z);
void BuildShapePathExtraData(Actor *actor);

#endif
