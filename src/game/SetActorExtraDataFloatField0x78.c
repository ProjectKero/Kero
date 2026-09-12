#include <dolphin/types.h>

/**
 * @note Address: 0x800353CC
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Stores a f32 into the actor's own extra-data buffer
 * (*(void**)((u8*)actor+0x74)) at +0x78. Same single-field-setter
 * shape as the many confirmed game/SetActorExtraData*Field*.c
 * siblings.
 */
void MaybeSetActorExtraDataFloatField0x78(void *actor, f32 value) {
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    *(f32 *) ((u8 *) extraData + 0x78) = value;
}
