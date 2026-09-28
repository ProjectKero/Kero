#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/MTRandom.h"
#include "game/RenderSlotAnim.h"
#include "game/RenderSlotExtraData.h"
#include "game/RenderSlotPose.h"

/* 1000.0f: animation times are in milliseconds. The rest of this TU
 * (fn_80047A00 onward) uses it too; it becomes a literal once that lands
 * and the TU can own its .sdata2. */
extern const f32 kAnimMsPerSecond;

/*
 * Posed render slots: a hub character's current pose picks its animation.
 * Pose 0 is the plain idle loop, 6-9 play an idle variation a random
 * number of loops before returning to it, 10 and 11 hold a one-shot
 * animation (11 then drops back to pose 0).
 */

/* Whether the current animation reaches its end this frame. */
static inline BOOL AnimEndsThisFrame(RenderSlotExtraData *extra, f32 dt) {
    return (u32) (extra->animTime + (s32) (kAnimMsPerSecond * (extra->animSpeed * dt))) > (u32) extra->animDuration;
}

/**
 * @note Address: 0x8004769C
 * @note Size: 0xB4
 *
 * Advances a posed render slot one frame.
 */
void UpdatePosedRenderSlot(Actor *actor, RenderSlotExtraData *extra, f32 dt) {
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

/**
 * @note Address: 0x80047750
 * @note Size: 0x19C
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
 * @note Address: 0x800478EC
 * @note Size: 0x114
 *
 * Sets `actor`'s pose, queueing the animation it starts with (and, for
 * the idle variations, a random loop count); poses 10 and 11 switch
 * animation at once and hold it.
 */
void SetRenderSlotPose(Actor *actor, s32 pose) {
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
