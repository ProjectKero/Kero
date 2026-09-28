#ifndef GAME_RENDERSLOTPOSE_H
#define GAME_RENDERSLOTPOSE_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/RenderSlotExtraData.h"

void UpdatePosedRenderSlot(Actor *actor, RenderSlotExtraData *extra, f32 dt);
void UpdatePoseIdleLoops(Actor *actor, RenderSlotExtraData *extra, f32 dt);
void SetRenderSlotPose(Actor *actor, s32 pose);

#endif
