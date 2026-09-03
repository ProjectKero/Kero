#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x80028E84
 * @note Size: 0x18
 *
 * True 100%. Reached only through g_actorInitValueHandlers. Reads
 * `list[-1]`'s own extra-data buffer (+0x74) and extracts bit 0xD of its
 * +6 u16 flags field into dest->result - the same +6 flags word other
 * confirmed handlers in this cluster clear/set (see
 * game/SetActorExtraDataFloatField0xC.c's 0x2000 bit, one bit higher).
 * Graduated out of the sweep pile.
 */
void MaybeForwardExtraDataField0x6Bit(ActorEventRecord *dest, s32 *list) {
    void *actor = (void *) list[-1];
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    dest->result = (*(u16 *) ((u8 *) extraData + 6) >> 0xD) & 1;
}
