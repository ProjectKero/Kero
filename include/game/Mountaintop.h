#ifndef GAME_MOUNTAINTOP_H
#define GAME_MOUNTAINTOP_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/MountaintopExtraData.h"

void TickMountaintop(Scene *scene, Actor *actor);
s32 MoveMountaintopOwner(Scene *scene, Actor *actor, MountaintopExtraData *extra, f32 dt);
s32 UpdateMountaintopWaiting(Scene *scene, void *unused, MountaintopExtraData *ctx);

#endif
