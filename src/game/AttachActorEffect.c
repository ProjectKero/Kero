#include <dolphin/types.h>
#include <string.h>
#include "game/AttachActorEffect.h"
#include "game/Actor.h"
#include "game/ActorTreeOps.h"
#include "game/MotionNodeState.h"

/**
 * @note Address: 0x8005A3CC
 * @note Size: 0xA0
 * @note Match: 100%
 *
 * Allocates a motion node (`AllocActor(ACTOR_TYPE_MOTION, a, -1)`), sets its
 * extraData's own `kind` field to 0x1A, zeroes its own kind-0x1A data
 * (embedded at extraData+0x10, 0x48 bytes), then stores `callback` into that
 * data's own +0x24 field. Also mutates `a` itself: replaces the low 6
 * bits of `a`'s own +0x1B byte with 7, sets bit 0x80000000 of `a`'s own
 * +0x10 flags word, and stores extraData+0x10 (the callback block of the new
 * motion node) into `a`'s own +0x74 field. Returns the new actor.
 */ // FIXME: fuse candidate?
/**
 * @note Match: 100%
 */
Actor *AttachActorEffect(Actor *a, void *callback) {
    Actor *obj = AllocActor(ACTOR_TYPE_MOTION, a, -1);
    MotionNodeState *sub = (MotionNodeState *) obj->extraData;
    MotionCallback *extra = &sub->u.call;

    sub->kind = MOTION_KIND_CALLBACK;
    memset(extra, 0, 0x48);
    extra->callback = (MotionCallbackFn) callback;

    a->unk1B_lo = 7;
    a->flags |= 0x80000000;
    a->extraData = extra;
    return obj;
}
