#ifndef GAME_RENDERSLOTPOSE_H
#define GAME_RENDERSLOTPOSE_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/RenderSlotExtraData.h"

void UpdatePosedRenderSlot(Actor *actor, RenderSlotExtraData *extra, f32 dt);
void UpdatePoseIdleLoops(Actor *actor, RenderSlotExtraData *extra, f32 dt);
void SetRenderSlotPose(Actor *actor, s32 pose);
void UpdateHubFollower(Actor *actor, RenderSlotExtraData *extra, f32 dt);
void FollowCourseSelectModel(Actor *actor, RenderSlotExtraData *extra, f32 dt);
void UpdateHubPosedCharacter(Actor *actor, RenderSlotExtraData *extra, f32 dt);
void Nop_80047698(Actor *actor, RenderSlotExtraData *extra, f32 dt);
void UpdateHubCharacterWalkPose(Actor *actor, RenderSlotExtraData *extra, f32 dt);
void SetHubCharacterPose(Actor *actor, s32 pose);

#endif
