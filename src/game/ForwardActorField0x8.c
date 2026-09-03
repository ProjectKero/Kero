#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x800298B8
 * @note Size: 0x10
 *
 * True 100%. Reached only through g_actorInitValueHandlers. Forwards
 * `list[-1]`'s own +0x8 s32 field directly into dest->result - notably
 * reads the actor pointer itself, NOT its extra-data buffer (+0x74) like
 * most siblings in this cluster (its m2c-guessed name kept the
 * "ExtraDataField" label from that family even though this one bypasses
 * the +0x74 indirection). Graduated out of the sweep pile.
 */
void MaybeForwardExtraDataField0x8(ActorEventRecord *dest, s32 *list) {
    void *actor = (void *) list[-1];
    dest->result = *(s32 *) ((u8 *) actor + 8);
}
