#include <dolphin/types.h>

/* Real signature is MaybeTestFlagBit1(u32 *ptr) (game/TestFlagBit1.c) -
 * this call site instead reads the s32 VALUE stored at
 * lbl_8029C0D8+0x13CC and passes that value straight through in r3 (a
 * real historical prototype mismatch: whatever that value is, the
 * callee re-interprets it as a pointer and dereferences it again). Not
 * fixable by "correcting" this declaration without changing this call
 * site's own codegen. */
extern s32 MaybeTestFlagBit1(u32 value);

/**
 * @note Address: 0x8006F76C
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Confirmed caller is OpSetActorResultFromGameStateThunk
 * (game/SetActorResultFromGameStateThunk.c), invoked for
 * GAME_STATE_RESULTS. Tail-forwards MaybeTestFlagBit1's return value,
 * passing the s32 word at `lbl_8029C0D8+0x13CC`.
 */
s32 ForwardToMaybeTestFlagBit1ForGameStateResults(void) {
    extern void *lbl_8029C0D8;
    return MaybeTestFlagBit1(*(u32 *) ((u8 *) lbl_8029C0D8 + 0x13CC));
}
