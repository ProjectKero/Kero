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
 * MaybeResetActorCounterByte0x1EToOne_1 below already landed separately
 * before being re-fused here on address-contiguity grounds).
 */
void fn_8004DB48(void) {
    lbl_8029C0B4 = 0;
    lbl_8029C0B0 = 0;
}

/**
 * @note Address: 0x8004DB58
 * @note Size: 0x14
 *
 * Byte-for-byte identical shape to
 * game/ResetActorCounterByte0x1D.c's MaybeResetActorCounterByte0x1DToOne,
 * at the actor extra-data byte offset the game/ActorCounterByte0x1E_1.c
 * and _2.c dec/inc pairs operate on: sets the actor's own extra-data +0x1E byte
 * counter to 1, then returns the new value. No decompiled `bl` caller
 * found yet. True 100%. Graduated out of the sweep pile.
 */
u8 MaybeResetActorCounterByte0x1EToOne_1(void *actor) {
    u8 *extraData = *(void **) ((u8 *) actor + 0x74);
    extraData[0x1E] = 1;
    return extraData[0x1E];
}
