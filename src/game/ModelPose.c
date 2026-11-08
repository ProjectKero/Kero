#include <dolphin/types.h>

#include "game/Actor.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/ShapeSkinning.h"
#include "game/ModelExtraData.h"
#include "game/ModelPose.h"
#include "game/fabsf.h"
#include "game/PsVec.h"
#include "game/GroundProbe.h"
#include "game/GroundHeightProbes.h"
#include "game/SelectScreenState.h"
#include "game/Vec3Math.h"
#include "game/SoundPlayback.h"
#include "game/TexCacheEntries.h"
#include "game/RenderPipelineState.h"
#include "game/SweepCollision.h"
#include <dolphin/mtx.h>
#include "game/DrawItemList.h"
#include "game/ModelKeyLookup.h"
#include "game/ShapeRecord.h"
#include "game/WorldHubState.h"
#include "game/SfxIds.h"
#include "game/ModelAnim.h"

/*
 * Posed render slots (Sluggy in the world hub): the current pose picks its
 * animation (HubSluggyAnim).
 * Pose 0 is the plain idle loop, 6-9 play an idle variation a random
 * number of loops before returning to it, 10 and 11 hold a one-shot
 * animation (11 then drops back to pose 0).
 */

/* Whether the current animation reaches its end this frame. */
static inline BOOL AnimEndsThisFrame(ModelExtraData *extra, f32 dt) {
    return (extra->animTime + (s32) (1000.0f * (extra->animSpeed * dt))) > extra->animDuration;
}

/* Moves a walking hub character along its facing direction by this
 * frame's root motion, pushed out of the other hub models and the
 * collision, then settles it on the ground. The ground height picked
 * here is then overwritten by the probe position, so only the
 * collision-resolved height sticks. */
static inline void WalkAlongFacing(Actor *actor, ModelExtraData *extra) {
    if (fabsf(extra->rootDelta.y) > 1e-7f) {
        GroundProbe probe;
        WorldHubState *hub;

        ScaleAddVec(&probe.pos, &actor->rot[2], extra->rootDelta.y, &actor->pos);
        hub = g_selectScreenState.worldHub;
        /* FindSurfacesAboveAndBelow never reads `node`. */
        probe.node = actor;
        ResolveCircleOverlapXZ(hub->modelCount, hub->models, extra->collisionRadius, extra->height, actor,
                               &probe.pos);
        ResolveActorSweepCollision(actor, &probe.pos, 0, extra->collisionRadius, extra->height);
        switch (FindSurfacesAboveAndBelow(&probe) & GROUND_PROBE_FLOOR_AND_CEILING) {
        case 0:
            break;
        case GROUND_PROBE_FLOOR:
            actor->pos.y = probe.floorY;
            break;
        case GROUND_PROBE_CEILING:
            actor->pos.y = probe.ceilY;
            break;
        case GROUND_PROBE_FLOOR_AND_CEILING:
            if (probe.ceilY - actor->pos.y < 0.6f) {
                actor->pos.y = probe.ceilY;
            } else {
                actor->pos.y = probe.floorY;
            }
            break;
        }
        actor->pos = probe.pos;
    }
}

/* Shows face texture `frame`: shape 5's first primitive draws the
 * model's texture `frame`. */
static inline void SetFaceFrame(ModelExtraData *extra, s32 frame) {
    ParsedBlobHeader *link = extra->link;
    DrawItemList *face = GetTextureCacheSlot(g_renderState.texBindingCache, link->recordTable[5]->firstPrimitive.textureId);

    face->items->texIndex = frame + link->firstTexIndex;
}

/**
 * @note Address: 0x800482D4
 * @note Size: 0xB8
 *
 * Sets the hub player's pose. HUB_PLAYER_POSE_SLEEP falls asleep.
 * HUB_PLAYER_POSE_WALK stands it up, or, while it is asleep, queues waking
 * up unless it is already waking or standing. Either way the walk
 * request is cleared, and an animation already playing isn't restarted.
 */
