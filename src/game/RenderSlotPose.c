#include <dolphin/types.h>

#include "game/Actor.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/ShapeSkinning.h"
#include "game/RenderSlotExtraData.h"
#include "game/RenderSlotPose.h"
#include "game/fabsf.h"
#include "game/PsVec.h"
#include "game/GroundProbe.h"
#include "game/GroundHeightProbes.h"
#include "game/SelectScreenState.h"
#include "game/Vec3Math.h"
#include "game/SfxEmitters.h"
#include "game/InitDrawItemRecord.h"
#include "game/RenderPipelineState.h"
#include "game/SweepCollision.h"
#include "dolphin/mtx.h"
#include "game/DrawItemList.h"
#include "game/ParseResourceBlobAndComputeBounds.h"
#include "game/ShapeRecord.h"
#include "game/WorldHubState.h"
#include "game/DistSqXZ.h"
#include "game/SfxIds.h"

/*
 * Posed render slots: a hub character's current pose picks its animation.
 * Pose 0 is the plain idle loop, 6-9 play an idle variation a random
 * number of loops before returning to it, 10 and 11 hold a one-shot
 * animation (11 then drops back to pose 0).
 */

/* Whether the current animation reaches its end this frame. */
static inline BOOL AnimEndsThisFrame(RenderSlotExtraData *extra, f32 dt) {
    return (extra->animTime + (s32) (1000.0f * (extra->animSpeed * dt))) > extra->animDuration;
}

/* Moves a walking hub character along its facing direction by this
 * frame's root motion, pushed out of the other hub models and the
 * collision, then settles it on the ground. The ground height picked
 * here is then overwritten by the probe position, so only the
 * collision-resolved height sticks. */
