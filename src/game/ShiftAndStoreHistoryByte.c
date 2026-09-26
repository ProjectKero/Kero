#include <dolphin/types.h>
#include "game/ConfigureSoundSource.h"


/**
 * @note Address: 0x8006FF98
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Shifts lbl_8029C0D8's own +0x0 byte into +0x1 (a 1-deep "previous
 * value" history slot), stores the new value's low byte into +0x0, and
 * resets +0x2 to 0 (a counter/timer, real purpose unconfirmed).
 */
void ShiftAndStoreHistoryByte(s32 value) {
    u8 *ctx = (u8 *) lbl_8029C0D8;

    ctx[1] = ctx[0];
    ctx[0] = (u8) value;
    ctx[2] = 0;
}
