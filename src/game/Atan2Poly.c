#include <dolphin/types.h>
#include "game/Atan2Poly.h"
#include "game/ArcTanPoly.h"
#include "game/fabsf.h"

extern const f32 kFloatPi; /* .sdata float, 3.14159274 - same shared constant family as kHalfPi/kFloatOne */
extern const f32 kHalfPi;  /* .sdata float, PI/2 - same shared constant game/GetReflectionAngle.c/game/ArcSinPoly.c use */

/**
 * @note Address: 0x80140690
 * @note Size: 0x100
 * @note Match: 68.30% (fuzzy)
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
 * NonMatching: retail's own jump table (`jumptable_8029BFA8`) is
 * `scope:local` to its original translation unit - the embedded-
 * `ASM{}`/raw-`asm`-function forms this project otherwise uses for
 * paired-single math (ArcSinPoly/SinCosPoly) can't reference it
 * either (compiler rejects it: "illegal use of label, can only use
 * label difference"), so the dispatch is a plain C `switch` instead.
 * Per kero_switch_jumptable_ceiling_is_fixable, an unsigned (`u32`)
 * controlling expression plus an explicit dense `case 7:` (not
 * `default:`) got every case body byte-identical to retail and the
 * bounds check itself matching (`cmplwi r31, 0x7`) - down from 49/70
 * to 37/73 raw instruction mismatches. The entire remaining gap is
 * the jump table's own address form: retail's compiled table lives
 * in `.sdata` (1-instruction `li ...@sda21`), ours in `.data`
 * (2-instruction `lis`/`addi`) even though dtk auto-claimed the
 * matching `.sdata` range in splits.txt for this file; an explicit
 * `-sdata 32` override (matching the table's real 0x20-byte size)
 * made no difference, so MWCC's switch-table placement isn't driven
 * by the same threshold as scalar/array data - not yet resolved.
 * Real struct/parameter names beyond the confirmed y/x order are as-
 * is; first-time decompile.
 */
f32 Atan2Poly(f32 y, f32 x) {
    f32 absY = fabsf(y);
    f32 absX = fabsf(x);
    u32 octant = (*(s32 *) &y < 0 ? 1 : 0) | (*(s32 *) &x < 0 ? 2 : 0);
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
    case 7:
        return -kHalfPi - angle;
    }
    return angle;
}