void SetHubCharacterPose(Actor *actor, s32 pose) {
    s32 anim = -1;
    ModelExtraData *extra = actor->extraData;

    switch (pose) {
    case HUB_PLAYER_POSE_WALK:
        if (extra->pose == HUB_PLAYER_POSE_SLEEP) {
            s32 current = extra->animIndex;

            if (current != HUB_ANIM_WAKE_UP && current != HUB_ANIM_STAND) {
                extra->pendingAnim = HUB_ANIM_WAKE_UP;
            }
        } else {
            anim = HUB_ANIM_STAND;
        }
        break;
    case HUB_PLAYER_POSE_SLEEP:
        anim = HUB_ANIM_FALL_ASLEEP;
        extra->flags |= MODEL_POSE_SET;
        extra->pose = pose;
        break;
    }
    extra->walkRequest = 0.0f;
    if (anim != -1 && extra->animIndex != anim) {
        SwitchAnimChannel(actor, anim);
        extra->pendingAnim = -1;
    }
}

/* Sets a hub character off running, with the run loop to follow. */
static inline void StartWalkPose(Actor *actor, ModelExtraData *extra) {
    SwitchAnimChannel(actor, HUB_ANIM_STAND_RUN);
    extra->pendingAnim = HUB_ANIM_RUN_LOOP;
    extra->flags &= ~(MODEL_STEP2_PLAYED | MODEL_STEP1_PLAYED | MODEL_MARKER1_DONE);
}

/**
 * @note Address: 0x80047FB8
 * @note Size: 0x31C
 *
 * The hub player's HUB_PLAYER_POSE_WALK: stands (HUB_ANIM_STAND) until
 * `walkRequest` turns positive, then walks (HUB_ANIM_STAND_RUN, then the
 * HUB_ANIM_RUN_LOOP) until it returns to zero, ending the walk with
 * HUB_ANIM_RUN_STOP (or HUB_ANIM_RUN_STOP_2). The walk plays footstep
 * sounds SFX_HUB_STEP_1 and SFX_HUB_STEP_2, flags 0x1000 and 0x2000 marking which step was
 * played.
 */
void UpdateHubCharacterWalkPose(Actor *actor, ModelExtraData *extra, f32 dt) {
    ModelExtraData *self = actor->extraData;
    s32 sfx = -1;

    switch (self->animIndex) {
    case HUB_ANIM_STAND:
        if (extra->walkRequest > 0.0f) {
            StartWalkPose(actor, extra);
        }
        break;
    case HUB_ANIM_RUN_LOOP:
        if (0.0f == extra->walkRequest) {
            extra->pendingAnim = HUB_ANIM_RUN_STOP;
        } else {
            extra->pendingAnim = HUB_ANIM_RUN_LOOP;
        }
        if (!(extra->flags & MODEL_STEP1_PLAYED)) {
            if (extra->animTime >= 0x74 && extra->animTime < 0x17F) {
                sfx = SFX_HUB_STEP_1;
                extra->flags = (extra->flags & ~MODEL_STEP2_PLAYED) | MODEL_STEP1_PLAYED;
            }
        } else if (!(extra->flags & MODEL_STEP2_PLAYED) && extra->animTime >= 0x17F) {
            sfx = SFX_HUB_STEP_2;
            extra->flags = (extra->flags & ~MODEL_STEP1_PLAYED) | MODEL_STEP2_PLAYED;
        }
        break;
    case HUB_ANIM_RUN_STOP:
    case HUB_ANIM_RUN_STOP_2:
        if (extra->pendingAnim == -1) {
            extra->pendingAnim = HUB_ANIM_STAND;
            extra->flags &= MODEL_STEP2_PLAYED | MODEL_STEP1_PLAYED;
        }
        if (!(extra->flags & MODEL_STEP1_PLAYED) && extra->animTime >= 0x42) {
            sfx = SFX_HUB_STEP_1;
            extra->flags |= MODEL_STEP1_PLAYED;
        }
        if (!(extra->flags & MODEL_STEP2_PLAYED) && extra->animTime >= 0xFA) {
            sfx = SFX_HUB_STEP_2;
            extra->flags |= MODEL_STEP2_PLAYED;
        }
        break;
    }
    AdvanceAnimTimerAndEvaluate(actor, dt);
    WalkAlongFacing(actor, extra);
    SetFaceFrame(extra, HUB_FACE_AWAKE);
    if (sfx >= 0) {
        PlaySfxAtPositionB(sfx, &actor->pos, 20.0f);
    }
}

