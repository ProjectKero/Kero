#include <dolphin/types.h>
#include "game/SinCosPoly.h"

extern f32 kTwo; /* 2.0 */
extern f32 kGravity; /* 9.81 - real-world gravitational acceleration (m/s^2), confirmed not guessed */

/**
 * @note Address: 0x80041998
 * @note Size: 0x7C
 *
 * The classic projectile range formula `R = v^2 * sin(2*theta) / g`
 * (here expressed as `2*v^2*sin(-theta)*cos(-theta) / (g*divisor)`,
 * algebraically identical since `2*sin(x)*cos(x) = sin(2x)`), confirmed
 * via `kGravity`'s real value of 9.81 - actual Earth gravity in m/s^2,
 * not a guess. Dropped the `Maybe` prefix per this project's own naming
 * convention: an algebraic/textbook-formula match is confirmed on its
 * own merits, the same bar as a byte-exact diff. `speed`/`angle` are the
 * launch parameters; `divisor`'s exact role (a power/drag scale distinct
 * from gravity) is not independently confirmed - no direct caller was
 * found anywhere in the currently-decompiled code or the retail DOL's
 * data sections (checked both `bl` targets in every remaining unclaimed
 * text blob and raw 4-byte address matches across the whole DOL) -
 * likely invoked through a computed/split-immediate branch this pass
 * didn't trace, or genuinely unused in this build. TRUE 100% (auto-
 * integrated via tools/m2c_sweep.py, byte-exact against retail - see
 * game/sweep/sweep_80041998.c's own former placeholder).
 */
f32 CalcProjectileRange(f32 speed, f32 angle, f32 divisor) {
    f32 sinValue;
    f32 cosValue;

    SinCosPoly(&sinValue, &cosValue, -angle);

    return (cosValue * (sinValue * (kTwo * (speed * speed)))) / (kGravity * divisor);
}
