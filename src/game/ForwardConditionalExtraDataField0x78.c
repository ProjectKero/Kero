#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x80026E2C
 * @note Size: 0x28
 *
 * True 100%. Reached only through g_actorInitValueHandlers. Defaults
 * `dest->result` to -1; if `list[-1]`'s own +0x16 field (the same
 * ActorEventRecord-adjacent state field read elsewhere in this cluster)
 * equals 4, instead reads its extra-data buffer's (+0x74) own +0x78 u16
 * field. Graduated out of the sweep pile - shape confirmed against the
 * same extra-data-buffer cluster as game/GetActorExtraDataField.c.
 */
void MaybeForwardConditionalExtraDataField0x78(ActorEventRecord *dest, s32 *list) {
    void *actor = (void *) list[-1];

    dest->result = -1;
    if ((s32) *((u8 *) actor + 0x16) == 4) {
        void *extraData = *(void **) ((u8 *) actor + 0x74);
        dest->result = *(u16 *) ((u8 *) extraData + 0x78);
    }
}
