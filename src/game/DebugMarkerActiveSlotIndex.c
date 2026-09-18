#include <dolphin/types.h>
#include "game/GetDebugMarkerActiveSlotIndex.h"

extern s8 lbl_8029C6E0;

/**
 * @note Address: 0x8011D538
 * @note Size: 0x8
 * @note Match: 100% (fuzzy)
 *
 * Setter for lbl_8029C6E0. Called once per debug-marker slot index (5
 * iterations, then a final call with 0) by
 * MaybeRunDebugMarkerCallback (game/DebugMarker.c), bracketing each
 * pass's own draw-helper calls.
 */
void SetDebugMarkerActiveSlotIndex(s8 slotIndex) {
    lbl_8029C6E0 = slotIndex;
}

/**
 * @note Address: 0x8011D540
 * @note Size: 0x8
 * @note Match: 100% (fuzzy)
 *
 * Getter for lbl_8029C6E0 (paired setter:
 * SetDebugMarkerActiveSlotIndex, immediately above).
 */
u8 GetDebugMarkerActiveSlotIndex(void) {
    return lbl_8029C6E0;
}
