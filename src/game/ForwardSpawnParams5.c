#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 fn_80051DF4(s32 a, s32 b, s32 c, void *d, f32 e, f32 f);

/**
 * @note Address: 0x8002B790
 * @note Size: 0x48
 *
 * Event-forwarder: unpacks 3 int argSlots, the `list` pointer itself,
 * and 2 float argSlots into fn_80051DF4, storing its return in
 * dest->result. Same "spawn"-shaped argument pattern as the other
 * game/ForwardSpawnParamsN.c siblings. Reached only through
 * g_actorInitValueHandlers. True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardSpawnParams5(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_80051DF4(list[-5], list[-4], list[-3], (void *) list, *(f32 *) &list[-2], *(f32 *) &list[-1]);
}
