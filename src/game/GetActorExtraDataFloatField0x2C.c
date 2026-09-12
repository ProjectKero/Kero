#include <dolphin/types.h>

/**
 * @note Address: 0x8007D2F4
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Reads a f32 from the actor's own extra-data buffer
 * (*(void**)((u8*)actor+0x74)) at +0x2C. Reached only through
 * g_actorInitValueHandlers via game/ActorEventHandlerCluster_8002D488.c.
 */
f32 MaybeGetActorExtraDataFloatField0x2C(void *actor) {
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    return *(f32 *) ((u8 *) extraData + 0x2C);
}
