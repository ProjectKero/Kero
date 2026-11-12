#include <dolphin/types.h>
#include <string.h>
#include "game/ActorTreeOps.h"
#include "game/Actor.h"
#include "game/AnimationNodeState.h"
#include <stddef.h>
#include "game/PsVec.h"
#include "game/ReleasePoolNodeTree.h"
#include "game/Scene.h"
#include "game/FollowAnimation.h"

/**
 * @note Address: 0x8008787C
 * @note Size: 0x94
 *
 * Allocates a follow motion (an ANIMATION_KIND_FOLLOW animation node) under
 * `parent` that places its target at the parent's position plus (x, y, z).
 * Callers hang particle emitters and markers off it. Its script op is
 * OpSpawnFollowAnimation.
 */
Actor *SpawnFollowAnimation(Actor *parent, f32 x, f32 y, f32 z) {
    Actor *obj = AllocActor(ACTOR_TYPE_ANIMATION, parent, -1);
    AnimationNodeState *sub = obj->extraData;
    AnimationFollow *extra = &sub->u.follow;

    sub->kind = ANIMATION_KIND_FOLLOW;
    memset(extra, 0, sizeof(*extra));
    extra->offset.x = x;
    extra->offset.y = y;
    extra->offset.z = z;

    return obj;
}

/**
 * @note Address: 0x8008786C
 * @note Size: 0x14
 *
 * Sets the follow animation's status to FOLLOW_STATUS_WAIT_FINISH.
 * Called by the script native OpSetFollowAnimationWaiting.
 */
void SetFollowAnimationWaiting(void *actor) {
    AnimationNodeState *extraData = ((Actor *) actor)->extraData;
    extraData->u.follow.status = FOLLOW_STATUS_WAIT_FINISH;
}

/**
 * @note Address: 0x80087868
 * @note Size: 0x4
 *
 * Does nothing; `arg` is unused. Called by OpApplyActorInitValue35.
 */
void ApplyActorInitValue35(s32 arg) {
}

/**
 * @note Address: 0x80087844
 * @note Size: 0x24
 *
 * Starts the follow animation's limit timer: FOLLOW_STATUS_TIMER_THEN_WAIT,
 * elapsed 0.0f, limit
 * `value`, and the `onLimit`/`canFinish` hooks. Called from
 * OpStartFollowLimitTimer as StartFollowLimitTimer(list[-2], *(f32*)&list[-1], 0, 0).
 */
void StartFollowLimitTimer(Actor *ctx, f32 value, FollowHook onLimit, FollowHook canFinish) {
    AnimationNodeState *sub = ctx->extraData;

    sub->u.follow.status = FOLLOW_STATUS_TIMER_THEN_WAIT;
    sub->u.follow.elapsed = 0.0f;
    sub->u.follow.limit = value;
    sub->u.follow.onLimit = onLimit;
    sub->u.follow.canFinish = canFinish;
}

/**
 * @note Address: 0x800876C4
 * @note Size: 0x180
 *
 * The ANIMATION_KIND_FOLLOW case of UpdateAnimationNode: puts the node at its
 * parent's position plus the state's offset (or at the offset alone with no
 * parent), then acts on the status: FOLLOW_STATUS_WAIT_FINISH asks
 * `canFinish` (finishing at once with none) and releases the node's tree when
 * it agrees; FOLLOW_STATUS_TIMER and _TIMER_THEN_WAIT count `elapsed` up to
 * `limit`, then call `onLimit` and go IDLE (TIMER) or WAIT_FINISH
 * (TIMER_THEN_WAIT).
 */
void UpdateFollowAnimation(Actor *node, AnimationNodeState *state, f32 dt) {
    AnimationFollow *follow = &state->u.follow;

    if (node->parent != NULL) {
        AddVec(&node->pos, &node->parent->pos, &follow->offset);
    } else {
        node->pos.x = follow->offset.x;
        node->pos.y = follow->offset.y;
        node->pos.z = follow->offset.z;
    }

    switch (follow->status) {
    case FOLLOW_STATUS_IDLE:
        break;
    case FOLLOW_STATUS_WAIT_FINISH: {
        s32 finished;

        if (follow->canFinish != NULL) {
            finished = follow->canFinish(node, follow);
        } else {
            finished = 1;
        }
        if (finished != 0) {
            follow->status = FOLLOW_STATUS_IDLE;
            ReleasePoolNodeTree(g_scene->actorPool, node);
            return;
        }
        break;
    }
    case FOLLOW_STATUS_TIMER:
        follow->elapsed += dt;
        if (follow->elapsed >= follow->limit) {
            if (follow->onLimit != NULL) {
                follow->onLimit(node, follow);
            }
            follow->status = FOLLOW_STATUS_IDLE;
            return;
        }
        break;
    case FOLLOW_STATUS_TIMER_THEN_WAIT:
        follow->elapsed += dt;
        if (follow->elapsed >= follow->limit) {
            if (follow->onLimit != NULL) {
                follow->onLimit(node, follow);
            }
            ((AnimationNodeState *) node->extraData)->u.follow.status = FOLLOW_STATUS_WAIT_FINISH;
        }
        break;
    }
}
