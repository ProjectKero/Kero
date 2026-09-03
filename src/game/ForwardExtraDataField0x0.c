#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x800291BC
 * @note Size: 0x14
 *
 * True 100%. Reached only through g_actorInitValueHandlers. Reads
 * `list[-1]`'s own extra-data buffer (+0x74) and forwards its first word
 * into dest->result, unconditionally (no NULL fallback, unlike the
 * sibling game/GetActorExtraDataField.c which is the same +0x0 read but
 * with a NULL check). Graduated out of the sweep pile.
 */
void MaybeForwardExtraDataField0x0(ActorEventRecord *dest, s32 *list) {
    void *actor = (void *) list[-1];
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    dest->result = *(s32 *) extraData;
}
