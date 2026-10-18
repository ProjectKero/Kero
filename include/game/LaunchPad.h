#ifndef GAME_LAUNCHPAD_H
#define GAME_LAUNCHPAD_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"

void TickLaunchPad(Scene *scene, Actor *actor);
void SetLaunchPadRange(struct Actor *cannon, f32 range);
void AddLaunchPadPart(struct Actor *actor, struct Actor *part, f32 offset);
Actor *InitLaunchPad(Actor *actor, f32 value, s32 yaw, s32 pitch);

#endif
