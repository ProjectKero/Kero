#include <dolphin/types.h>
#include <string.h>
#include "game/ActorTreeOps.h"
#include "game/SpawnPositionedEmitter.h"
#include "game/Actor.h"
#include "game/MotionNodeState.h"

/**
 * @note Address: 0x8008787C
 * @note Size: 0x94
 * @note Match: 100% (fuzzy)
 *
 * Allocates a follow motion (motion node, kind 0x1D) under `parent` that places
 * its target at the parent's position plus (x, y, z). Its script op is the
 * OpSpawnPositionedEmitter of the sound-forwarding family; the real function name is
 * unconfirmed.
 */
Actor *SpawnPositionedEmitter(Actor *parent, f32 x, f32 y, f32 z) {
    Actor *obj = AllocActor(ACTOR_TYPE_MOTION, (u32) parent, -1);
    MotionNodeState *sub = (MotionNodeState *) obj->extraData;
    MotionFollow *extra = &sub->u.follow;

    sub->kind = MOTION_KIND_FOLLOW;
    memset(extra, 0, 0x24);
    extra->offset.x = x;
    extra->offset.y = y;
    extra->offset.z = z;

    return obj;
}
