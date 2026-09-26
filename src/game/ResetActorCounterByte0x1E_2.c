#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ActorCounterByte0x1E_2.h"

/**
 * @note Address: 0x80058440
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Byte-for-byte identical shape to
 * game/ResetLevelExitGlobalsGroupB.c's
 * MaybeResetActorCounterByte0x1EToOne_1, at a different address: sets
 * the actor's own extra-data +0x1E byte counter to 1, then returns
 * the new value.
 */
s32 MaybeResetActorCounterByte0x1EToOne_2(Actor *actor) {
    u8 *extraData = actor->extraData;
    extraData[0x1E] = 1;
    return extraData[0x1E];
}
