#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 fn_80039F0C(s32 a, f32 b, f32 c, f32 d, f32 e);

/**
 * @note Address: 0x8002BCB4
 * @note Size: 0x44
 *
 * Event-forwarder: unpacks 1 int argSlot and 4 float argSlots into
 * fn_80039F0C, storing its return in dest->result. Same "spawn"-shaped
 * argument pattern as the other game/ForwardSpawnParamsN.c siblings.
 * Reached only through g_actorInitValueHandlers. True 100%. Graduated
 * out of the sweep pile.
 */
void MaybeForwardSpawnParams4(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_80039F0C(list[-5], *(f32 *) &list[-4], *(f32 *) &list[-3], *(f32 *) &list[-2], *(f32 *) &list[-1]);
}
