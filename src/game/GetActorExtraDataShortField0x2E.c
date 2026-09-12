#include <dolphin/types.h>

/**
 * @note Address: 0x80086378
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Reads a u16 from the actor's own extra-data buffer
 * (*(void**)((u8*)actor+0x74)) at +0x2E. Confirmed caller is
 * MaybeForwardValueToDestField0x10_15
 * (game/ActorEventHandlerCluster_8002E934.c), reached only through
 * g_actorInitValueHandlers.
 */
u16 MaybeGetActorExtraDataShortField0x2E(void *actor) {
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    return *(u16 *) ((u8 *) extraData + 0x2E);
}
