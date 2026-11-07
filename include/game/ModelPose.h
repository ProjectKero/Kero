#ifndef GAME_MODELPOSE_H
#define GAME_MODELPOSE_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ModelExtraData.h"

/* ModelExtraData.pose of the world hub's player (UpdateHubPosedCharacter),
 * set by SetHubCharacterPose. */
typedef enum HubPlayerPose {
    HUB_PLAYER_POSE_WALK = 0, /* standing or walking with the stick */
    HUB_PLAYER_POSE_SLEEP = 1 /* left alone, it falls asleep until woken */
} HubPlayerPose;

/* Animation channels of the world hub's characters, named as in the hub
 * player's model (s_puri.msf). The run set (0-4) is shared with the
 * follower; 5-8 are the player's sleeping set. */
typedef enum HubCharacterAnim {
    HUB_ANIM_STAND = 0,        /* mc_stand */
    HUB_ANIM_STAND_RUN = 1,    /* mc_stand_run: setting off */
    HUB_ANIM_RUN_LOOP = 2,     /* mc_run_loop */
    HUB_ANIM_RUN_STOP = 3,     /* mc_run_stop */
    HUB_ANIM_RUN_STOP_2 = 4,   /* mc_run_stop again (same name and length); never queued */
    HUB_ANIM_FALL_ASLEEP = 5,  /* man_stand_sleep */
    HUB_ANIM_SLEEP = 6,        /* man_sleep, followed by SFX_HUB_IDLE */
    HUB_ANIM_SLEEP_2 = 7,      /* man_sleep_2: the sleep loop */
    HUB_ANIM_WAKE_UP = 8       /* man_sleep2stand */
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
