#include <dolphin/types.h>

/**
 * @note Address: 0x8010B090
 * @note Size: 0x4
 *
 * Real no-op stub. Called (with no arguments) as the first step of
 * MaybeRunDebugMarkerCallback (game/DebugMarker.c), confirmed via that
 * file's own extern declaration and call site. True 100%. Graduated
 * out of the sweep pile.
 */
void Nop_8010B090(void) {
}
