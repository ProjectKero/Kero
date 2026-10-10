#ifndef GAME_TUBE_H
#define GAME_TUBE_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/PathExtraData.h"

void TickTube(Scene *scene, Actor *actor);
void StepRailRide(Actor *player, PathExtraData *path, Scene *scene);
void SetPathRadiusSpeedPull(Actor *actor, f32 x, f32 y, f32 z);
void BuildShapePathExtraData(Actor *actor);

#endif
