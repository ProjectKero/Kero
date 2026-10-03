#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/GetActorExtraDataIntField0x24.h"

/**
 * @note Address: 0x8004A698
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Reads a s32 from the actor's own extra-data buffer at +0x24. Reached
 * only through g_actorEventOpcodeTable via game/ActorEventHandlerCluster_8002C040.c.
 */
s32 GetActorExtraDataIntField0x24(Actor *actor) {
    void *extraData = actor->extraData;
    return *(s32 *) ((u8 *) extraData + 0x24);
}
