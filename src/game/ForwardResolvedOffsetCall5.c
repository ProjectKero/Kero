#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 ResolveRelOffsetEntry(s32 base, s32 relOffset);
extern s32 fn_80042F1C(s32 a, s32 b);

/**
 * @note Address: 0x8002BA20
 * @note Size: 0x54
 *
 * Event-forwarder: same shape as game/ForwardResolvedOffsetCall1.c
 * (resolves an argSlot-encoded relative offset against dest->ownerPtr
 * via ResolveRelOffsetEntry, adds 4, forwards it plus 1 more argSlot
 * into a callee), calling fn_80042F1C here (2-arg variant). Reached
 * only through g_actorInitValueHandlers. True 100%. Graduated out of
 * the sweep pile.
 */
void MaybeForwardResolvedOffsetCall5(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_80042F1C(list[-2], ResolveRelOffsetEntry((s32) dest->ownerPtr, list[-1]) + 4);
}
