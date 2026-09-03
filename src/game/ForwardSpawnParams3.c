#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 fn_800529E4(s32 a, s32 b, void *c, s32 d, s32 e, s32 f);

/**
 * @note Address: 0x8002B838
 * @note Size: 0x4C
 *
 * Event-forwarder: forwards 2 int argSlots, a NULL pointer literal, and
 * 3 more int argSlots into fn_800529E4, storing its return in
 * dest->result. Same "spawn"-shaped argument pattern as the other
 * game/ForwardSpawnParamsN.c siblings. Reached only through
 * g_actorInitValueHandlers. True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardSpawnParams3(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_800529E4(list[-5], list[-4], 0, list[-3], list[-2], list[-1]);
}
