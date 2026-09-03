#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 ResolveRelOffsetEntry(s32 base, s32 relOffset);
extern s32 fn_80042580(s32 a, s32 b, s32 c);

/**
 * @note Address: 0x8002BC48
 * @note Size: 0x58
 *
 * Event-forwarder: resolves an argSlot-encoded relative offset against
 * dest->ownerPtr via the already-named ResolveRelOffsetEntry, adds 4,
 * and forwards it plus 2 more argSlots into fn_80042580, storing its
 * return in dest->result. Same shape as game/ForwardResolvedOffsetCall2/
 * 3/4/5.c. Reached only through g_actorInitValueHandlers. True 100%.
 * Graduated out of the sweep pile.
 */
void MaybeForwardResolvedOffsetCall1(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_80042580(list[-3], ResolveRelOffsetEntry((s32) dest->ownerPtr, list[-2]) + 4, list[-1]);
}
