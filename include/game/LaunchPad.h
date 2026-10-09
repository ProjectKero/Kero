#ifndef GAME_LAUNCHPAD_H
#define GAME_LAUNCHPAD_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/SetLaunchPadRange.h"
#include "game/Scene.h"

void TickLaunchPad(Scene *scene, Actor *actor);
void SetLaunchPadRange(struct Actor *cannon, f32 range);
void AddLaunchPadPart(s32 a, s32 b, f32 c);
Actor *InitLaunchPad(Actor *actor, f32 value, s32 yaw, s32 pitch);

#endif
