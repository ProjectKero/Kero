#include <dolphin/types.h>

/**
 * @note Address: 0x80043884
 * @note Size: 0x14
 *
 * Byte-for-byte identical shape to
 * game/ActorCounterByte0x1D_1.c's MaybeDecrementActorCounterByte0x1D_1,
 * at a different actor extra-data byte offset (+0x1E instead of +0x1D):
 * decrements the actor's own extra-data +0x1E byte counter by 1.
 * Reached only through g_actorInitValueHandlers via
 * game/ActorEventHandlerCluster_8002B998.c. True 100%. Graduated out of the
 * sweep pile.
 */
void MaybeDecrementActorCounterByte0x1E_1(void *actor) {
    u8 *extraData = *(void **) ((u8 *) actor + 0x74);
    extraData[0x1E] -= 1;
}

/**
 * @note Address: 0x80043898
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Sibling of MaybeDecrementActorCounterByte0x1E_1 above
 * (retail-contiguous, immediately following it): increments the same
 * byte counter instead. Reached only through g_actorInitValueHandlers
 * via game/ActorEventHandlerCluster_8002B998.c.
 */
void MaybeIncrementActorCounterByte0x1E_1(void *actor) {
    u8 *extraData = *(void **) ((u8 *) actor + 0x74);
    extraData[0x1E] += 1;
}
