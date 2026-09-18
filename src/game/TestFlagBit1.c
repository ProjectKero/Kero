#include <dolphin/types.h>

/**
 * @note Address: 0x8008ADFC
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Tests bit 1 of the u32 word pointed to by `ptr` (returns 0 or 1).
 * Confirmed callers are game/ForwardActorResultFromGameStateResults.c's
 * ForwardToMaybeTestFlagBit1ForGameStateResults and game/ForwardActorResultFromGameStateSaveScreen.c's
 * ForwardToMaybeTestFlagBit1ForGameStateSaveScreen, each testing a different struct's own word - real
 * struct/field meaning unconfirmed. True 100%. Graduated out of the
 * sweep pile (split from the former sweep_8008ADFC.c - its unrelated
 * siblings fn_8008AE08/AE10/AE18/AE20/AE28 stay in the sweep pile).
 */
BOOL MaybeTestFlagBit1(u32 *ptr) {
    return ((u32) *ptr >> 1U) & 1;
}
