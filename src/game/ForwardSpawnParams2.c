#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 fn_8004A3CC(s32 a, s32 b, s32 c, void *d, f32 e);

/**
 * @note Address: 0x8002B884
 * @note Size: 0x44
 *
 * Event-forwarder: forwards 3 int argSlots, the `list` pointer itself,
 * and 1 float argSlot into fn_8004A3CC, storing its return in
 * dest->result. Same "spawn"-shaped argument pattern as the other
 * game/ForwardSpawnParamsN.c siblings. Reached only through
 * g_actorInitValueHandlers. True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardSpawnParams2(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_8004A3CC(list[-4], list[-3], list[-2], (void *) list, *(f32 *) &list[-1]);
}
