#include <dolphin/types.h>

/**
 * @note Address: 0x8008ADFC
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Tests bit 1 of the u32 word pointed to by `ptr` (returns 0 or 1). Confirmed
 * callers are game/ForwardActorResultFromGameStateResults.c's Thunk_8006F76C
 * and game/ForwardActorResultFromGameStateSaveScreen.c's Thunk_8009DB04, each
 * testing a different struct's own word - real struct/field meaning
 * unconfirmed.
 */
BOOL MaybeTestFlagBit1(u32 *ptr) {
    return ((u32) *ptr >> 1U) & 1;
}
