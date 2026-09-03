#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x8002772C
 * @note Size: 0x28
 *
 * True 100%. Reached only through g_actorInitValueHandlers. Reads
 * `list[-1]`'s own extra-data buffer (+0x74) and forwards its +0x4 s32
 * field into dest->result, or 0 if the extra-data pointer is NULL - same
 * NULL-fallback shape as game/GetActorExtraDataField.c, offset +0x4
 * instead of +0x0/+0xBC. Graduated out of the sweep pile.
 */
void MaybeForwardExtraDataField0x4WithFallback(ActorEventRecord *dest, s32 *list) {
    void *actor = (void *) list[-1];
    void *extraData = *(void **) ((u8 *) actor + 0x74);

    if (extraData != NULL) {
        dest->result = *(s32 *) ((u8 *) extraData + 4);
    } else {
        dest->result = 0;
    }
}
