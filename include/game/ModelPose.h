#ifndef GAME_MODELPOSE_H
#define GAME_MODELPOSE_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ModelExtraData.h"

/* ModelExtraData.pose of the world hub's player (UpdateHubPosedCharacter),
 * set by SetHubCharacterPose. */
typedef enum HubPlayerPose {
    HUB_PLAYER_POSE_WALK = 0, /* standing or walking with the stick */
    HUB_PLAYER_POSE_DOZE = 1  /* left alone, it nods off until woken */
} HubPlayerPose;

/* Animation channels of the world hub's characters. The walk set (0-4) is
 * shared with the follower; 5-8 are the player's dozing set. */
typedef enum HubCharacterAnim {
    HUB_ANIM_IDLE = 0,           /* standing */
    HUB_ANIM_WALK_START = 1,     /* setting off */
    HUB_ANIM_WALK = 2,           /* the walk loop */
    HUB_ANIM_WALK_STOP = 3,      /* coming to a stop */
    HUB_ANIM_WALK_STOP_ALT = 4,  /* a second stop, never queued */
    HUB_ANIM_DOZE_OFF = 5,       /* nodding off */
    HUB_ANIM_DOZE_STIR = 6,      /* stirring in its sleep, with SFX_HUB_IDLE */
    HUB_ANIM_DOZE = 7,           /* the sleep loop */
    HUB_ANIM_WAKE_UP = 8         /* waking up */
} HubCharacterAnim;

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
