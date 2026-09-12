#include <dolphin/types.h>

/**
 * @note Address: 0x80037A9C
 * @note Size: 0x14
 *
 * Byte-for-byte identical shape to
 * game/ActorCounterByte0x1D_1.c's MaybeDecrementActorCounterByte0x1D_1,
 * at a different actor extra-data byte offset (+0x32 instead of +0x1D):
 * decrements the actor's own extra-data +0x32 byte counter by 1.
 * Reached only through g_actorInitValueHandlers via
 * game/ActorEventHandlerCluster_8002C040.c. True 100%. Graduated out of the
 * sweep pile.
 */
void MaybeDecrementActorCounterByte0x32(void *actor) {
    u8 *extraData = *(void **) ((u8 *) actor + 0x74);
    extraData[0x32] -= 1;
}

/**
 * @note Address: 0x80037AB0
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Sibling of MaybeDecrementActorCounterByte0x32 above
 * (retail-contiguous, immediately following it): increments the same
 * byte counter instead. Reached only through g_actorInitValueHandlers
 * via game/ActorEventHandlerCluster_8002C040.c.
 */
void MaybeIncrementActorCounterByte0x32(void *actor) {
    u8 *extraData = *(void **) ((u8 *) actor + 0x74);
    extraData[0x32] += 1;
}
