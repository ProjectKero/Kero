#include <dolphin/types.h>

/* MaybeInitActorCollisionShapeAndLevelExitCallback's real, confirmed-via-disasm signature is
 * (void *actor, f32 b, f32 c) - see game/MaybeInitActorCollisionShapeAndLevelExitCallback.h. This call site's
 * own `actor` parameter is already sitting in r3 and no float op
 * precedes the call, so all 3 real args arrive "for free" via register
 * reuse with zero explicit setup instructions - declaring it here with
 * real params would add fmr/mr instructions retail's own call site
 * never has and regress this function's verified byte-exact match. */
extern void MaybeInitActorCollisionShapeAndLevelExitCallback(void);

/**
 * @note Address: 0x80053624
 * @note Size: 0x40
 *
 * Calls MaybeInitActorCollisionShapeAndLevelExitCallback (now landed, TRUE 100% - see
 * game/MaybeInitActorCollisionShapeAndLevelExitCallback.c), then sets the actor's
 * own +0x17 field (the same byte game/AllocActor.c zero-initializes and
 * game/ForwardActorFields0x16And0x17.c/ForwardSwapActorField0x17.c
 * read/write) to 0x13, and its own extra-data
 * (*(void**)((u8*)actor+0x74)) +0x56 s16 field to 4. Looks like a
 * state-transition helper (field 0x17 written to a specific constant),
 * but no decompiled `bl` caller found yet. True 100%. Graduated out of
 * the sweep pile.
 */
void MaybeSetActorField0x17AndExtraDataShortField0x56(void *actor) {
    MaybeInitActorCollisionShapeAndLevelExitCallback();
    *(s8 *) ((u8 *) actor + 0x17) = 0x13;
    *(s16 *) ((u8 *) *(void **) ((u8 *) actor + 0x74) + 0x56) = 4;
}
