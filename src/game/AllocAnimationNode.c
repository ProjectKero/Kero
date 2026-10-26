#include <dolphin/types.h>
#include <stddef.h>

#include "game/ActorTreeOps.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/AllocAnimationNode.h"
#include "game/AnimationNodeState.h"
#include "game/Actor.h"

/**
 * @note Address: 0x80042AE8
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Returns -1 or 1 based on MTRandomSmall's low bit - a random sign.
 */
s32 RandomSign(void) {
    return (MTRandomSmall() & 1) ? 1 : -1;
}

/**
 * @note Address: 0x80042A88
 * @note Size: 0x60
 * @note Match: 100%
 *
 * Allocates a motion actor (shape -1) under `parent` and, on success, sets
 * its motion `kind` and `easing`.
 */
Actor *AllocAnimationNode(Actor *parent, s8 kind, s8 easing) {
    Actor *actor = AllocActor(ACTOR_TYPE_ANIMATION, parent, -1);

    if (actor != NULL) {
        ((AnimationNodeState *) actor->extraData)->kind = kind;
        ((AnimationNodeState *) actor->extraData)->easing = easing;
    }

    return actor;
}
