#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x8002A1C4
 * @note Size: 0x18
 *
 * Event-forwarder: ORs the 0x40 bit into dest->flags1 and stores
 * list[-1] into dest->field0x18. Reached only through
 * g_actorInitValueHandlers. True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardSetActorFlagsAndField0x18(ActorEventRecord *dest, s32 *list) {
    dest->flags1 |= 0x40;
    dest->field0x18 = list[-1];
}
