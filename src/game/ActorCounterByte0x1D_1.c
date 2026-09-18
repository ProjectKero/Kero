#include <dolphin/types.h>
#include "game/Actor.h"

/**
 * @note Address: 0x80036E98
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Decrements the byte counter at actor's own extra-data buffer
 * (`actor->extraData`, same buffer game/AllocExtraBuffer.c manages)
 * +0x1D by 1. Reached only through g_actorEventOpcodeTable via
 * game/ActorEventHandlerCluster_8002BE8C.c (0x80166C58, 508 entries) - that
 * caller's own `s32 value` extern is ABI-equivalent to this function's
 * real `void *actor` parameter (both single-register). Real meaning of
 * the counter is unconfirmed; sibling of
 * MaybeIncrementActorCounterByte0x1D_1 below (same file, immediately
 * following it in retail).
 */
void MaybeDecrementActorCounterByte0x1D_1(void *actor) {
    u8 *extraData = ((Actor *) actor)->extraData;
    extraData[0x1D] -= 1;
}

/**
 * @note Address: 0x80036EAC
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Sibling of MaybeDecrementActorCounterByte0x1D_1 above
 * (retail-contiguous, immediately following it): increments the same
 * actor extra-data +0x1D byte counter by 1 instead. Reached only through
 * g_actorEventOpcodeTable via game/ActorEventHandlerCluster_8002BE8C.c.
 */
void MaybeIncrementActorCounterByte0x1D_1(void *actor) {
    u8 *extraData = ((Actor *) actor)->extraData;
    extraData[0x1D] += 1;
}
