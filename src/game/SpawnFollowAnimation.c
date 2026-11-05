#include <dolphin/types.h>
#include <string.h>
#include "game/ActorTreeOps.h"
#include "game/SpawnFollowAnimation.h"
#include "game/Actor.h"
#include "game/AnimationNodeState.h"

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
