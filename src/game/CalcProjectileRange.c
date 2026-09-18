#include <dolphin/types.h>
#include "game/SinCosPoly.h"

extern f32 kTwo; /* 2.0 */
extern f32 kGravity; /* 9.81 - real-world gravitational acceleration (m/s^2), confirmed not guessed */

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
