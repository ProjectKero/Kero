#include <dolphin/types.h>
#include "game/ResetLevelExitGlobalsGroupB.h"
#include "game/Actor.h"

/**
 * @note Address: 0x8004DB48
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Resets 2 s32 globals (g_actorCode03KindOneCount/g_actorCode03KindTwoCount) to 0. Sole
 * confirmed caller is ResetLevelExitState (game/ResetLevelExitGlobals.c),
 * called unconditionally as the first step of ExitLevelState
 * (game/LevelStateExit.c). Real per-global meaning unconfirmed. True
 * 100%. Graduated out of the sweep pile (split from the former
 * sweep_8004DB48.c - its unrelated sibling
 * ResetActorCounterByte0x1EToOne_1 below already landed separately
 * before being re-fused here on address-contiguity grounds).
 */
void ResetLevelExitFlags(void) {
    g_actorCode03KindOneCount = 0;
    g_actorCode03KindTwoCount = 0;
}

/**
 * @note Address: 0x8004DB58
 * @note Size: 0x14
 * @note Match: 100.00% (fuzzy)
 *
 * Byte-for-byte identical shape to
 * game/ResetActorCounterByte0x1D.c's
 * ResetActorCounterByte0x1DToOne, at the actor extra-data byte
 * offset the game/ActorCounterByte0x1E_1.c and _2.c dec/inc pairs
 * operate on: sets the actor's own extra-data +0x1E byte counter to
 * 1, then returns the new value.
 */
s32 ResetActorCounterByte0x1EToOne_1(Actor *actor) {
    u8 *extraData = actor->extraData;
    extraData[0x1E] = 1;
    return extraData[0x1E];
}
