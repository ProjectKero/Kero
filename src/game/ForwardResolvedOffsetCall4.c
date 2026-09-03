#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 ResolveRelOffsetEntry(s32 base, s32 relOffset);
extern s32 fn_80043000(s32 a, s32 b, s32 c);

/**
 * @note Address: 0x8002BA74
 * @note Size: 0x58
 *
 * Event-forwarder: same shape as game/ForwardResolvedOffsetCall1.c
 * (resolves an argSlot-encoded relative offset against dest->ownerPtr
 * via ResolveRelOffsetEntry, adds 4, forwards it plus 2 more argSlots
 * into a callee), calling fn_80043000 here. Reached only through
 * g_actorInitValueHandlers. True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardResolvedOffsetCall4(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_80043000(list[-3], list[-2], ResolveRelOffsetEntry((s32) dest->ownerPtr, list[-1]) + 4);
}
