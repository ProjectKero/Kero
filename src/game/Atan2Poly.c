#include <dolphin/types.h>
#include "game/Atan2Poly.h"
#include "game/ArcTanPoly.h"
#include "game/fabsf.h"

extern const f32 kFloatPi; /* .sdata float, 3.14159274 - same shared constant family as kHalfPi/kFloatOne */
extern const f32 kHalfPi;  /* .sdata float, PI/2 - same shared constant game/GetReflectionAngle.c/game/ArcSinPoly.c use */

/**
 * @note Address: 0x80140690
 * @note Size: 0x100
 * @note Match: 65.14% (fuzzy)
 *
 * A real 2-argument `atan2(y, x)` (confirmed: the sole non-fog-curve
 * caller, game/ActorEventHandlers_8002C040.c's own
 * `OpApplyAxisAngleRotationToTaskSlots` neighbour, computes
 * `SinPoly(Atan2Poly(0.4575f, 3.2f))` and documents the result as
 * "the length of the (3.2, 0.4575) vector" - exactly
 * `sin(atan2(y,x)) == y/hypot(y,x)` for that y/x pair).
 *
 * Standard octant-reduction atan2: divides the smaller of `|y|`/`|x|`
 * by the larger (swapped when `|y| > |x|`), gets the reduced ratio's
 * arctangent in `[0, pi/4]` via ArcTanPoly, then combines the 3 sign/
 * magnitude bits (`y`'s sign, `x`'s sign, `swap`) into an octant index
 * 0-7 and applies that octant's fixup (`+angle`, `-angle`,
 * `pi-angle`, `angle-pi`, `pi/2-angle`, `angle-pi/2`, `pi/2+angle`,
 * `-pi/2-angle`).
 *
 * NonMatching: two things not yet reproduced. Retail rounds both
 * arguments with frsp on entry, as if they arrived as doubles, while
 * every caller passes floats (lfs) - an f64 parameter list reproduces
 * the frsp but makes callers pass double constants, so the one f32
 * signature stays. And retail's switch table lives in .sdata
 * (jumptable_8029BFA8, `li ...@sda21`) where ours goes to .data; an
 * explicit -sdata 32 didn't move it. The octant bits and the per-branch
 * ArcTanPoly calls follow retail.
 */
f32 Atan2Poly(f32 y, f32 x) {
    f32 absY = fabsf(y);
    f32 absX = fabsf(x);
    u32 octant = (*(u32 *) &y >> 31) | ((*(u32 *) &x >> 30) & 2);
    f32 angle;

    if (absY <= absX) {
        angle = ArcTanPoly(fabsf(y / x));
    } else {
        f32 ratio = x / y;

        octant |= 4;
        angle = ArcTanPoly(fabsf(ratio));
    }

    switch (octant) {
    case 0:
        return angle;
    case 1:
        return -angle;
    case 2:
        return kFloatPi - angle;
    case 3:
        return angle - kFloatPi;
    case 4:
        return kHalfPi - angle;
    case 5:
        return angle - kHalfPi;
    case 6:
        return kHalfPi + angle;
    case 7:
        return -kHalfPi - angle;
    }
    return angle;
}
