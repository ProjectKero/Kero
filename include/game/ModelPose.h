#ifndef GAME_MODELPOSE_H
#define GAME_MODELPOSE_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ModelExtraData.h"
#include "game/ModelAnim.h"

/* ModelExtraData.pose of the world hub's player (UpdateHubPosedCharacter),
 * set by SetHubCharacterPose. */
typedef enum HubPlayerPose {
    HUB_PLAYER_POSE_WALK = 0, /* standing or walking with the stick */
    HUB_PLAYER_POSE_SLEEP = 1 /* left alone, it falls asleep until woken */
} HubPlayerPose;

/* Face textures of the hub player's model (s_puri.msf texture numbers),
 * drawn by its face shape. */
typedef enum HubPlayerFace {
    HUB_FACE_AWAKE = 1,   /* eyes open */
    HUB_FACE_DROWSY = 9,  /* eyelids half closed */
    HUB_FACE_ASLEEP = 11  /* eyes shut */
} HubPlayerFace;

void UpdatePosedActor(Actor *actor, ModelExtraData *extra, f32 dt);

void UpdatePoseIdleLoops(Actor *actor, ModelExtraData *extra, f32 dt);

void SetActorPose(Actor *actor, s32 pose);

void UpdateHubFollower(Actor *actor, ModelExtraData *extra, f32 dt);

void FollowWorldHubLeader(Actor *actor, ModelExtraData *extra, f32 dt);

void UpdateHubPosedCharacter(Actor *actor, ModelExtraData *extra, f32 dt);

void UpdateHubCharacterWalkPose(Actor *actor, ModelExtraData *extra, f32 dt);

void SetHubCharacterPose(Actor *actor, s32 pose);

#endif
