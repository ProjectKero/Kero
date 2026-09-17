#include <dolphin/types.h>
#include "game/ArcSinPoly.h"

extern const f32 kHalfPi;

/**
 * @note Address: 0x801405A4
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Returns `kHalfPi - ArcSinPoly()`. Now that game/ArcSinPoly.c is
 * independently decompiled, this is CONFIRMED to be exactly
 * `kHalfPi - asin(x) == acos(x)`: `ArcSinPoly` is a real, standalone,
 * single-float-argument arcsine minimax-polynomial approximation, and
 * this function is a thin acos() wrapper around it. The "hidden
 * argument" convention this file's own `(void)` signature relies on
 * (real ABI passes `x` through f1 with no corresponding named C
 * parameter) is simply this wrapper forwarding its own caller's f1
 * value straight through to `ArcSinPoly`'s own real f1 argument
 * unmodified - there is no separate ATAN2-style 2-operand convention
 * here, `ArcSinPoly` itself takes exactly one float argument (see its
 * own doc comment). Confirmed sink: its return value flows straight
 * through as AxisAngleToMtx44's own `angle` argument at
 * game/DrawItemListSetup.c's own call site (see that file's own
 * writeup and game/AxisAngleToMtx44.c).
 */
f32 fn_801405A4(void) {
    return kHalfPi - ArcSinPoly();
}
