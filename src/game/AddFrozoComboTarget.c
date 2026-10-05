#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/PsVec.h"
#include "game/AddFrozoComboTarget.h"
#include "game/SpawnFrozo.h"
#include "game/Actor.h"
#include "game/FrozoExtraData.h"
#include "game/AllocActor.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/SnapActorToGroundHeight.h"

/**
 * @note Address: 0x80067514
 * @note Size: 0xB8
 * @note Match: 100% (fuzzy)
 *
 * Only caller (game/ActorEventHandlers_8002C040.c) passes `a` = an owner
 * Actor pointer (cast to `s32`) and `b` = a value to register - both
 * kept `s32` per the header's already-established signature.
 *
 * Finds the first empty (zero) slot among `a`'s own `extraData->0x28`
 * through `+0x4c` (11 consecutive `s32` slots), defaulting to the LAST
 * slot (`+0x4c`) if all 10 earlier ones are already occupied, and
 * stores `b` into it. Same "append to a fixed-size slot array,
 * clobbering the last slot once full" idiom this project's other
 * sibling functions use for small per-owner registries.
 *
 * The slot table is indexed from a base with its offset added,
 * `((u32 *) (extra + 0x28))[index]`, with `index` declared first.
 *
 * First-time decompile of a previously fully-unclaimed gap; real
 * struct/field names beyond the confirmed `Actor.extraData` field are
 * unconfirmed - kept as raw offsets, same bar as this project's other
 * sibling clusters (game/HitActorCode13.c).
 */
void AddFrozoComboTarget(s32 a, s32 b) {
    s32 index = 0;
    FrozoExtraData *extra = ((Actor *) a)->extraData;

    if (extra->comboTargets[0] != NULL) {
        index = 1;
        if (extra->comboTargets[1] != NULL) {
            index = 2;
            if (extra->comboTargets[2] != NULL) {
                index = 3;
                if (extra->comboTargets[3] != NULL) {
                    index = 4;
                    if (extra->comboTargets[4] != NULL) {
                        index = 5;
                        if (extra->comboTargets[5] != NULL) {
                            index = 6;
                            if (extra->comboTargets[6] != NULL) {
                                index = 7;
                                if (extra->comboTargets[7] != NULL) {
                                    index = 8;
                                    if (extra->comboTargets[8] != NULL) {
                                        index = 9;
                                        if (extra->comboTargets[9] != NULL) {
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

    extra->comboTargets[index] = (Actor *) b; /* index 10 lands on `model` */
}

/**
 * @note Address: 0x800675CC
 * @note Size: 0xA0
 * @note Match: 100% (fuzzy)
 *
 * Allocates a type-3 actor whose extra data (subtype 0x26, state 1)
 * points back at its owner `a`, and records the owner's position plus
 * twice its +0x5C vector at +0x54. Then snaps the owner to the ground and
 * returns the new actor. Field names past the position are unconfirmed.
 */
Actor *SpawnFrozo(Actor *a) {
    Actor *newActor = AllocActor(3, (u32) a, -1);
    Actor *owner;
    FrozoExtraData *extra;

    InitCtxSubtypeAndAllocExtraData(newActor, ACTOR_CODE_FROZO);
    extra = newActor->extraData;
    extra->state = 1;
    extra->model = a;

    owner = extra->model;
    ScaleAddVec(&extra->grabPoint, &owner->rot[2], 2.0f, &owner->pos);
    owner = extra->model;

    SnapActorToGroundHeight(owner);

    return newActor;
}
