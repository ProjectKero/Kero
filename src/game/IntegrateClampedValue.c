#include <dolphin/types.h>
#include "game/IntegrateClampedValue.h"
#include "game/MTRandomFloat.h"
#include "game/SharedConstants.h"

/**
 * @note Address: 0x80137018
 * @note Size: 0xA0
 * @note Match: 100% (fuzzy)
 *
 * A generic "integrate then clamp" utility: unless `rate` is exactly zero
 * (skip integration entirely), adds `rate * MTRandomFloat` (an unlanded, no-argument f32 function - likely a
 * delta-time/time-scale getter) to `value`, then clamps the result to [min,
 * max]. Extremely widely used -
 */
f32 IntegrateClampedValue(f32 value, f32 rate, f32 min, f32 max) {
    f32 result = value;

    if (kZeroFloat != rate) {
        result += rate * MTRandomFloat();
    }
    if (result < min) {
        result = min;
    } else if (result > max) {
        result = max;
    }
    return result;
}
