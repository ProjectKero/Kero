#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x80135B1C
 * @note Size: 0x10
 *
 * Decrements dest->argSlotIndex by 1. Confirmed via the 508-entry
 * g_actorInitValueHandlers table at 0x8025EDD8 (index 28): this address
 * is one of its handler pointers, and dest+0x8 (argSlotIndex, s32)
 * matches game/ActorEventRecord.h. Only 1 arg used (dest), no `list`
 * access. Real purpose of a handler backing up its own dispatcher
 * cursor is unconfirmed. True 100%. Graduated out of the sweep pile.
 */
void MaybeDecrementActorEventArgSlotIndex(ActorEventRecord *dest) {
    dest->argSlotIndex -= 1;
}
