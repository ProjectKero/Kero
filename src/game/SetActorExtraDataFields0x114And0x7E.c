#include <dolphin/types.h>
#include "game/Actor.h"

/**
 * @note Address: 0x80010F80
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Takes the actor pointer directly (not an ActorEventRecord/list[-N]
 * indirection like the g_actorEventOpcodeTable-batch-mined siblings in
 * this same family - see game/InitActorExtraDataPositionFields.c/
 * game/SetActorExtraDataFloatField0xC.c) and writes 2 fields into its
 * extra-data buffer: a 16-bit field at +0x114 and an 8-bit field at
 * +0x7E. No caller found yet project-wide, real meaning of the 2 fields
 * themselves still unconfirmed.
 */
void MaybeSetActorExtraDataFields0x114And0x7E(void *actor, s16 field0x114, s8 field0x7E) {
    void *extraData = ((Actor *) actor)->extraData;

    *(s16 *) ((u8 *) extraData + 0x114) = field0x114;
    *(s8 *) ((u8 *) extraData + 0x7E) = field0x7E;
}
