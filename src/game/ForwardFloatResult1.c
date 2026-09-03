#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern f32 fn_8007D2F4(s32 a);

/**
 * @note Address: 0x8002D530
 * @note Size: 0x40
 *
 * Event-forwarder: calls the float-returning fn_8007D2F4 with a single
 * argSlot, truncating its result to s32 in dest->result. Reached only
 * through g_actorInitValueHandlers. True 100%. Graduated out of the
 * sweep pile.
 */
void MaybeForwardFloatResult1(ActorEventRecord *dest, s32 *list) {
    dest->result = (s32) fn_8007D2F4(list[-1]);
}
