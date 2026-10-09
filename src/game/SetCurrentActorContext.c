#include <dolphin/types.h>
#include "game/SetCurrentActorContext.h"
#include "game/BillboardNumberActor.h"
#include "game/Actor.h"

/* This unit's .sbss, defined last-first: MWCC emits uninitialized small data in reverse order. */
Actor *g_currentActor;
void *g_currentActorExtra;


/**
 * @note Address: 0x800747FC
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Sets the current bonus bubble's points (SetCurrentActorContext) and marks
 * `dest`, the Target holding it, as armed (TargetExtraData.flags bit 1).
 */
void ArmCurrentBonusBubble(Actor *dest, s32 value) {

    void *extraData = dest->extraData;

    SetBonusBubblePoints(g_currentActor, value);
    *(u8 *) ((u8 *) extraData + 0x26) = (u8) (*(u8 *) ((u8 *) extraData + 0x26) | 2);
}

/**
 * @note Address: 0x80074838
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Sets the points of the current bonus bubble (SetCurrentActorContext).
 */
void SetCurrentBonusBubblePoints(s32 value) {

    SetBonusBubblePoints(g_currentActor, value);
}

/**
 * @note Address: 0x80074860
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Makes `actor` the current bonus bubble, the one a Target raises for the
 * frog it catches, and hides it until then.
 */
void SetCurrentActorContext(Actor *actor) {

    g_currentActor = actor;
    g_currentActorExtra = actor->extraData;
    actor->flags |= ACTOR_FLAG_HIDDEN;
}
