#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/BlizzardMonster.h"
#include "game/ArcSinPoly.h"
#include "game/GetReflectionAngle.h"


/**
 * @note Address: 0x801405A4
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Returns `kHalfPi - ArcSinPoly(x)`, i.e. `acos(x)` - a thin acos()
 * wrapper around ArcSinPoly's real arcsine minimax-polynomial
 * approximation. Its return value flows through as AxisAngleToMtx44's
 * `angle` argument at game/DrawItemListSetup.c's own call site.
 */
f32 GetReflectionAngle(f32 x) {
    return kHalfPi - ArcSinPoly(x);
}
