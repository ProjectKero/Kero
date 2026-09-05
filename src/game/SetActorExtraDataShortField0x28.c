#include <dolphin/types.h>
#include "game/SetActorExtraDataShortField0x28.h"

/**
 * @note Address: 0x8002F538
 * @note Size: 0xC
 *
 * Stores a s16 into the actor's own extra-data buffer
 * (*(void**)((u8*)actor+0x74)) at +0x28. Reached only through
 * g_actorInitValueHandlers via game/ForwardTwoValues2.c, which forwards
 * 2 raw argSlots values as (actor, value) - real field meaning
 * unconfirmed beyond the offset/width. True 100%. Graduated out of the
 * sweep pile.
 */
void MaybeSetActorExtraDataShortField0x28(void *actor, s32 value) {
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    *(s16 *) ((u8 *) extraData + 0x28) = value;
}
