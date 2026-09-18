#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/OpSetActorEventFlag0x80.h"

/**
 * @note Address: 0x8013567C
 * @note Size: 0x10
 * @note Match: 100%
 *
 * ORs the 0x80 bit into dest->flags1. Confirmed via the separate,
 * smaller 56-entry code<0x100 dispatch table at 0x8025EDD8 (index 46,
 * NOT g_actorEventOpcodeTable - see include/game/ActorEventRecord.h's
 * top comment): this address is one of that table's handler
 * pointers, and dest+0x14 (flags1, u16) matches game/ActorEventRecord.h.
 * Only 1 arg used (dest), no `list` access - same shape as
 * game/ForwardSetActorFlagsAndField0x18.c's flags1 OR. True 100%.
 * Graduated out of the sweep pile.
 */
void OpSetActorEventFlag0x80(ActorEventRecord *dest, void *stack) {
    dest->flags1 |= 0x80;
}
