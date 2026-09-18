#include <dolphin/types.h>
#include "game/SetActorField0x17AndExtraDataShortField0x56.h"

extern void MaybeInitActorCollisionShapeAndLevelExitCallback(void *actor, f32 b, f32 c);

/**
 * @note Address: 0x80053624
 * @note Size: 0x40
 *
 * Real signature is (void *actor, f32 b, f32 c), not just (void *actor):
 * game/ActorEventHandlerCluster_8002E934.c's OpForwardActorField0x17AndExtraDataShortField0x56
 * calls this with 3 real explicit arguments, and `b`/`c` are genuinely
 * consumed by MaybeInitActorCollisionShapeAndLevelExitCallback (collision
 * node scale, a real polynomial write) - not dead. This function's own
 * body never reads `b`/`c` itself, just forwards them straight through,
 * which is why its compiled bytes look identical whether they're named
 * parameters or silently-carried registers; declaring them explicitly
 * here is the honest source, not a cosmetic difference.
 *
 * Calls MaybeInitActorCollisionShapeAndLevelExitCallback (TRUE 100% - see
 * game/MaybeInitActorCollisionShapeAndLevelExitCallback.c), then sets the actor's
 * own +0x17 field (the same byte game/AllocActor.c zero-initializes and
 * game/ForwardActorFields0x16And0x17.c/ForwardSwapActorField0x17.c
 * read/write) to 0x13, and its own extra-data
 * (*(void**)((u8*)actor+0x74)) +0x56 s16 field to 4.
 */
void MaybeSetActorField0x17AndExtraDataShortField0x56(void *actor, f32 b, f32 c) {
    MaybeInitActorCollisionShapeAndLevelExitCallback(actor, b, c);
    *(s8 *) ((u8 *) actor + 0x17) = 0x13;
    *(s16 *) ((u8 *) *(void **) ((u8 *) actor + 0x74) + 0x56) = 4;
}
