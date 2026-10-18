#include <dolphin/types.h>
#include <stddef.h>

#include "game/ActorTreeOps.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/AllocMotionActor.h"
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
 * Allocates an actor of type 8 with the given parent and shapeIndex=-1,
 * then - on success - writes `field4`/`field5` into its own +0x74 sub-struct's
 * bytes 4/5. Returns the actor pointer.
 */
Actor *AllocMotionActor(Actor *parent, s8 field4, s8 field5) {
    Actor *actor = AllocActor(ACTOR_TYPE_MOTION, parent, -1);

    if (actor != NULL) {
        ((s8 *) actor->extraData)[4] = field4;
        ((s8 *) actor->extraData)[5] = field5;
    }

    return actor;
}
