#include <dolphin/types.h>

extern s32 lbl_8029C0B0;
extern s32 lbl_8029C0B4;

/**
 * @note Address: 0x8004DB48
 * @note Size: 0x14
 *
 * Resets 2 s32 globals (lbl_8029C0B4/lbl_8029C0B0) to 0. Sole
 * confirmed caller is fn_80042700 (game/ResetLevelExitGlobals.c),
 * called unconditionally as the first step of MaybeExitLevelState
 * (game/LevelStateExit.c). Real per-global meaning unconfirmed. True
 * 100%. Graduated out of the sweep pile (split from the former
 * sweep_8004DB48.c - its unrelated sibling
 * MaybeResetActorCounterByte0x1EToOne_1 already landed separately as
 * game/ResetActorCounterByte0x1E_1.c).
 */
void fn_8004DB48(void) {
    lbl_8029C0B4 = 0;
    lbl_8029C0B0 = 0;
}
