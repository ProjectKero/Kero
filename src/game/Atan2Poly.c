#include <dolphin/types.h>
#include "game/Atan2Poly.h"
#include "game/ArcTanPoly.h"
#include "game/fabsf.h"

extern const f32 kFloatPi; /* .sdata float, 3.14159274 - same shared constant family as kHalfPi/kFloatOne */
extern const f32 kHalfPi;  /* .sdata float, PI/2 - same shared constant game/GetReflectionAngle.c/game/ArcSinPoly.c use */

/**
 * @note Address: 0x80140690
 * @note Size: 0x100
 * @note Match: 72.42% (fuzzy)
 *
 * A real 2-argument `atan2(y, x)` (confirmed: the sole non-fog-curve
 * caller, game/ActorEventHandlers_8002C040.c's own
 * `OpApplyAxisAngleRotationToTaskSlots` neighbour, computes
 * `SinPoly(Atan2Poly(0.4575f, 3.2f))` and documents the result as
 * "the length of the (3.2, 0.4575) vector" - exactly
 * `sin(atan2(y,x)) == y/hypot(y,x)` for that y/x pair).
 *
 * Standard octant-reduction atan2: divides the smaller of `|y|`/`|x|`
 * by the larger (`swap` = `|y| > |x|`), gets the reduced ratio's
 * arctangent in `[0, pi/4]` via ArcTanPoly, then combines the 3 sign/
 * magnitude bits (`y`'s sign, `x`'s sign, `swap`) into an octant index
 * 0-7 and applies that octant's fixup (`+angle`, `-angle`,
 * `pi-angle`, `angle-pi`, `pi/2-angle`, `angle-pi/2`, `pi/2+angle`,
 * `-pi/2-angle`).
 *
 * NonMatching first cut: retail extracts the 2 sign bits and merges
 * them with the swap flag via raw `rlwinm`/`rlwimi` bit tricks into a
 * single index, then dispatches through a jump table
 * (`jumptable_8029BFA8`) - a `scope:local` symbol belonging to
 * retail's own original translation unit that this project's per-
 * function file split can't address from a different compiland (the
 * embedded-`ASM{}`/raw-`asm`-function forms this project otherwise
 * uses for paired-single math, see ArcSinPoly/SinCosPoly, can't
 * reference it either - confirmed via the compiler's own "illegal use
 * of label, can only use label difference" error). Written instead as
 * a plain `switch` on the same octant value; logic and every constant/
 * callee confirmed via disasm, but the codegen shape (a real MWCC-
 * generated jump table with its own address, not retail's) won't
 * byte-match. Real struct/parameter names beyond the confirmed y/x
 * order are as-is; first-time decompile, not yet diffed against
 * retail.
 */
f32 Atan2Poly(f32 y, f32 x) {
    f32 absY = fabsf(y);
    f32 absX = fabsf(x);
    s32 octant = (*(s32 *) &y < 0 ? 1 : 0) | (*(s32 *) &x < 0 ? 2 : 0);
    f32 ratio;
    f32 angle;

    if (absY > absX) {
        ratio = x / y;
        octant |= 4;
    } else {
        ratio = y / x;
    }
    angle = ArcTanPoly(fabsf(ratio), ratio);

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
    default:
        return -kHalfPi - angle;
    }
}
