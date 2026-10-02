#include <dolphin/types.h>
#include "game/Actor.h"

/**
 * @note Address: 0x80078C40
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Stores a s32 into the actor's own extra-data buffer at +0x74 (a field
 * within that buffer, not the buffer pointer itself). Confirmed caller
 * is OpSetActorExtraDataIntField0x74 (game/ActorEventHandlerCluster_8002D9D4.c),
 * reached only through g_actorEventOpcodeTable.
 */
void SetActorExtraDataIntField0x74(Actor *actor, s32 value) {
    void *extraData = actor->extraData;
    *(s32 *) ((u8 *) extraData + 0x74) = value;
}
