#include <dolphin/types.h>
#include <string.h>
#include "game/ClearConfigStateHead.h"
#include "game/DolphinRuntimeState.h"


/**
 * @note Address: 0x80066F10
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Zeroes the first 0x14 of `lbl_80263D90`'s 0x18 real bytes, leaving its
 * own `+0x14` field untouched. Real incoming argument is unused.
 */
void ClearConfigStateHead(void) {
    memset(&lbl_80263D90, 0, 0x14);
}
