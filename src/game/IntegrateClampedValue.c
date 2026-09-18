#include <dolphin/types.h>
#include "game/fn_80141044.h"


/* Real .sdata2 float constant, raw bits 0x19C161D5 (~2.0e-23) - an
 * unusual, likely deliberately-chosen sentinel value (denormal-range
 * floats rarely occur naturally, making them a common "flag" trick),
 * compared bit-for-value against `rate` below to skip integration
 * entirely. Real meaning/name unconfirmed. */
extern const f32 kIntegrateRateZero;

/**
 * @note Address: 0x80137018
 * @note Size: 0xA0
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly,
 * including the real `fmadds` combined multiply-add and the ordered
 * `fcmpo` clamp comparisons). A generic "integrate then clamp" utility:
 * unless `rate` exactly equals the kIntegrateRateZero sentinel (skip
 * integration entirely), adds `rate * fn_80141044()` (an unlanded,
 * no-argument f32 function - likely a delta-time/time-scale getter) to
 * `value`, then clamps the result to [min, max]. Extremely widely used
 * - 52 direct `bl` callers found, scattered across a huge address
 * range - a shared, subsystem-agnostic utility.
 */
f32 MaybeIntegrateClampedValue(f32 value, f32 rate, f32 min, f32 max) {
    f32 result = value;

    if (kIntegrateRateZero != rate) {
        result += rate * fn_80141044();
    }
    if (result < min) {
        result = min;
    } else if (result > max) {
        result = max;
    }
    return result;
}
