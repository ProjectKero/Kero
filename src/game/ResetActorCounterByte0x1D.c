#include <dolphin/types.h>

/**
 * @note Address: 0x800432D0
 * @note Size: 0x14
 *
 * Sets the actor's own extra-data +0x1D byte counter (same field the
 * game/ActorCounterByte0x1D_N.c cluster decrements/increments) to 1,
 * then returns the new value. No decompiled `bl` caller found yet -
 * real trigger unconfirmed, but the field/shape match is solid. True
 * 100%. Graduated out of the sweep pile.
 */
u8 MaybeResetActorCounterByte0x1DToOne(void *actor) {
    u8 *extraData = *(void **) ((u8 *) actor + 0x74);
    extraData[0x1D] = 1;
    return extraData[0x1D];
}