/* The hub player's face for each animation: drowsy while falling asleep
 * or waking up, asleep while sleeping, and awake otherwise. */
static inline s32 PosedFaceFrame(s32 anim) {
    switch (anim) {
    case HUB_ANIM_FALL_ASLEEP:
        return HUB_FACE_DROWSY;
    case HUB_ANIM_SLEEP:
    case HUB_ANIM_SLEEP_2:
        return HUB_FACE_ASLEEP;
    case HUB_ANIM_WAKE_UP:
        return HUB_FACE_DROWSY;
    case HUB_ANIM_STAND:
    default:
        return HUB_FACE_AWAKE;
    }
}

/**
 * @note Address: 0x80047DA8
 * @note Size: 0x210
 *
 * Update for the world hub's player, posed by SetHubCharacterPose.
 * HUB_PLAYER_POSE_WALK walks (UpdateHubCharacterWalkPose).
 * HUB_PLAYER_POSE_SLEEP falls asleep, then loops HUB_ANIM_SLEEP_2, now and
 * then playing HUB_ANIM_SLEEP (followed by SFX_HUB_IDLE), until
 * SetHubCharacterPose queues HUB_ANIM_WAKE_UP; once
 * standing again it goes back to HUB_PLAYER_POSE_WALK. Each animation
 * shows its own face, and the root motion moves the character along its
 * facing direction.
 */
void UpdateHubPosedCharacter(Actor *actor, ModelExtraData *extra, f32 dt) {
    s32 frame;

    switch (extra->pose) {
    case HUB_PLAYER_POSE_WALK:
        UpdateHubCharacterWalkPose(actor, extra, dt);
        break;
    case HUB_PLAYER_POSE_SLEEP:
        if (extra->pendingAnim == -1) {
            switch (extra->animIndex) {
            case HUB_ANIM_FALL_ASLEEP:
                extra->pendingAnim = HUB_ANIM_SLEEP_2;
                break;
            case HUB_ANIM_SLEEP:
                PlaySfxAtPositionB(SFX_HUB_IDLE, &actor->pos, 20.0f);
                extra->pendingAnim = HUB_ANIM_SLEEP_2;
                break;
            case HUB_ANIM_SLEEP_2:
                if (AnimEndsThisFrame(extra, dt) && !(MTRandomSmall() & 0x180)) {
                    extra->pendingAnim = HUB_ANIM_SLEEP;
                }
                break;
            case HUB_ANIM_WAKE_UP:
                extra->flags |= MODEL_POSE_SET;
                extra->pendingAnim = HUB_ANIM_STAND;
                break;
            case HUB_ANIM_STAND:
                extra->pose = HUB_PLAYER_POSE_WALK;
                extra->animSpeed = 1.0f;
                break;
            }
        }
        frame = PosedFaceFrame(extra->animIndex);
        SetFaceFrame(extra, frame);
        AdvanceAnimTimerAndEvaluate(actor, dt);
        ScaleAddVec(&actor->pos, &actor->rot[2], extra->rootDelta.y, &actor->pos);
        break;
    }
}

/**
 * @note Address: 0x80047A30
 * @note Size: 0x378
 *
 * Walks after the world hub's first model (WorldHubState.models[0]):
 * stands (HUB_ANIM_STAND) until it is 1.5 away, then starts walking
 * (HUB_ANIM_STAND_RUN, then HUB_ANIM_RUN_LOOP at speed 1.25), and
 * stops (HUB_ANIM_RUN_STOP) once within 1.0. The walk plays footstep sounds SFX_FOLLOWER_STEP_1 and
 * SFX_FOLLOWER_STEP_2, flags 0x1000 and 0x2000 marking which step was played. The
 * character always turns to face the model.
 */
