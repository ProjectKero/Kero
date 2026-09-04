#include <dolphin/types.h>
#include <dolphin/os.h>

extern u16 lbl_8029C714; /* re-entrant nesting refcount */
extern BOOL lbl_8029C710; /* saved OSDisableInterrupts() state */

/**
 * @note Address: 0x8011F120
 * @note Size: 0x38
 *
 * Classic re-entrant critical-section "enter" half: increments a
 * shared nesting refcount and, only on the outermost entry (refcount
 * was 0), disables interrupts and saves the previous state for the
 * matching MaybeExitSoundCriticalSection to restore. Shares
 * lbl_8029C710/lbl_8029C714 with game/EnterDebugMarkerCriticalSection.c's
 * MaybeEnterDebugMarkerCriticalSection (confirmed via ground-truth
 * disasm, same two symbols) - that function enters the SAME lock in a
 * non-reentrant "reset refcount to 1" style instead of incrementing.
 * TRUE 100% via raw_bytes_match - needed the pre-increment value's
 * zero-check masked through an explicit `& 0xffff` (matching retail's
 * `clrlwi.` record-form compare) rather than a plain `==0`, which
 * compiled to a separate `cmplwi` instead.
 */
void MaybeEnterSoundCriticalSection(void) {
    u16 count;
    u16 orig;

    count = lbl_8029C714;
    orig = count & 0xffff;
    count = count + 1;
    lbl_8029C714 = count;
    if (orig == 0) {
        lbl_8029C710 = OSDisableInterrupts();
    }
}

/**
 * @note Address: 0x8011F0E8
 * @note Size: 0x38
 *
 * Matching "exit" half: decrements the shared nesting refcount and,
 * only once it reaches 0 (the outermost exit), restores interrupts to
 * the state MaybeEnterSoundCriticalSection saved. TRUE 100% via
 * raw_bytes_match.
 */
void MaybeExitSoundCriticalSection(void) {
    u16 count;

    count = lbl_8029C714;
    count -= 1;
    lbl_8029C714 = count;
    if (count == 0) {
        OSRestoreInterrupts(lbl_8029C710);
    }
}
