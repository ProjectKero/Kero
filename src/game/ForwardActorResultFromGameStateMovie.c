#include <dolphin/types.h>

/* Real signature is MaybeTestFlagBit1(u32 *ptr) (game/TestFlagBit1.c) -
 * see game/ForwardActorResultFromGameStateResults.c's own extern
 * declaration for why this call site's own s32 prototype is a real,
 * unfixable historical mismatch, not a bug. */
extern s32 MaybeTestFlagBit1(u32 value);

/**
 * @note Address: 0x8009DB04
 * @note Size: 0x28
 *
 * Confirmed caller is MaybeSetActorResultFromGameStateThunk
 * (game/SetActorResultFromGameStateThunk.c), invoked for
 * GAME_STATE_MOVIE. Tail-forwards MaybeTestFlagBit1's return value,
 * passing the s32 word at `lbl_8029C168+0x1C`. True 100%. Graduated
 * out of the sweep pile (split from the former sweep_8009DB04.c - its
 * unrelated sibling fn_8009DB2C, a movie sound-source-init routine,
 * stays in the sweep pile).
 */
s32 Thunk_8009DB04(void) {
    extern void *lbl_8029C168;
    return MaybeTestFlagBit1(*(u32 *) ((u8 *) lbl_8029C168 + 0x1C));
}