void FollowWorldHubLeader(Actor *actor, ModelExtraData *extra, f32 dt) {
    Vec toLeader;
    Actor *leader = g_selectScreenState.worldHub->models[0];
    ModelExtraData *self = actor->extraData;
    s32 sfx = -1;

    switch (self->animIndex) {
    case HUB_ANIM_STAND:
        if (SquareDistXZ(&actor->pos, &leader->pos) >= 2.25f) {
            StartWalkPose(actor, extra);
            extra->animSpeed = 1.25f;
        }
        break;
    case HUB_ANIM_RUN_LOOP:
        if (SquareDistXZ(&actor->pos, &leader->pos) >= 1.0f) {
            extra->flags &= ~MODEL_MARKER1_DONE;
        } else {
            extra->pendingAnim = HUB_ANIM_RUN_STOP;
            extra->flags |= MODEL_MARKER1_DONE;
        }
        if (!(extra->flags & MODEL_STEP1_PLAYED)) {
            if (extra->animTime >= 0x74) {
                sfx = SFX_FOLLOWER_STEP_1;
                extra->flags = (extra->flags & ~MODEL_STEP2_PLAYED) | 0x1000;
            }
        } else if (!(extra->flags & MODEL_STEP2_PLAYED) && extra->animTime >= 0x13C) {
            sfx = SFX_FOLLOWER_STEP_2;
            extra->flags = (extra->flags & ~MODEL_STEP1_PLAYED) | 0x2000;
        }
        break;
    case HUB_ANIM_RUN_STOP:
        extra->animSpeed = 1.0f;
        extra->pendingAnim = HUB_ANIM_STAND;
        if (extra->animTime == 0x84) {
            sfx = SFX_FOLLOWER_STEP_1;
        } else if (extra->animTime == 0xA5) {
            sfx = SFX_FOLLOWER_STEP_2;
        }
        break;
    }
    AdvanceAnimTimerAndEvaluate(actor, dt);
    WalkAlongFacing(actor, extra);
    SubVecXZ(&toLeader, &leader->pos, &actor->pos);
    NormalizeVec3Into(&actor->rot[2], &toLeader);
    CrossVec(&actor->rot[1], &actor->rot[2], &actor->rot[0]);
    if (sfx >= 0) {
        PlaySfxAtPositionB(sfx, &actor->pos, 20.0f);
    }
}

/**
 * @note Address: 0x80047A00
 * @note Size: 0x30
 *
 * Update for the hub character that follows the world hub's first
 * model: in pose 0 it walks after it (FollowWorldHubLeader).
 */
void UpdateHubFollower(Actor *actor, ModelExtraData *extra, f32 dt) {
    switch (extra->pose) {
    case 0:
        FollowWorldHubLeader(actor, extra, dt);
        break;
    }
}

/**
 * @note Address: 0x800478EC
 * @note Size: 0x114
 *
 * Sets `actor`'s pose, queueing the animation it starts with (and, for
 * the idle variations, a random loop count); poses 10 and 11 switch
 * animation at once and hold it.
 */
void SetActorPose(Actor *actor, s32 pose) {
    s32 anim = -1;
    ModelExtraData *extra = actor->extraData;

    extra->pose = pose;
    extra->flags |= MODEL_POSE_SET;
    switch (pose) {
    case 0:
        extra->pendingAnim = HUB_SLUGGY_ANIM_STAND;
        break;
    case 6:
        extra->pendingAnim = HUB_SLUGGY_ANIM_UP_DOWN;
        extra->poseRepeats = (MTRandomSmall() & 7) + 4;
        break;
    case 7:
        extra->pendingAnim = HUB_SLUGGY_ANIM_FINGERNAILS;
        break;
    case 8:
        extra->pendingAnim = HUB_SLUGGY_ANIM_BORED_IN;
        extra->poseRepeats = (MTRandomSmall() & 0xF) + 4;
        break;
    case 9:
        extra->pendingAnim = HUB_SLUGGY_ANIM_ANNOYED_IN;
        extra->poseRepeats = (MTRandomSmall() & 0xF) + 4;
        break;
    case 10:
        anim = HUB_SLUGGY_ANIM_DODGE;
        extra->flags |= MODEL_ANIM_HOLD;
        break;
    case 11:
        anim = HUB_SLUGGY_ANIM_DODGE_RETURN;
        extra->flags |= MODEL_ANIM_HOLD;
        break;
    }
    if (anim != -1) {
        SwitchAnimChannel(actor, anim);
    }
}

