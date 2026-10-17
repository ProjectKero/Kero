#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/BlizzardMonster.h"
#include "game/TrigPoly.h"
#include "game/GetReflectionAngle.h"


/**
 * @note Address: 0x801405A4
 * @note Size: 0x14
 * @note Match: 100%
 */
f32 GetReflectionAngle(f32 x) {
    return kHalfPi - ArcSinPoly(x);
}
