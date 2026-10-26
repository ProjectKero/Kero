#include <dolphin/types.h>

#include "game/StartFollowLimitTimer.h"
#include "game/AnimationNodeState.h"
#include "game/Actor.h"

/**
 * @note Address: 0x8008786C
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Sets the follow animation's status (extra data +0x10) to 1, waiting.
 * Called by the script native OpSetFollowAnimationWaiting.
 */
void SetFollowAnimationWaiting(void *actor) {
    AnimationNodeState *extraData = ((Actor *) actor)->extraData;
    extraData->u.follow.status = 1;
}

/**
 * @note Address: 0x80087868
 * @note Size: 0x4
 * @note Match: 100%
 *
 * Does nothing; `arg` is unused. Called by OpApplyActorInitValue35.
 */
void ApplyActorInitValue35(s32 arg) {
}

/**
 * @note Address: 0x80087844
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Starts the follow animation's limit timer: status 3, elapsed 0.0f, limit
 * `value`, and the `onStart`/`isClear` hooks. Called from
 * ForwardIntFloatWithZeros1's OpStartFollowLimitTimer (part of
 * g_keroNatives) as StartFollowLimitTimer(list[-2], *(f32*)&list[-1], 0, 0).
 */
void StartFollowLimitTimer(Actor *ctx, f32 value, SubStateHook onStart, SubStateHook isClear) {
    AnimationNodeState *sub = ctx->extraData;

    sub->u.follow.status = 3;
    sub->u.follow.elapsed = 0.0f;
    sub->u.follow.limit = value;
    *(SubStateHook *) &sub->u.follow.onLimit = onStart;
    *(SubStateHook *) &sub->u.follow.canFinish = isClear;
}
