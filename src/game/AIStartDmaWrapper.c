#include <dolphin/types.h>
#include <dolphin/ai.h>

/**
 * @note Address: 0x8011EEF0
 * @note Size: 0x20
 *
 * Transparent AIStartDMA() wrapper. Confirmed sole caller is
 * MaybeStartDebugMarker (game/DebugMarker.c), called on success as the
 * final step after arming the debug-marker callback. True 100%.
 * Graduated out of the sweep pile.
 */
void Thunk_8011EEF0(void) {
    AIStartDMA();
}
