#include <dolphin/types.h>

/**
 * @note Address: 0x80051DCC
 * @note Size: 0x14
 *
 * Byte-for-byte identical shape to
 * game/ActorCounterByte0x1E_1.c's MaybeDecrementActorCounterByte0x1E_1,
 * at a different address: decrements the actor's own extra-data +0x1E
 * byte counter by 1. Reached only through g_actorInitValueHandlers via
 * game/ActorEventHandlerCluster_8002B608.c. True 100%. Graduated out of the
 * sweep pile.
 */
void MaybeDecrementActorCounterByte0x1E_2(void *actor) {
    u8 *extraData = *(void **) ((u8 *) actor + 0x74);
    extraData[0x1E] -= 1;
}

/**
 * @note Address: 0x80051DE0
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Sibling of MaybeDecrementActorCounterByte0x1E_2 above
 * (retail-contiguous, immediately following it): increments the same
 * byte counter instead. Reached only through g_actorInitValueHandlers
 * via game/ActorEventHandlerCluster_8002B608.c.
 */
void MaybeIncrementActorCounterByte0x1E_2(void *actor) {
    u8 *extraData = *(void **) ((u8 *) actor + 0x74);
    extraData[0x1E] += 1;
}
