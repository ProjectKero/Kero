#include <math.h>

/**
 * @note Address: 0x800FE9CC
 * @note Size: 0x24
 *
 * Thin f32-narrowing wrapper around cos(). True 100%. Graduated out of
 * the sweep pile.
 */
f32 cosf(f32 x) {
    return (f32) cos((f64) x);
}
