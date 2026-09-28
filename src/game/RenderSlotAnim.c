#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/AnimSkeleton.h"
#include "game/CollisionNode.h"
#include "game/PsVec.h"
#include "game/RenderSlotAnim.h"
#include "game/RenderSlotExtraData.h"

extern const f32 lbl_8029FD74; /* 1000.0f: animation time is in milliseconds */

/* Deferred code generation emits this file's functions in reverse
 * definition order (SwitchAnimChannel is inlined into both callers and
 * emitted last), so they are defined here in reverse address order. */
#pragma defer_codegen on
#pragma inline_depth(5)

/**
 * @note Address: 0x8012C2B0
 * @note Size: 0xE0
 *
 * Starts animation `animIndex` on a render slot from time 0: picks the
 * skeleton (bit 0x8000 selects the model's second one), reads the
 * animation's length, poses the skeleton and records the root position.
 */
void SwitchAnimChannel(Actor *actor, s32 animIndex) {
    RenderSlotExtraData *slot = actor->extraData;

    slot->animIndex = animIndex;
    slot->animTime = 0;
    slot->flags &= ~RENDER_SLOT_ANIM_DONE;
    if (animIndex < 0x8000) {
        slot->skeleton = &slot->link->skeletons[0];
    } else {
        slot->skeleton = &slot->link->skeletons[1];
    }
    slot->animDuration = GetAnimChannelDuration(slot->skeleton, animIndex & 0x7FFF);
    slot->skeleton->cachedTime = -1;
    EvaluateAnimChannel(slot->skeleton, slot->animIndex & 0x7FFF, slot->animTime);

    if (slot->skeleton->rootCount > 0) {
        slot->rootPos = *(Vec *) slot->skeleton->root->mtx[3];
        slot->prevRootPos = slot->rootPos;
    }
}

/**
 * @note Address: 0x8012C180
 * @note Size: 0x130
 *
 * SwitchAnimChannel, then jumps to `time` and poses the skeleton there.
 */
void SeekAnimChannel(Actor *actor, s32 animIndex, u32 time) {
    RenderSlotExtraData *slot = actor->extraData;

    SwitchAnimChannel(actor, animIndex);
    slot->animTime = time;
    slot->skeleton->cachedTime = -1;
    EvaluateAnimChannel(slot->skeleton, slot->animIndex & 0x7FFF, slot->animTime);
    slot->rootPos = *(Vec *) slot->skeleton->root->mtx[3];
}

/**
 * @note Address: 0x8012BF64
 * @note Size: 0x21C
 *
 * Advances a render slot's animation by `delta` at its speed. At the end
 * it holds (RENDER_SLOT_ANIM_HOLD), starts the pending animation, or loops
 * from the start. Then it poses the skeleton and stores how far the root
 * moved this frame in rootDelta, scaled by the node's scale if it has one.
 */
void AdvanceAnimTimerAndEvaluate(Actor *actor, f32 delta) {
    RenderSlotExtraData *slot = actor->extraData;
    AnimSkeleton *skeleton = slot->skeleton;
    Vec *root;
    s32 pending;

    slot->animTime += (s32) (lbl_8029FD74 * (slot->animSpeed * delta));
    if (slot->animTime > (u32) slot->animDuration) {
        if (slot->flags & RENDER_SLOT_ANIM_HOLD) {
            slot->animTime = slot->animDuration;
            slot->flags |= RENDER_SLOT_ANIM_DONE;
        } else if ((pending = slot->pendingAnim) >= 0) {
            SwitchAnimChannel(actor, pending);
            slot->pendingAnim = -1;
            skeleton = slot->skeleton;
        } else {
            slot->animTime -= slot->animDuration;
            slot->rootPos = *CacheAnimChannelOrigin(skeleton, slot->animIndex & 0x7FFF);
        }
    }

    EvaluateAnimChannel(skeleton, slot->animIndex & 0x7FFF, slot->animTime);
    root = (Vec *) skeleton->root->mtx[3];
    SubVec(&slot->rootDelta, root, &slot->rootPos);
    slot->rootPos = *root;
    if (actor->flags & COLLISION_NODE_FLAG_SCALED) {
        MulVec(&slot->rootDelta, &actor->scale, &slot->rootDelta);
    }
}
