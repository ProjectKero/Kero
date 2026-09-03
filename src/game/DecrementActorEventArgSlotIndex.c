#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x80135B1C
 * @note Size: 0x10
 *
 * Decrements dest->argSlotIndex by 1. Confirmed via the separate,
 * smaller 56-entry code<0x100 dispatch table at 0x8025EDD8 (index 28,
 * NOT g_actorInitValueHandlers - see include/game/ActorEventRecord.h's
 * corrected top comment): this address is one of that table's handler
 * pointers, and dest+0x8 (argSlotIndex, s32) matches
 * game/ActorEventRecord.h. Only 1 arg used (dest), no `list` access.
 * Real purpose of a handler backing up its own dispatcher cursor is
 * unconfirmed. True 100%. Graduated out of the sweep pile.
 */
void MaybeDecrementActorEventArgSlotIndex(ActorEventRecord *dest) {
    dest->argSlotIndex -= 1;
}
