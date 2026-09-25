#include <dolphin/types.h>

extern BOOL MaybeTestFlagBit1(u32 *ptr);

/**
 * @note Address: 0x8006F76C
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Confirmed caller is OpSetActorResultFromGameStateThunk
 * (game/SetActorResultFromGameStateThunk.c), invoked for
 * GAME_STATE_RESULTS. Tail-forwards MaybeTestFlagBit1's return value,
 * passing the s32 word at `lbl_8029C0D8+0x13CC`.
 */
s32 ForwardToMaybeTestFlagBit1ForGameStateResults(void) {
    extern void *lbl_8029C0D8;
    return MaybeTestFlagBit1(*(u32 **) ((u8 *) lbl_8029C0D8 + 0x13CC));
}
