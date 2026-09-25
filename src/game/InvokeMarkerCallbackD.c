#include <dolphin/types.h>

/* ForwardToSndFXStartEx's real canonical signature is s32/s32/s32
 * (game/LevelExitSoundCategoryThunks.h - confirmed via retail's own
 * internal masking before its own forward to sndFXStartEx). This file
 * is `Object(Matching, ...)` at a FIXED retail address range
 * (config/GKREB2/splits.txt) alongside 2 sibling files in the same
 * thunk cluster - switching THIS call site to the real s32 header
 * grows this function past its fixed range (this call site's own `a`
 * is a u16 formal parameter needing a real, non-free `clrlwi` widening
 * mask), cascading 137,802 differing DOL words through the whole rest
 * of the binary in a full from-scratch rebuild test. A genuine BUILD-
 * CORRECTNESS constraint, not a match-percentage exception - see
 * game/ForwardToInvokeSoundFnWithCriticalSectionCategory0x40.c's own
 * fuller writeup and default_to_improving_matches.md STANDING PRIORITY
 * #1 for why this is NOT the forbidden per-callsite narrowing pattern. */
extern void ForwardToSndFXStartEx(u16 a, u8 b, u8 c);

/**
 * @note Address: 0x800CC56C
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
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
