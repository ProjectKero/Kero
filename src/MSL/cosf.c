#include <math.h>

/**
 * @note Address: 0x800FE9CC
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Thin f32-narrowing wrapper around cos().
 */
f32 cosf(f32 x) {
    return (f32) cos((f64) x);
}
