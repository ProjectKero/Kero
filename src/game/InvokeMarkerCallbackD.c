#include <dolphin/types.h>

#include "game/LevelExitSoundCategoryThunks.h" /* ForwardToSndFXStartEx's
                                         real canonical signature
                                         (s32,s32,s32) - see
                                         game/PlayUISound.c/
                                         game/LevelExitSoundCategoryThunks.c.
                                         Costs a real widening mask at
                                         this call site's own u16 param,
                                         flipping this file to
                                         NonMatching (retail's real
                                         bytes still get linked via the
                                         asm-override path either way). */

/**
 * @note Address: 0x800CC56C
 * @note Size: 0x28
 * @note Match: 73.50% (fuzzy)
 *
 * Sibling of ForwardToInvokeSoundFnWithCriticalSectionCategory0x40
 * (game/ForwardToInvokeSoundFnWithCriticalSectionCategory0x40.c): same
 * ForwardToSndFXStartEx(u16, u8, u8) target, but
 * with the fixed/forwarded argument roles swapped - here the middle
 * argument is the fixed 0x7F flags value (matching
 * PlaySfxAtPositionA/B's flags8) and the caller's own 2nd
 * argument is forwarded straight through as the 3rd slot instead of
 * being replaced by a constant.
 */
void PlaySfxPanned(u16 a, u8 c) {
    ForwardToSndFXStartEx(a, 0x7f, c);
}
