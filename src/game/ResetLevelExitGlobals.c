#include <dolphin/types.h>
#include "game/ResetLevelExitGlobalsGroupA.h"
#include "game/ResetLevelExitGlobalsGroupB.h"


/**
 * @note Address: 0x80042700
 * @note Size: 0x28
 *
 * Calls fn_80086624 (game/ResetLevelExitGlobalsGroupA.c, resets 6 s32
 * globals) then fn_8004DB48 (game/ResetLevelExitGlobalsGroupB.c,
 * resets 2 more). Sole caller is MaybeExitLevelState
 * (game/LevelStateExit.c), called unconditionally as its very first
 * step. True 100%. Graduated out of the sweep pile.
 */
void fn_80042700(void) {
    fn_80086624();
    fn_8004DB48();
}
