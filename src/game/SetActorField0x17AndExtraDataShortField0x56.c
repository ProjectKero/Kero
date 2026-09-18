#include <dolphin/types.h>
#include "game/SetActorField0x17AndExtraDataShortField0x56.h"
#include "game/Actor.h"

extern void MaybeInitActorCollisionShapeAndLevelExitCallback(void *actor, f32 b, f32 c);

/**
 * @note Address: 0x80053624
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * `b`/`c` feed MaybeInitActorCollisionShapeAndLevelExitCallback's real
 * collision-scale/polynomial logic there, not dead. `actor->subtype` is
 * the same byte game/AllocActor.c zero-initializes and
 * game/ForwardActorFields0x16And0x17.c/ForwardSwapActorField0x17.c
 * read/write; `extraData` is the actor's extra-data record.
 */
void MaybeSetActorField0x17AndExtraDataShortField0x56(void *actorArg, f32 b, f32 c) {
    Actor *actor = (Actor *) actorArg;
    MaybeInitActorCollisionShapeAndLevelExitCallback(actor, b, c);
    actor->subtype = 0x13;
    *(s16 *) ((u8 *) actor->extraData + 0x56) = 4;
}
