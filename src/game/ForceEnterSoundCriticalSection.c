#include <dolphin/types.h>
#include <dolphin/os.h>

extern s32 lbl_8029C710;
extern s16 lbl_8029C714;

/**
 * @note Address: 0x8011F0BC
 * @note Size: 0x30
 *
 * Disables interrupts (saving the prior state into lbl_8029C710) and
 * sets lbl_8029C714 to 1. Renamed 2026-09-10 (was
 * MaybeEnterDebugMarkerCriticalSection, in game/
 * EnterDebugMarkerCriticalSection.c) - "DebugMarker" was never right:
 * lbl_8029C710/lbl_8029C714 are NOT distinct from
 * EnterSoundCriticalSection's own globals (game/
 * SoundCriticalSection.c) - ground-truth disasm of that function's
 * real address (0x8011F120) confirms it reads/writes these exact same
 * two symbols, just via increment/decrement instead of this function's
 * unconditional reset-to-1. This genuinely IS the same shared
 * refcounted sound critical section, entered here in a non-reentrant
 * "just force it to 1" style rather than properly incrementing - a
 * real, if slightly unusual, retail quirk, not two independent locks
 * or a separate "debug marker" subsystem. Sole confirmed caller is
 * MaybeStartDebugMarker (game/DebugMarker.c), which pairs THIS forced
 * entry with a normal call to the properly-named
 * ExitSoundCriticalSection on success - an Enter/Exit pair
 * previously split across two mismatched names was the original tell.
 * True 100%. Graduated out of the sweep pile.
 */
void ForceEnterSoundCriticalSection(void) {
    lbl_8029C710 = OSDisableInterrupts();
    lbl_8029C714 = 1;
}
