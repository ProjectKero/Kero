#include <dolphin/types.h>
#include "game/Actor.h"

/**
 * @note Address: 0x8004E15C
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Byte-for-byte identical shape to
 * game/ActorCounterByte0x1D_1.c's MaybeDecrementActorCounterByte0x1D_1
 * at a different address: decrements the actor's own extra-data +0x1D
 * byte counter by 1. Reached only through g_actorEventOpcodeTable via
 * game/ActorEventHandlerCluster_8002B998.c.
 */
void MaybeDecrementActorCounterByte0x1D_4(void *actor) {
    u8 *extraData = ((Actor *) actor)->extraData;
    extraData[0x1D] -= 1;
}

/**
 * @note Address: 0x8004E170
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Sibling of MaybeDecrementActorCounterByte0x1D_4 above
 * (retail-contiguous, immediately following it): increments the same
 * byte counter instead. Reached only through g_actorEventOpcodeTable
 * via game/ActorEventHandlerCluster_8002B998.c.
 */
void MaybeIncrementActorCounterByte0x1D_4(void *actor) {
    u8 *extraData = ((Actor *) actor)->extraData;
    extraData[0x1D] += 1;
}
