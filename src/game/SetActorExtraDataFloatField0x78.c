#include <dolphin/types.h>
#include "game/Actor.h"

/**
 * @note Address: 0x800353CC
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Stores a f32 into the actor's own extra-data buffer at +0x78. Same
 * single-field-setter shape as the many confirmed
 * game/SetActorExtraData*Field*.c siblings.
 */
void SetActorExtraDataFloatField0x78(void *actor, f32 value) {
    void *extraData = ((Actor *) actor)->extraData;
    *(f32 *) ((u8 *) extraData + 0x78) = value;
}
