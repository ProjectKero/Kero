#include <dolphin/types.h>

#include "game/InvokeMarkerCallbackE.h"
#include "game/LevelExitSoundCategoryThunks.h" /* see game/InvokeMarkerCallbackD.c's
                                         own comment - same real
                                         canonical signature/NonMatching
                                         flip reasoning. */

/**
 * @note Address: 0x800CC594
 * @note Size: 0x28
 * @note Match: 84.00% (fuzzy)
 *
 * Same ForwardToSndFXStartEx(u16, u8, u8) target as
 * ForwardToInvokeSoundFnWithCriticalSectionCategory0x40/PlaySfxPanned,
 * but BOTH the 2nd (0x7F) and 3rd (0x40) arguments are fixed constants
 * here - only the 1st argument is forwarded from the caller. Real
 * canonical return type is s32, not void: this is a genuine tail call
 * to ForwardToSndFXStartEx (itself s32-returning), and one real caller
 * (game/SoundTestStateCluster.c) reads the resulting r3 value - not a
 * phantom read, just this function's own true return value.
 */
s32 PlaySfx(u16 a) {
    return ForwardToSndFXStartEx(a, 0x7f, 0x40);
}
