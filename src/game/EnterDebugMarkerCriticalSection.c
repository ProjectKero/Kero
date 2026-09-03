#include <dolphin/types.h>
#include <dolphin/os.h>

extern s32 lbl_8029C710;
extern s16 lbl_8029C714;

/**
 * @note Address: 0x8011F0BC
 * @note Size: 0x30
 *
 * Disables interrupts (saving the prior state into lbl_8029C710) and
 * sets lbl_8029C714 to 1 - the same disable-and-flag shape as a
 * critical-section "enter" (compare game/SoundObjectSafeWrappers.c's
 * MaybeEnterSoundCriticalSection, a distinct function/pair of globals).
 * Sole confirmed caller is MaybeStartDebugMarker (game/DebugMarker.c),
 * which pairs this with a call to the (separate)
 * MaybeExitSoundCriticalSection on success - the two don't share
 * globals, so this is its own, debug-marker-specific critical section,
 * not literally the sound one. True 100%. Graduated out of the sweep
 * pile.
 */
void MaybeEnterDebugMarkerCriticalSection(void) {
    lbl_8029C710 = OSDisableInterrupts();
    lbl_8029C714 = 1;
}
