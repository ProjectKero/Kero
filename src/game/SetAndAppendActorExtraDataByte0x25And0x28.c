#include <dolphin/types.h>
#include "game/SetAndAppendActorExtraDataByte0x25And0x28.h"

/**
 * @note Address: 0x80049DA0
 * @note Size: 0x20
 *
 * Writes `value` to the actor's own extra-data +0x25 byte, then also
 * appends it to a byte array at +0x28, indexed by the byte counter at
 * +0x27 (which is incremented afterward). Real struct/field names
 * unconfirmed.
 */
void MaybeSetAndAppendActorExtraDataByte0x25And0x28(void *actor, s32 value) {
    u8 *extraData = *(void **) ((u8 *) actor + 0x74);
    u8 idx;

    extraData[0x25] = (u8) value;
    idx = extraData[0x27];
    extraData[0x27] = idx + 1;
    extraData[0x28 + idx] = (u8) value;
}
