#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern f32 MaybeGetActorExtraDataFloatField0x2C(s32 actor);

/**
 * @note Address: 0x8002D530
 * @note Size: 0x40
 *
 * Event-forwarder: calls MaybeGetActorExtraDataFloatField0x2C
 * (game/GetActorExtraDataFloatField0x2C.c) with a single argSlot,
 * truncating its result to s32 in dest->result. Reached only through
 * g_actorInitValueHandlers. True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardFloatResult1(ActorEventRecord *dest, s32 *list) {
    dest->result = (s32) MaybeGetActorExtraDataFloatField0x2C(list[-1]);
}
