#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x80025B60
 * @note Size: 0x14
 *
 * True 100%. Reached only through g_actorInitValueHandlers (see
 * game/ActorEventRecord.h) - `dest`/`list` are the real record/argSlots
 * pair. Reads `list[-1]`'s own extra-data buffer (`+0x74`, same field
 * game/AllocExtraBuffer.c manages) and forwards its `+0x7A` byte
 * (the same offset game/SetTargetIdAndFlag.c writes) into `dest->result`.
 * Graduated out of the sweep pile - shape/offsets confirmed against the
 * same extra-data-buffer cluster as game/GetActorExtraDataField.c.
 */
void MaybeForwardExtraDataStateByte0x7A(ActorEventRecord *dest, s32 *list) {
    void *actor = (void *) list[-1];
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    dest->result = *((u8 *) extraData + 0x7A);
}
