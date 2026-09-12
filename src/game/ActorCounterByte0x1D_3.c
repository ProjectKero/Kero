#include <dolphin/types.h>

/**
 * @note Address: 0x8004C27C
 * @note Size: 0x10
 *
 * Stores two raw floats into the actor's own extra-data buffer
 * (*(void**)((u8*)actor+0x74)) at +0x3C/+0x40. Reached only through
 * g_actorInitValueHandlers via game/ForwardScaledAngleParams1.c, which
 * forwards a raw argSlots value and a degrees-to-radians-converted
 * argSlots float as the 2nd/3rd args - real field meaning unconfirmed
 * beyond that. True 100%. Graduated out of the sweep pile.
 */
void MaybeSetActorExtraDataFloatFields0x3CAnd0x40(void *actor, f32 a, f32 b) {
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    *(f32 *) ((u8 *) extraData + 0x3C) = a;
    *(f32 *) ((u8 *) extraData + 0x40) = b;
}

/**
 * @note Address: 0x8004C28C
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Byte-for-byte identical shape to
 * game/ActorCounterByte0x1D_1.c's MaybeDecrementActorCounterByte0x1D_1
 * at a different address: decrements the actor's own extra-data +0x1D
 * byte counter by 1. Reached only through g_actorInitValueHandlers via
 * game/ActorEventHandlerCluster_8002B608.c.
 */
void MaybeDecrementActorCounterByte0x1D_3(void *actor) {
    u8 *extraData = *(void **) ((u8 *) actor + 0x74);
    extraData[0x1D] -= 1;
}

/**
 * @note Address: 0x8004C2A0
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Sibling of MaybeDecrementActorCounterByte0x1D_3 above
 * (retail-contiguous, immediately following it): increments the same
 * byte counter instead. Reached only through g_actorInitValueHandlers
 * via game/ActorEventHandlerCluster_8002B608.c.
 */
void MaybeIncrementActorCounterByte0x1D_3(void *actor) {
    u8 *extraData = *(void **) ((u8 *) actor + 0x74);
    extraData[0x1D] += 1;
}
