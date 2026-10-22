#include <dolphin/types.h>
#include <stddef.h>

#include "game/ActorTreeOps.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/AllocMotionActor.h"
#include "game/MotionNodeState.h"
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
Actor *AllocMotionActor(Actor *parent, s8 kind, s8 easing) {
    Actor *actor = AllocActor(ACTOR_TYPE_MOTION, parent, -1);

    if (actor != NULL) {
        ((MotionNodeState *) actor->extraData)->kind = kind;
        ((MotionNodeState *) actor->extraData)->easing = easing;
    }

    return actor;
}
