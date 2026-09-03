#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x80029950
 * @note Size: 0x14
 *
 * True 100%. Reached only through g_actorInitValueHandlers. Extracts a
 * 10-bit field (bits 6-15) out of `list[-1]`'s own +0x1A u16 field into
 * dest->result. Graduated out of the sweep pile - real meaning of the
 * 10-bit sub-field unconfirmed.
 */
void MaybeForwardActorField0x1ABits(ActorEventRecord *dest, s32 *list) {
    void *actor = (void *) list[-1];
    dest->result = (*(u16 *) ((u8 *) actor + 0x1A) >> 6) & 0x3FF;
}
