#include <dolphin/types.h>

/**
 * @note Address: 0x80143558
 * @note Size: 0x18
 * @note Match: 100% (fuzzy)
 *
 * Real math confirmed via the retail literal-pool constants: kHermiteTwo
 * = 2.0f and kHermiteThree = 3.0f (extracted directly from the DOL's
 * .sdata2). Substituting those in:
 *   -((2*t) - 3) * t^2  =  (3 - 2t) * t^2  =  3t^2 - 2t^3
 * which is exactly the standard cubic Hermite/smoothstep "arrival" weight
 * h01(t) = -2t^3 + 3t^2 (equivalently smoothstep(t) unclamped). This is
 * the same expression GetHermiteBasis below computes as its own out[1] -
 * this standalone entry point just returns that one weight without the
 * other 3, for callers that only need it. 13 call sites found across 7
 * still-undecompiled functions (0x8004443C/0x8004484C/0x800451D4/
 * 0x8004588C/0x800459BC/0x80083E94), consistent with a small generic
 * math utility used throughout gameplay/eased-motion code, not a
 * one-off. Real name unconfirmed beyond the math itself.
 */
f32 GetHermiteWeight01(f32 t) {
    extern const f32 kHermiteTwo;
    extern const f32 kHermiteThree;

    return -((kHermiteTwo * t) - kHermiteThree) * (t * t);
}

/**
 * @note Address: 0x80143570
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Computes all 4 cubic Hermite spline basis weights for parameter t,
 * confirmed via the retail literal-pool constants (kHermiteOne = 1.0f,
 * kHermiteThree = 3.0f):
 *   t2 = t*t, t3 = t*t2
 *   out[0] = 1 - (3*t2 - 2*t3)      = 2t^3 - 3t^2 + 1        = h00(t)
 *   out[1] =     (3*t2 - 2*t3)      = -2t^3 + 3t^2           = h01(t)
 *   out[2] = t + (t3 - t2) - t2     = t^3 - 2t^2 + t         = h10(t)
 *   out[3] = t3 - t2                = t^3 - t^2              = h11(t)
 * which are exactly the textbook cubic Hermite basis functions (h00/h01
 * scale the two endpoint positions, h10/h11 scale the two endpoint
 * tangents). out[1] is computed with the identical expression as
 * GetHermiteWeight01 above. Sole caller found: 0x80139a40 (inside
 * still-undecompiled fn_801397D0). Real name/caller usage unconfirmed
 * beyond the math itself.
 */
void GetHermiteBasis(f32 *out, f32 t) {
    extern const f32 kHermiteOne;
    extern const f32 kHermiteThree;

    f32 h11;
    f32 t2;
    f32 t3;
    f32 h01;

    t2 = t * t;
    t3 = t * t2;
    h11 = t3 - t2;
    h01 = ((kHermiteThree * t2) - t3) - t3;
    out[0] = (f32) (kHermiteOne - h01);
    out[1] = h01;
    out[2] = (f32) (t + (h11 - t2));
    out[3] = h11;
}
