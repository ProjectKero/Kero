#include <dolphin/types.h>

/**
 * @note Address: 0x8004A698
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Reads a s32 from the actor's own extra-data buffer
 * (*(void**)((u8*)actor+0x74)) at +0x24. Reached only through
 * g_actorInitValueHandlers via game/ActorEventHandlerCluster_8002C040.c.
 */
s32 MaybeGetActorExtraDataIntField0x24(void *actor) {
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    return *(s32 *) ((u8 *) extraData + 0x24);
}
