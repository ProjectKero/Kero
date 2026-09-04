#include <dolphin/types.h>

/**
 * @note Address: 0x8004D99C
 * @note Size: 0xC
 *
 * Reads a u16 from the actor's own extra-data buffer
 * (*(void**)((u8*)actor+0x74)) at +0x20. Reached only through
 * g_actorInitValueHandlers via game/ActorEventHandlerCluster_8002F1E8.c
 * (that file's own doc comment names this as its still-unconfirmed
 * getter target). True 100%. Graduated out of the sweep pile.
 */
u16 MaybeGetActorExtraDataShortField0x20(void *actor) {
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    return *(u16 *) ((u8 *) extraData + 0x20);
}
