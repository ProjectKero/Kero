#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 fn_8004E184(s32 a, s32 b, s32 c);

/**
 * @note Address: 0x8002B9E0
 * @note Size: 0x40
 *
 * Event-forwarder: forwards 3 argSlots values into fn_8004E184, storing
 * its return in dest->result. Reached only through
 * g_actorInitValueHandlers. True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardThreeValuesResult1(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_8004E184(list[-3], list[-2], list[-1]);
}
