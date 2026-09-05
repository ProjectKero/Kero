#include <dolphin/types.h>
#include "game/SetActorExtraDataFlag0x2At0x21.h"

/**
 * @note Address: 0x800798BC
 * @note Size: 0x14
 *
 * Sets bit 0x2 of a u8 field at the actor's own extra-data buffer
 * (*(void**)((u8*)actor+0x74)) +0x21. Confirmed caller is
 * OpForwardIndexToHelper (game/ActorEventHandlerCluster_8002D9D4.c). Real field
 * meaning unconfirmed beyond the offset/width. True 100%. Graduated
 * out of the sweep pile.
 */
void MaybeSetActorExtraDataFlag0x2At0x21(void *actor) {
    u8 *extraData = *(void **) ((u8 *) actor + 0x74);
    extraData[0x21] |= 2;
}

/**
 * @note Address: 0x800798D0
 * @note Size: 0x10
 *
 * Sibling of MaybeSetActorExtraDataFlag0x2At0x21 above
 * (retail-contiguous, immediately following it): stores 2 values into
 * the actor's own extra-data buffer at once - a s16 at +0x22 and a f32
 * at +0x60. Confirmed caller is OpForwardParams3_3 (game/
 * ForwardIndexToHelper.c). True 100%.
 */
void MaybeSetActorExtraDataFields0x22And0x60(void *actor, s32 shortValue, f32 floatValue) {
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    *(s16 *) ((u8 *) extraData + 0x22) = shortValue;
    *(f32 *) ((u8 *) extraData + 0x60) = floatValue;
}
