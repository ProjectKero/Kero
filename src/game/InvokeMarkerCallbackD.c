#include <dolphin/types.h>

#include "game/LevelExitSoundCategoryThunks.h"
#include "game/InvokeMarkerCallbackD.h"

/**
 * @note Address: 0x800CC56C
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Sibling of ForwardToInvokeSoundFnWithCriticalSectionCategory0x40
 * (game/ForwardToInvokeSoundFnWithCriticalSectionCategory0x40.c): same
 * ForwardToSndFXStartEx target, but with the fixed/forwarded argument
 * roles swapped - here the middle argument is the fixed 0x7F flags
 * value (matching PlaySfxAtPositionA/B's flags8) and the caller's own
 * 2nd argument is forwarded straight through as the 3rd slot instead
 * of being replaced by a constant.
 */
void PlaySfxPanned(s32 a, s32 c) {
    ForwardToSndFXStartEx(a, 0x7f, c);
}
