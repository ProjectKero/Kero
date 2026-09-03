#include <dolphin/types.h>

extern s8 lbl_8029C6E0;

/**
 * @note Address: 0x8011D538
 * @note Size: 0x8
 *
 * Setter for lbl_8029C6E0. Confirmed via game/DebugMarker.c's own
 * MaybeRunDebugMarkerCallback, which calls this once per debug-marker
 * slot index (5 iterations, then a final call with 0) bracketing each
 * pass's own draw-helper calls - real per-slot meaning of the stored
 * value beyond "currently active debug marker slot index" is
 * unconfirmed. True 100%. Graduated out of the sweep pile.
 */
void SetDebugMarkerActiveSlotIndex(s8 slotIndex) {
    lbl_8029C6E0 = slotIndex;
}

/**
 * @note Address: 0x8011D540
 * @note Size: 0x8
 *
 * Sibling getter for lbl_8029C6E0 (retail-contiguous, immediately
 * following SetDebugMarkerActiveSlotIndex above). No confirmed caller
 * found yet. True 100%.
 */
u8 GetDebugMarkerActiveSlotIndex(void) {
    return lbl_8029C6E0;
}
