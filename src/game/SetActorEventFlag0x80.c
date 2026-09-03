#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x8013567C
 * @note Size: 0x10
 *
 * ORs the 0x80 bit into dest->flags1. Confirmed via the 508-entry
 * g_actorInitValueHandlers table at 0x8025EDD8 (index 46): this address
 * is one of its handler pointers, and dest+0x14 (flags1, u16) matches
 * game/ActorEventRecord.h. Only 1 arg used (dest), no `list` access -
 * same shape as game/ForwardSetActorFlagsAndField0x18.c's flags1 OR.
 * True 100%. Graduated out of the sweep pile.
 */
void MaybeSetActorEventFlag0x80(ActorEventRecord *dest) {
    dest->flags1 |= 0x80;
}
