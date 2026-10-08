#ifndef GAME_TICKTARGET_H
#define GAME_TICKTARGET_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/TargetExtraData.h"
#include "game/Scene.h"

void TickTarget(Scene *scene, Actor *actor);
s32 TickTargetIdle(Scene *scene, Actor *actor, TargetExtraData *extra);

#endif
