#include <dolphin/types.h>
#include "game/SinCosPoly.h"
#include "game/CalcProjectileRange.h"
#include "game/FastSqrt.h"
#include "game/fabsf.h"

extern const f32 kTwo; /* 2.0 */
extern const f32 kGravity; /* 9.81 - real-world gravitational acceleration (m/s^2), confirmed not guessed */
extern const f32 lbl_8029D278; /* 1.0f */
extern const f32 lbl_8029D2A8; /* smallest usable sin * cos */

/**
 * @note Address: 0x80041998
 * @note Size: 0x7C
 * @note Match: 100% (fuzzy)
 *
 * The classic projectile range formula `R = v^2 * sin(2*theta) / g`
 * (here expressed as `2*v^2*sin(-theta)*cos(-theta) / (g*divisor)`,
 * algebraically identical since `2*sin(x)*cos(x) = sin(2x)`).
 * `speed`/`angle` are the launch parameters; `kGravity` is Earth
 * gravity (9.81 m/s^2); `divisor` is a power/drag scale distinct from
 * gravity.
 */
f32 CalcProjectileRange(f32 speed, f32 angle, f32 divisor) {
    f32 sinValue;
    f32 cosValue;

    SinCosPoly(&sinValue, &cosValue, -angle);

    return (cosValue * (sinValue * (kTwo * (speed * speed)))) / (kGravity * divisor);
}

/**
 * @note Address: 0x80041A14
 * @note Size: 0xF4
 *
 * The inverse of CalcProjectileRange: the launch speed that carries a
 * projectile `range` at `angle`, `sqrt(g * range * divisor / sin(2 * -angle))`.
 * Returns 1.0f for (near-)horizontal or vertical angles, where no speed
 * works.
 */
f32 CalcProjectileSpeed(f32 range, f32 angle, f32 divisor) {
    f32 sinValue;
    f32 cosValue;

    SinCosPoly(&sinValue, &cosValue, -angle);
    if (fabsf(sinValue * cosValue) < lbl_8029D2A8) {
        return lbl_8029D278;
    }
    {
        f32 numerator = kGravity * range;
        f32 twoSin = kTwo * sinValue;

        return FastSqrt((numerator * divisor) / (twoSin * cosValue));
    }
}
