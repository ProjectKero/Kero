#include <dolphin/types.h>
#include "game/Nop_800EED08.h"

/**
 * @note Address: 0x800EED08
 * @note Size: 0x4
 *
 * Real no-op stub. Confirmed caller is __GXSetDirtyState
 * (src/dolphin/gx/GXGeometry.c), called when dirtyState bit 2 is set -
 * a genuinely no-op dirty-state stage in retail. True 100%. Graduated
 * out of the sweep pile.
 */
void Nop_800EED08(void) {
}
