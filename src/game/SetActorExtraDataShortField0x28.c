#include <dolphin/types.h>
#include "game/SetActorExtraDataShortField0x28.h"
#include "game/Actor.h"

/**
 * @note Address: 0x8002F538
 * @note Size: 0xC
 * @note Match: 100.00% (fuzzy)
 *
 * Stores a s16 into the actor's own extra-data buffer at +0x28. Reached
 * only through g_actorEventOpcodeTable via game/ForwardTwoValues2.c,
 * which forwards 2 raw argSlots values as (actor, value).
 */
void *MaybeSetActorExtraDataShortField0x28(Actor *actor, s32 value) {
    void *extraData = actor->extraData;
    *(s16 *) ((u8 *) extraData + 0x28) = value;
    return extraData;
}
