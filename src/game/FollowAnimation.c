#include <dolphin/types.h>
#include <string.h>
#include "game/ActorTreeOps.h"
#include "game/Actor.h"
#include "game/AnimationNodeState.h"
#include <stddef.h>
#include "game/PsVec.h"
#include "game/FindChildActorByType.h"
#include "game/Scene.h"
#include "game/FollowAnimation.h"

/**
 * @note Address: 0x8008787C
 * @note Size: 0x94
 * @note Match: 100%
 *
 * Allocates a follow motion (animation node, kind 0x1D) under `parent` that places
 * its target at the parent's position plus (x, y, z). Callers hang particle
 * emitters and markers off it. Its script op is OpSpawnFollowAnimation.
 */
Actor *SpawnFollowAnimation(Actor *parent, f32 x, f32 y, f32 z) {
    Actor *obj = AllocActor(ACTOR_TYPE_ANIMATION, parent, -1);
    AnimationNodeState *sub = obj->extraData;
    AnimationFollow *extra = &sub->u.follow;

    sub->kind = ANIMATION_KIND_FOLLOW;
    memset(extra, 0, 0x24);
    extra->offset.x = x;
    extra->offset.y = y;
    extra->offset.z = z;

    return obj;
}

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
 * OpStartFollowLimitTimer as StartFollowLimitTimer(list[-2], *(f32*)&list[-1], 0, 0).
 */
void StartFollowLimitTimer(Actor *ctx, f32 value, SubStateHook onStart, SubStateHook isClear) {
    AnimationNodeState *sub = ctx->extraData;

    sub->u.follow.status = 3;
    sub->u.follow.elapsed = 0.0f;
    sub->u.follow.limit = value;
    *(SubStateHook *) &sub->u.follow.onLimit = onStart;
    *(SubStateHook *) &sub->u.follow.canFinish = isClear;
}

/**
 * @note Address: 0x800876C4
 * @note Size: 0x180
 * @note Match: 100%
 *
 * Kind 29 of UpdateAnimationNode: puts the node at its parent's position plus
 * the state's offset (or at the offset alone with no parent), then acts on
 * the status: status 1 asks `canFinish` (finishing at once with none) and
 * releases the node's tree when it agrees; statuses 2 and 3 count `elapsed`
 * up to `limit`, then call `onLimit` and go idle (2), or go to status 1 (3).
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
    case 0:
        break;
    case 1: {
        s32 finished;

        if (follow->canFinish != NULL) {
            finished = follow->canFinish(node, follow);
        } else {
            finished = 1;
        }
        if (finished != 0) {
            follow->status = 0;
            ReleasePoolNodeTree(g_scene->actorPool, node);
            return;
        }
        break;
    }
    case 2:
        follow->elapsed += dt;
        if (follow->elapsed >= follow->limit) {
            if (follow->onLimit != NULL) {
                follow->onLimit(node, follow);
            }
            follow->status = 0;
            return;
        }
        break;
    case 3:
        follow->elapsed += dt;
        if (follow->elapsed >= follow->limit) {
            if (follow->onLimit != NULL) {
                follow->onLimit(node, follow);
            }
            ((AnimationNodeState *) node->extraData)->u.follow.status = 1;
        }
        break;
    }
}
