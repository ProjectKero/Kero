#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/InitMountaintop.h"
#include "game/Actor.h"
#include "game/MountaintopExtraData.h"
#include "game/DolphinRuntimeState.h"
#include "game/ActorTreeOps.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"

/**
 * @note Address: 0x80074248
 * @note Size: 0xA4
 * @note Match: 100% (fuzzy)
 *
 * Allocates a Mountaintop's extra data (code 0x29) for `owner` (the actor it
 * draws and moves, which is flagged 0x8000000), sets it at `pos` and at its
 * first state (6, TickMountaintop puts it at rest), 2 points of pathB and no
 * colliders. Returns the new actor.
 *
 * The `home` copy is an 8-byte block move of the first two words and then the
 * third: retail loads both source words before storing either.
 */
Actor *InitMountaintop(Actor *owner, const Vec *pos) {
    Actor *newActor = AllocActor(ACTOR_TYPE_CODED, (u32) owner, -1);
    MountaintopExtraData *extra;

    owner->flags |= ACTOR_FLAG_ROTATED;
    InitCtxSubtypeAndAllocExtraData(newActor, ACTOR_CODE_MOUNTAINTOP);

    extra = newActor->extraData;
    {
        typedef struct { u32 a; u32 b; } U32Pair;

        *(U32Pair *) &extra->home = *(const U32Pair *) pos;
    }
    *(u32 *) &extra->home.z = *(const u32 *) &pos->z;
    extra->flags = 0;
    extra->colliderCount = 0;
    extra->owner = owner;
    extra->state = 6;
    extra->countB = 2;

    return newActor;
}
