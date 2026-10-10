#include <dolphin/types.h>
#include "game/ActorTreeOps.h"
#include "game/MTRandom.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/AllocActorWithBytes.h"
#include "game/Actor.h"

/**
 * @note Address: 0x80042AE8
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Returns -1 or 1 based on MTRandomSmall's low bit - a random sign.
 */
s32 RandomSign(void) {
    return (MTRandomSmall() & 1) ? 1 : -1;
}

/**
 * @note Address: 0x80042A88
 * @note Size: 0x60
 * @note Match: 100% (fuzzy)
 *
 * Allocates an actor of type 8 with the given parent and param2=-1,
 * then - on success - writes `a`/`b` into its own +0x74 sub-struct's
 * bytes 4/5. Returns the actor pointer.
 */
Actor *AllocActorWithBytes(Actor *parent, s8 a, s8 b) {
    Actor *actor = AllocActor(ACTOR_TYPE_MOTION, (u32) parent, -1);

    if (actor != NULL) {
        ((s8 *) actor->extraData)[4] = a;
        ((s8 *) actor->extraData)[5] = b;
    }

    return actor;
}
