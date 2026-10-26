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
 * past the end. Sole caller: OpAddFrozoBonusBubble.
 */
void AddFrozoBonusBubble(Actor *actor, Actor *bubble) {
    s32 index = 0;
    FrozoExtraData *extra = actor->extraData;

    if (extra->bonusBubbles[0] != NULL) {
        index = 1;
        if (extra->bonusBubbles[1] != NULL) {
            index = 2;
            if (extra->bonusBubbles[2] != NULL) {
                index = 3;
                if (extra->bonusBubbles[3] != NULL) {
                    index = 4;
                    if (extra->bonusBubbles[4] != NULL) {
                        index = 5;
                        if (extra->bonusBubbles[5] != NULL) {
                            index = 6;
                            if (extra->bonusBubbles[6] != NULL) {
                                index = 7;
                                if (extra->bonusBubbles[7] != NULL) {
                                    index = 8;
                                    if (extra->bonusBubbles[8] != NULL) {
                                        index = 9;
                                        if (extra->bonusBubbles[9] != NULL) {
                                            index = 10;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    extra->bonusBubbles[index] = bubble; /* index 10 lands on `model` */
}
