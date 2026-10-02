#include <dolphin/types.h>
#include "game/SetActorExtraDataShortFields0x38And0x3AAndFloatField0x50.h"
#include "game/Actor.h"

/**
 * @note Address: 0x8005AC10
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Writes 2 s16 fields (+0x38/+0x3A) and 1 f32 field (+0x50) into the
 * actor's own extra-data buffer. Reached only through
 * g_actorEventOpcodeTable via game/ActorEventHandlerCluster_8002E2AC.c's
 * merged OpSetActorExtraDataShortFields0x38And0x3AAndFloatField0x50 half, which forwards 3 raw
 * argSlots values plus a trailing float - real field meaning
 * unconfirmed beyond offsets/widths.
 */
void SetActorExtraDataShortFields0x38And0x3AAndFloatField0x50(void *actor, s32 a, s32 b, f32 c) {
    void *extraData = ((Actor *) actor)->extraData;
    *(s16 *) ((u8 *) extraData + 0x38) = a;
    *(s16 *) ((u8 *) extraData + 0x3A) = b;
    *(f32 *) ((u8 *) extraData + 0x50) = c;
}
