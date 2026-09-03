#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x8002CF84
 * @note Size: 0x24
 *
 * Event-forwarder: reads the actor's own +0x2C float field (list[-1] is
 * the actor pointer) into dest->result, truncated to s32. Reached only
 * through g_actorInitValueHandlers. True 100%. Graduated out of the
 * sweep pile.
 */
void MaybeForwardExtraDataFloatField0x2C(ActorEventRecord *dest, s32 *list) {
    void *actor = (void *) list[-1];
    dest->result = (s32) *(f32 *) ((u8 *) actor + 0x2C);
}
