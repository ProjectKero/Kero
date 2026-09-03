#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 fn_8005517C(s32 a, s32 b);

/**
 * @note Address: 0x8002B608
 * @note Size: 0x38
 *
 * Event-forwarder: forwards 2 argSlots values into fn_8005517C, storing
 * its return in dest->result. Reached only through
 * g_actorInitValueHandlers. True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardTwoValuesResult2(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_8005517C(list[-2], list[-1]);
}
