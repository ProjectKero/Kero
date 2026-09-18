#include <dolphin/types.h>
#include <dolphin/os.h>

extern u16 g_soundCriticalSectionRefCount; /* re-entrant nesting refcount */
extern BOOL g_soundCriticalSectionSavedInterrupts; /* saved OSDisableInterrupts() state */

/**
 * @note Address: 0x8011F120
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Classic re-entrant critical-section "enter" half: increments a shared
 * nesting refcount and, only on the outermost entry (refcount was 0),
 * disables interrupts and saves the previous state for the matching
 * ExitSoundCriticalSection to restore. Shares both globals with
 * game/ForceEnterSoundCriticalSection.c's ForceEnterSoundCriticalSection
 * (same two symbols) - that function enters the SAME lock in a non-reentrant
 * "reset refcount to 1" style instead of incrementing.
 */
void EnterSoundCriticalSection(void) {
    u16 count;
    u16 orig;

    count = g_soundCriticalSectionRefCount;
    orig = count & 0xffff;
    count = count + 1;
    g_soundCriticalSectionRefCount = count;
    if (orig == 0) {
        g_soundCriticalSectionSavedInterrupts = OSDisableInterrupts();
    }
}

/**
 * @note Address: 0x8011F0E8
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Matching "exit" half: decrements the shared nesting refcount and,
 * only once it reaches 0 (the outermost exit), restores interrupts to
 * the state EnterSoundCriticalSection saved.
 */
void ExitSoundCriticalSection(void) {
    u16 count;

    count = g_soundCriticalSectionRefCount;
    count -= 1;
    g_soundCriticalSectionRefCount = count;
    if (count == 0) {
        OSRestoreInterrupts(g_soundCriticalSectionSavedInterrupts);
    }
}
