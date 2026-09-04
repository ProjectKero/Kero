#include <dolphin/types.h>

/**
 * @note Address: 0x80078C40
 * @note Size: 0xC
 *
 * Stores a s32 into the actor's own extra-data buffer
 * (*(void**)((u8*)actor+0x74)) at +0x74 (a field within that buffer,
 * not the buffer pointer itself). Confirmed caller is
 * OpForwardTwoValues14 (game/ActorEventHandlerCluster_8002D9D4.c), reached only
 * through g_actorInitValueHandlers. Real field meaning unconfirmed
 * beyond the offset/width. True 100%. Graduated out of the sweep pile.
 */
void MaybeSetActorExtraDataIntField0x74(void *actor, s32 value) {
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    *(s32 *) ((u8 *) extraData + 0x74) = value;
}