static inline void WalkAlongFacing(Actor *actor, RenderSlotExtraData *extra) {
    if (fabsf(extra->rootDelta.y) > 1e-7f) {
        GroundProbe probe;
        WorldHubState *hub;

        ScaleAddVec(&probe.pos, &actor->rot[2], extra->rootDelta.y, &actor->pos);
        hub = g_selectScreenState.courseSelect;
        /* FindSurfacesAboveAndBelow never reads `node`. */
        probe.node = (Actor *) actor;
        ResolveCircleOverlapXZ(hub->modelCount, hub->models, extra->modelScale, extra->height, actor,
                               &probe.pos);
        ResolveActorSweepCollision(actor, &probe.pos, 0, extra->modelScale, extra->height);
        switch (FindSurfacesAboveAndBelow(&probe) & 3) {
        case 0:
            break;
        case 1:
            actor->pos.y = probe.floorY;
            break;
        case 2:
            actor->pos.y = probe.ceilY;
            break;
        case 3:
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
static inline void SetFaceFrame(RenderSlotExtraData *extra, s32 frame) {
    ParsedBlobHeader *link = extra->link;
    DrawItemList *face = GetTextureCacheSlot(g_renderState.texBindingCache, link->recordTable[5]->firstPrimitive.textureId);

    face->items->texIndex = frame + link->firstTexIndex;
}

/**
 * @note Address: 0x800482D4
 * @note Size: 0xB8
 * @note Match: 100%
 *
 * Sets UpdateHubPosedCharacter's character's pose. Pose 1 starts animation 5. Pose 0
 * starts the idle animation 0, or, from pose 1, queues its closing
 * animation 8 unless 0 or 8 is already playing. Either way the walk
 * request is cleared, and an animation already playing isn't restarted.
 */
void SetHubCharacterPose(Actor *actor, s32 pose) {
    s32 anim = -1;
    RenderSlotExtraData *extra = actor->extraData;

    switch (pose) {
    case 0:
        if (extra->pose == 1) {
            s32 current = extra->animIndex;

            if (current != 8 && current != 0) {
                extra->pendingAnim = 8;
            }
        } else {
            anim = 0;
        }
        break;
    case 1:
        anim = 5;
        extra->flags |= RENDER_SLOT_POSE_SET;
        extra->pose = pose;
        break;
    }
    extra->walkRequest = 0.0f;
    if (anim != -1 && extra->animIndex != anim) {
        SwitchAnimChannel(actor, anim);
        extra->pendingAnim = -1;
    }
}

/* Puts the model on its walk channel (1) with the next anim pending. */
static inline void StartWalkPose(Actor *actor, RenderSlotExtraData *extra) {
    SwitchAnimChannel(actor, 1);
    extra->pendingAnim = 2;
    extra->flags &= ~(RENDER_SLOT_STEP2_PLAYED | RENDER_SLOT_STEP1_PLAYED | RENDER_SLOT_MARKER1_DONE);
}

/**
 * @note Address: 0x80047FB8
 * @note Size: 0x31C
 * @note Match: 100%
 *
 * Pose 0 of UpdateHubPosedCharacter's character: idle (animation 0) until
 * `walkRequest` turns positive, then walks (1, then the loop 2) until it
 * returns to zero, ending the walk with 3 or 4. The walk plays footstep
 * sounds SFX_HUB_STEP_1 and SFX_HUB_STEP_2, flags 0x1000 and 0x2000 marking which step was
 * played.
 */
void UpdateHubCharacterWalkPose(Actor *actor, RenderSlotExtraData *extra, f32 dt) {
    RenderSlotExtraData *self = actor->extraData;
    s32 sfx = -1;

    switch (self->animIndex) {
    case 0:
        if (extra->walkRequest > 0.0f) {
            StartWalkPose(actor, extra);
        }
        break;
    case 2:
        if (0.0f == extra->walkRequest) {
            extra->pendingAnim = 3;
        } else {
            extra->pendingAnim = 2;
        }
        if (!(extra->flags & RENDER_SLOT_STEP1_PLAYED)) {
            if (extra->animTime >= 0x74 && extra->animTime < 0x17F) {
                sfx = SFX_HUB_STEP_1;
                extra->flags = (extra->flags & ~RENDER_SLOT_STEP2_PLAYED) | RENDER_SLOT_STEP1_PLAYED;
            }
        } else if (!(extra->flags & RENDER_SLOT_STEP2_PLAYED) && extra->animTime >= 0x17F) {
            sfx = SFX_HUB_STEP_2;
            extra->flags = (extra->flags & ~RENDER_SLOT_STEP1_PLAYED) | RENDER_SLOT_STEP2_PLAYED;
        }
        break;
    case 3:
    case 4:
        if (extra->pendingAnim == -1) {
            extra->pendingAnim = 0;
            extra->flags &= RENDER_SLOT_STEP2_PLAYED | RENDER_SLOT_STEP1_PLAYED;
        }
        if (!(extra->flags & RENDER_SLOT_STEP1_PLAYED) && extra->animTime >= 0x42) {
            sfx = SFX_HUB_STEP_1;
            extra->flags |= RENDER_SLOT_STEP1_PLAYED;
        }
        if (!(extra->flags & RENDER_SLOT_STEP2_PLAYED) && extra->animTime >= 0xFA) {
            sfx = SFX_HUB_STEP_2;
            extra->flags |= RENDER_SLOT_STEP2_PLAYED;
        }
        break;
    }
    AdvanceAnimTimerAndEvaluate(actor, dt);
    WalkAlongFacing(actor, extra);
    SetFaceFrame(extra, 1);
    if (sfx >= 0) {
        PlaySfxAtPositionB(sfx, &actor->pos, 20.0f);
    }
}

/**
 * @note Address: 0x80047DA8
 * @note Size: 0x210
 * @note Match: 100%
 *
 * Update for the hub character posed by SetHubCharacterPose. Pose 0 walks
 * (UpdateHubCharacterWalkPose). Pose 1 plays animation 5, then loops 7, now and then
 * breaking into 6 (with SFX_HUB_IDLE), until SetHubCharacterPose queues 8 to end
 * it; animation 0 then returns it to pose 0. Each animation shows its
 * own face texture, and the root motion moves the character along its
 * facing direction.
 */
void UpdateHubPosedCharacter(Actor *actor, RenderSlotExtraData *extra, f32 dt) {
    s32 frame;

    switch (extra->pose) {
    case 0:
        UpdateHubCharacterWalkPose(actor, extra, dt);
        break;
    case 1:
        if (extra->pendingAnim == -1) {
            switch (extra->animIndex) {
            case 5:
                extra->pendingAnim = 7;
                break;
            case 6:
                PlaySfxAtPositionB(SFX_HUB_IDLE, &actor->pos, 20.0f);
                extra->pendingAnim = 7;
                break;
            case 7:
                if (AnimEndsThisFrame(extra, dt) && !(MTRandomSmall() & 0x180)) {
                    extra->pendingAnim = 6;
                }
                break;
            case 8:
                extra->flags |= RENDER_SLOT_POSE_SET;
                extra->pendingAnim = 0;
                break;
            case 0:
                extra->pose = 0;
                extra->animSpeed = 1.0f;
                break;
            }
        }
        switch (extra->animIndex) {
        case 5:
            frame = 9;
            break;
        case 6:
        case 7:
            frame = 11;
            break;
        case 8:
            frame = 9;
            break;
        case 0:
        default:
            frame = 1;
            break;
        }
        /* Inline copy of SetFaceFrame: calling it changes this function's code. */
        {
            ParsedBlobHeader *link = extra->link;
            DrawItemList *face = GetTextureCacheSlot(g_renderState.texBindingCache, link->recordTable[5]->firstPrimitive.textureId);

            face->items->texIndex = frame + link->firstTexIndex;
        }
        AdvanceAnimTimerAndEvaluate(actor, dt);
        ScaleAddVec(&actor->pos, &actor->rot[2], extra->rootDelta.y, &actor->pos);
        break;
    }
}

/**
 * @note Address: 0x80047A30
 * @note Size: 0x378
 * @note Match: 100%
 *
 * Walks after the course select's first model (WorldHubState.models[0]):
 * idle (animation 0) until it is 1.5 away, then starts walking
 * (animation 1, then the walk loop 2 at speed 1.25), and ends the walk
 * (animation 3) once within 1.0. The walk plays footstep sounds SFX_FOLLOWER_STEP_1 and
 * SFX_FOLLOWER_STEP_2, flags 0x1000 and 0x2000 marking which step was played. The
 * character always turns to face the model.
 */
void FollowCourseSelectModel(Actor *actor, RenderSlotExtraData *extra, f32 dt) {
    Vec toLeader;
    Actor *leader = g_selectScreenState.courseSelect->models[0];
    RenderSlotExtraData *self = actor->extraData;
    s32 sfx = -1;

    switch (self->animIndex) {
    case 0:
        if (DistSqXZ(&actor->pos, &leader->pos) >= 2.25f) {
            StartWalkPose(actor, extra);
            extra->animSpeed = 1.25f;
        }
        break;
    case 2:
        if (DistSqXZ(&actor->pos, &leader->pos) >= 1.0f) {
            extra->flags &= ~RENDER_SLOT_MARKER1_DONE;
        } else {
            extra->pendingAnim = 3;
            extra->flags |= RENDER_SLOT_MARKER1_DONE;
        }
        if (!(extra->flags & RENDER_SLOT_STEP1_PLAYED)) {
            if (extra->animTime >= 0x74) {
                sfx = SFX_FOLLOWER_STEP_1;
                extra->flags = (extra->flags & ~RENDER_SLOT_STEP2_PLAYED) | 0x1000;
            }
        } else if (!(extra->flags & RENDER_SLOT_STEP2_PLAYED) && extra->animTime >= 0x13C) {
            sfx = SFX_FOLLOWER_STEP_2;
            extra->flags = (extra->flags & ~RENDER_SLOT_STEP1_PLAYED) | 0x2000;
        }
        break;
    case 3:
        extra->animSpeed = 1.0f;
        extra->pendingAnim = 0;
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
 * @note Match: 100%
 *
 * Update for the hub character that follows the course select's first
 * model: in pose 0 it walks after it (FollowCourseSelectModel).
 */
void UpdateHubFollower(Actor *actor, RenderSlotExtraData *extra, f32 dt) {
    switch (extra->pose) {
    case 0:
        FollowCourseSelectModel(actor, extra, dt);
        break;
    }
}

/**
 * @note Address: 0x800478EC
 * @note Size: 0x114
 * @note Match: 100%
 *
 * Sets `actor`'s pose, queueing the animation it starts with (and, for
 * the idle variations, a random loop count); poses 10 and 11 switch
 * animation at once and hold it.
 */
void SetActorPose(Actor *actor, s32 pose) {
    s32 anim = -1;
    RenderSlotExtraData *extra = actor->extraData;

    extra->pose = pose;
    extra->flags |= RENDER_SLOT_POSE_SET;
    switch (pose) {
    case 0:
        extra->pendingAnim = 0;
        break;
    case 6:
        extra->pendingAnim = 8;
        extra->poseRepeats = (MTRandomSmall() & 7) + 4;
        break;
    case 7:
        extra->pendingAnim = 9;
        break;
    case 8:
        extra->pendingAnim = 10;
        extra->poseRepeats = (MTRandomSmall() & 0xF) + 4;
        break;
    case 9:
        extra->pendingAnim = 13;
        extra->poseRepeats = (MTRandomSmall() & 0xF) + 4;
        break;
    case 10:
        anim = 0x10;
        extra->flags |= RENDER_SLOT_ANIM_HOLD;
        break;
    case 11:
        anim = 0x11;
        extra->flags |= RENDER_SLOT_ANIM_HOLD;
        break;
    }
    if (anim != -1) {
        SwitchAnimChannel(actor, anim);
    }
}

/**
 * @note Address: 0x80047750
 * @note Size: 0x19C
 * @note Match: 100%
 *
 * Idle poses 6-9: each idle variation (animations 8-15) runs its
 * start, loops `poseRepeats` times and ends, then the slot returns to the
 * plain idle loop (animation 0, pose 0).
 */
void UpdatePoseIdleLoops(Actor *actor, RenderSlotExtraData *extra, f32 dt) {
    if (extra->pendingAnim == -1) {
        switch (extra->animIndex) {
        case 8:
            if (AnimEndsThisFrame(extra, dt)) {
                extra->poseRepeats--;
                if (extra->poseRepeats == 0) {
                    extra->pendingAnim = 0;
                }
            }
            break;
        case 9:
            extra->pendingAnim = 0;
            break;
        case 10:
            extra->pendingAnim = 11;
            break;
        case 11:
            if (AnimEndsThisFrame(extra, dt)) {
                extra->poseRepeats--;
                if (extra->poseRepeats == 0) {
                    extra->pendingAnim = 12;
                }
            }
            break;
        case 12:
            extra->pendingAnim = 0;
            break;
        case 13:
            extra->pendingAnim = 14;
            break;
        case 14:
            if (AnimEndsThisFrame(extra, dt)) {
                extra->poseRepeats--;
                if (extra->poseRepeats == 0) {
                    extra->pendingAnim = 15;
                }
            }
            break;
        case 15:
            extra->pendingAnim = 0;
            break;
        case 0:
            extra->flags |= RENDER_SLOT_POSE_SET;
            extra->pose = 0;
            break;
        }
    }
    AdvanceAnimTimerAndEvaluate(actor, dt);
}

/**
 * @note Address: 0x8004769C
 * @note Size: 0xB4
 * @note Match: 100%
 *
 * Advances a posed render slot one frame.
 */
void UpdatePosedActor(Actor *actor, RenderSlotExtraData *extra, f32 dt) {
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
        if (extra->flags & RENDER_SLOT_ANIM_DONE) {
            RenderSlotExtraData *slot;

            extra->flags &= ~(RENDER_SLOT_ANIM_DONE | RENDER_SLOT_ANIM_HOLD);
            slot = actor->extraData;
            slot->pose = 0;
            slot->flags |= RENDER_SLOT_POSE_SET;
            slot->pendingAnim = 0;
        }
        break;
    }
}
