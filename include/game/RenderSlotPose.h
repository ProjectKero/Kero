#ifndef GAME_RENDERSLOTPOSE_H
#define GAME_RENDERSLOTPOSE_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ModelExtraData.h"

void UpdatePosedActor(Actor *actor, ModelExtraData *extra, f32 dt);

void UpdatePoseIdleLoops(Actor *actor, ModelExtraData *extra, f32 dt);

void SetActorPose(Actor *actor, s32 pose);

void UpdateHubFollower(Actor *actor, ModelExtraData *extra, f32 dt);

void FollowCourseSelectModel(Actor *actor, ModelExtraData *extra, f32 dt);

void UpdateHubPosedCharacter(Actor *actor, ModelExtraData *extra, f32 dt);

void UpdateHubCharacterWalkPose(Actor *actor, ModelExtraData *extra, f32 dt);

void SetHubCharacterPose(Actor *actor, s32 pose);

#endif