/**
 * @note Address: 0x80047750
 * @note Size: 0x19C
 *
 * Idle poses 6-9: Sluggy's idle variations. Up-down loops `poseRepeats`
 * times; fingernails plays once; bored and annoyed each play their start, loop
 * `poseRepeats` times and end. Then the slot returns to the plain idle
 * loop (HUB_SLUGGY_ANIM_STAND, pose 0).
 */
void UpdatePoseIdleLoops(Actor *actor, ModelExtraData *extra, f32 dt) {
    if (extra->pendingAnim == -1) {
        switch (extra->animIndex) {
        case HUB_SLUGGY_ANIM_UP_DOWN:
            if (AnimEndsThisFrame(extra, dt)) {
                extra->poseRepeats--;
                if (extra->poseRepeats == 0) {
                    extra->pendingAnim = HUB_SLUGGY_ANIM_STAND;
                }
            }
            break;
        case HUB_SLUGGY_ANIM_FINGERNAILS:
            extra->pendingAnim = HUB_SLUGGY_ANIM_STAND;
            break;
        case HUB_SLUGGY_ANIM_BORED_IN:
            extra->pendingAnim = HUB_SLUGGY_ANIM_BORED;
            break;
        case HUB_SLUGGY_ANIM_BORED:
            if (AnimEndsThisFrame(extra, dt)) {
                extra->poseRepeats--;
                if (extra->poseRepeats == 0) {
                    extra->pendingAnim = HUB_SLUGGY_ANIM_BORED_OUT;
                }
            }
            break;
        case HUB_SLUGGY_ANIM_BORED_OUT:
            extra->pendingAnim = HUB_SLUGGY_ANIM_STAND;
            break;
        case HUB_SLUGGY_ANIM_ANNOYED_IN:
            extra->pendingAnim = HUB_SLUGGY_ANIM_ANNOYED;
            break;
        case HUB_SLUGGY_ANIM_ANNOYED:
            if (AnimEndsThisFrame(extra, dt)) {
                extra->poseRepeats--;
                if (extra->poseRepeats == 0) {
                    extra->pendingAnim = HUB_SLUGGY_ANIM_ANNOYED_OUT;
                }
            }
            break;
        case HUB_SLUGGY_ANIM_ANNOYED_OUT:
            extra->pendingAnim = HUB_SLUGGY_ANIM_STAND;
            break;
        case HUB_SLUGGY_ANIM_STAND:
            extra->flags |= MODEL_POSE_SET;
            extra->pose = 0;
            break;
        }
    }
    AdvanceAnimTimerAndEvaluate(actor, dt);
}

/**
 * @note Address: 0x8004769C
 * @note Size: 0xB4
 *
 * Advances a posed render slot one frame.
 */
void UpdatePosedActor(Actor *actor, ModelExtraData *extra, f32 dt) {
    switch (extra->pose) {
    case 0:
        AdvanceAnimTimerAndEvaluate(actor, dt);
        break;
    case 6:
    case 7:
    case 8:
    case 9:
        UpdatePoseIdleLoops(actor, extra, dt);
        break;
    case 10:
        AdvanceAnimTimerAndEvaluate(actor, dt);
        break;
    case 11:
        AdvanceAnimTimerAndEvaluate(actor, dt);
        if (extra->flags & MODEL_ANIM_DONE) {
            ModelExtraData *slot;

            extra->flags &= ~(MODEL_ANIM_DONE | MODEL_ANIM_HOLD);
            slot = actor->extraData;
            slot->pose = 0;
            slot->flags |= MODEL_POSE_SET;
            slot->pendingAnim = 0;
        }
        break;
    }
}
