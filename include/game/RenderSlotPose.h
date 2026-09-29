#ifndef GAME_RENDERSLOTPOSE_H
#define GAME_RENDERSLOTPOSE_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/RenderSlotExtraData.h"

void UpdatePosedRenderSlot(Actor *actor, RenderSlotExtraData *extra, f32 dt);
void UpdatePoseIdleLoops(Actor *actor, RenderSlotExtraData *extra, f32 dt);
void SetRenderSlotPose(Actor *actor, s32 pose);
void fn_80047A00(Actor *actor, RenderSlotExtraData *extra, f32 dt);
void fn_80047A30(Actor *actor, RenderSlotExtraData *extra, f32 dt);
void fn_80047DA8(Actor *actor, RenderSlotExtraData *extra, f32 dt);
void Nop_80047698(Actor *actor, RenderSlotExtraData *extra, f32 dt);
void fn_80047FB8(Actor *actor, RenderSlotExtraData *extra, f32 dt);
void fn_800482D4(Actor *actor, s32 pose);

#endif
