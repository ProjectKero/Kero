#include <dolphin/types.h>

/**
 * @note Address: 0x80051260
 * @note Size: 0xC
 *
 * Stores a f32 into the actor's own extra-data buffer
 * (*(void**)((u8*)actor+0x74)) at +0x68. Same single-field-setter shape
 * as the many confirmed game/SetActorExtraData*Field*.c siblings. No
 * decompiled `bl` caller found yet - real field meaning unconfirmed
 * beyond the offset/width. True 100%. Graduated out of the sweep pile.
 */
void MaybeSetActorExtraDataFloatField0x68(void *actor, f32 value) {
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    *(f32 *) ((u8 *) extraData + 0x68) = value;
}
