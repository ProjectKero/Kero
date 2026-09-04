#include <dolphin/types.h>
#include "game/fn_801405CC.h"

extern const f32 kHalfPi;

/**
 * @note Address: 0x801405A4
 * @note Size: 0x14
 *
 * Returns `kHalfPi - fn_801405CC()` (fn_801405CC not
 * independently decompiled). Confirmed sink: its return value flows
 * straight through as AxisAngleToMtx44's own `angle` argument at
 * game/DrawItemListSetup.c's own call site (see that file's own
 * writeup and game/AxisAngleToMtx44.c). True 100%. Graduated out of
 * the sweep pile.
 */
f32 fn_801405A4(void) {
    return kHalfPi - fn_801405CC();
}
