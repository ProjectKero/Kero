#include <dolphin/types.h>

/**
 * @note Address: 0x80058440
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Byte-for-byte identical shape to
 * game/ResetActorCounterByte0x1E_1.c's
 * MaybeResetActorCounterByte0x1EToOne_1, at a different address: sets
 * the actor's own extra-data +0x1E byte counter to 1, then returns
 * the new value.
 */
u8 MaybeResetActorCounterByte0x1EToOne_2(void *actor) {
    u8 *extraData = *(void **) ((u8 *) actor + 0x74);
    extraData[0x1E] = 1;
    return extraData[0x1E];
}
