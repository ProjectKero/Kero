#include <dolphin/types.h>
#include "game/SetActorField0x17AndExtraDataShortField0x56.h"

extern void MaybeInitActorCollisionShapeAndLevelExitCallback(void *actor, f32 b, f32 c);

/**
 * @note Address: 0x80053624
 * @note Size: 0x40
 * @note Match: 100%
 *
 * `b`/`c` feed MaybeInitActorCollisionShapeAndLevelExitCallback's real
 * collision-scale/polynomial logic there, not dead. The actor's own
 * +0x17 field is the same byte game/AllocActor.c zero-initializes and
 * game/ForwardActorFields0x16And0x17.c/ForwardSwapActorField0x17.c
 * read/write; +0x74 is the actor's extra-data record.
 */
void MaybeSetActorField0x17AndExtraDataShortField0x56(void *actor, f32 b, f32 c) {
    MaybeInitActorCollisionShapeAndLevelExitCallback(actor, b, c);
    *(s8 *) ((u8 *) actor + 0x17) = 0x13;
    *(s16 *) ((u8 *) *(void **) ((u8 *) actor + 0x74) + 0x56) = 4;
}
