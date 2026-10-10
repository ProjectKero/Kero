#include <dolphin/types.h>
#include "game/ResetLevelExitGlobalsGroupB.h"
#include "game/Fly.h"
#include "game/Actor.h"

/**
 * @note Address: 0x8004DB58
 * @note Size: 0x14
 * @note Match: 100.00% (fuzzy)
 *
 * Sets the actor's extra-data +0x1E byte to 1 and returns it.
 */
s32 MarkMammothEventTouched(Actor *actor) {
    u8 *extraData = actor->extraData;
    extraData[0x1E] = 1;
    return extraData[0x1E];
}

/**
 * @note Address: 0x8004DB48
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Resets 2 s32 globals (g_flyKind1Count/g_flyKind2Count) to 0. Sole
 * confirmed caller is ResetLevelExitState (game/ResetLevelExitGlobals.c),
 * called unconditionally as the first step of ExitLevelState
 * (LevelStateExit). Real per-global meaning unconfirmed. True
 * 100%. Graduated out of the sweep pile (split from the former
 * sweep_8004DB48.c - its unrelated sibling
 * MarkMammothEventTouched below already landed separately
 * before being re-fused here on address-contiguity grounds).
 */
void ResetFlyKindCounts(void) {
    g_flyKind1Count = 0;
    g_flyKind2Count = 0;
}
