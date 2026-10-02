#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ResetActorCounterByte0x1D.h"

/**
 * @note Address: 0x800432D0
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Sets the actor's own extra-data +0x1D byte counter (same field the
 * game/ActorCounterByte0x1D_N.c cluster decrements/increments) to 1,
 * then returns the new value. No decompiled `bl` caller found yet -
 * real trigger unconfirmed, but the field/shape match is solid.
 */
s32 ResetActorCounterByte0x1DToOne(Actor *target, Actor *mover, Vec *moverPos) {
    u8 *extraData = target->extraData;
    extraData[0x1D] = 1;
    return extraData[0x1D];
}
