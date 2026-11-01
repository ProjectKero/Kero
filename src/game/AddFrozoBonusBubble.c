#include <dolphin/types.h>
#include <stddef.h>

#include "game/ActorCode.h"
#include "game/PsVec.h"
#include "game/AddFrozoBonusBubble.h"
#include "game/Actor.h"
#include "game/FrozoExtraData.h"
#include "game/ActorTreeOps.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"

/**
 * @note Address: 0x800675CC
 * @note Size: 0xA0
 * @note Match: 100%
 *
 * Allocates a coded actor whose extra data (subtype 0x26, state 1) points
 * back at its owner `model`, and records the owner's position plus twice its
 * +0x5C vector at +0x54. Then snaps the owner to the ground and returns the
 * new actor.
 */
Actor *SpawnFrozo(Actor *model) {
    Actor *newActor = AllocActor(ACTOR_TYPE_SHAPE, model, -1);
    Actor *owner;
    FrozoExtraData *extra;

    InitCtxSubtypeAndAllocExtraData(newActor, ACTOR_CODE_FROZO);
    extra = newActor->extraData;
    extra->state = 1;
    extra->model = model;

    owner = extra->model;
    ScaleAddVec(&extra->grabPoint, &owner->rot[2], 2.0f, &owner->pos);
    owner = extra->model;

    SnapActorToGroundHeight(owner);

    return newActor;
}

/**
 * @note Address: 0x80067514
 * @note Size: 0xB8
 * @note Match: 100%
 *
 * Registers `bubble` as one of the Frozo `actor`'s bonus bubbles, in the
 * first empty slot of bonusBubbles. With all ten taken it is written one
 * past the end. Sole caller: OpAddFrozoBonusBubble, which no course script calls: ice4 spawns
 * Frozo without registering a bubble, and pays it out by timing grade (an unused feature).
 */
void AddFrozoBonusBubble(Actor *actor, Actor *bubble) {
    s32 index;
    FrozoExtraData *extra = actor->extraData;

    for (index = 0; index < 10; index++) {
        if (extra->bonusBubbles[index] == NULL) {
            break;
        }
    }

    extra->bonusBubbles[index] = bubble; /* index 10 lands on `model` */
}
