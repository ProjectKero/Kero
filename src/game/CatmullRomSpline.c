#include <dolphin/types.h>
#include "game/EvaluateLoopingCatmullRomSpline.h"
#include "game/FloatSplitUtil.h"
#include "game/PsVec.h"

extern const f32 lbl_802A00A0; /* -0.5f */
extern const f32 lbl_802A00A4; /* 0.5f */
extern const f32 kHermiteOne;  /* 1.0f */
extern const f32 lbl_802A00AC; /* 2.5f */
extern const f32 lbl_802A00B0; /* 1.5f */
extern const f32 kHermiteTwo;  /* 2.0f */













/**
 * @note Address: 0x801433B4
 * @note Size: 0x1A4
 * @note Match: 67.46% (fuzzy)
 *
 * A real 4-argument `(count, points, out, t) -> out` looping
 * Catmull-Rom spline sample: splits `t` into a whole segment index and
 * a fractional local parameter via `SplitFloatToInt`, wraps the
 * whole index down into `[0, count]` if it overshot, then gathers the
 * 4 surrounding Vec3 control points (`points` is a flat array, stride
 * 0xc) with the classic looping-spline index math:
 *   i1 = whole                                  (current segment)
 *   i0 = (whole > 0 ? whole : count) - 1         (previous, wraps 0->count-1)
 *   i2 = (whole < count) ? whole + 1 : 0         (next, wraps count->0)
 *   i3 = (whole < count - 2) ? whole + 2 : whole + 2 - count   (next-next)
 * `points` itself must therefore hold `count + 1` entries (index
 * `count` duplicates index 0), matching why `i1`/`i2` never need to
 * subtract `count` themselves. Blends the 4 points by the standard
 * Catmull-Rom basis weights (confirmed via the real -0.5/0.5/1/2.5/
 * 1.5/2 retail literal-pool constants, shared with game/HermiteBasis.c's
 * own 1.0f/2.0f):
 *   b0 = -0.5t^3 +   t^2 - 0.5t
 *   b1 =  1.5t^3 - 2.5t^2 + 1
 *   b2 = -1.5t^3 +  2t^2 + 0.5t
 *   b3 =  0.5t^3 - 0.5t^2
 * writing `b0*p[i0] + b1*p[i1] + b2*p[i2] + b3*p[i3]` into `out` (one
 * BlendVec4, accumulated in paired-single registers as retail does) and
 * returning `out`. Was previously unclaimed; no real caller found via static
 * analysis. Real name/field types beyond the confirmed math are
 * unconfirmed - `points` is an array of Vec3s.
 *
 * NonMatching: the index arithmetic and the weights' constant loads (retail
 * reads shared named pool constants) schedule differently.
 */
void *EvaluateLoopingCatmullRomSpline(s32 count, void *points, void *out, f32 t) {
    s32 whole;
    f32 local = SplitFloatToInt(&whole, t);
    f32 t2;
    f32 t3;
    s32 i0, i1, i2, i3;
    Vec *p0, *p1, *p2, *p3;
    f32 b0, b1, b2, b3;

    if (whole > count) {
        whole %= count;
    }

    i1 = whole;
    i0 = ((whole > 0) ? whole : count) - 1;
    i2 = (whole < count) ? (whole + 1) : 0;
    if (whole >= count - 2) {
        i3 = (whole - count) + 2;
    } else {
        i3 = whole + 2;
    }

    t2 = local * local;
    t3 = t2 * local;
    p0 = (Vec *) ((u8 *) points + i0 * 0xc);
    p1 = (Vec *) ((u8 *) points + i1 * 0xc);
    p2 = (Vec *) ((u8 *) points + i2 * 0xc);
    p3 = (Vec *) ((u8 *) points + i3 * 0xc);

    b0 = (lbl_802A00A0 * local + t2) - (lbl_802A00A4 * t3);
    b1 = (kHermiteOne - (lbl_802A00AC * t2)) + (lbl_802A00B0 * t3);
    b2 = (lbl_802A00A4 * local + kHermiteTwo * t2) - (lbl_802A00B0 * t3);
    b3 = lbl_802A00A0 * t2 + lbl_802A00A4 * t3;

    BlendVec4((Vec *) out, p0, b0, p1, b1, p2, b2, p3, b3);

    return out;
}

/**
 * @note Address: 0x80143558
 * @note Size: 0x18
 * @note Match: 100.00% (fuzzy)
 *
 * Real math confirmed via the retail literal-pool constants: 2.0f
 * = 2.0f and 3.0f = 3.0f (extracted directly from the DOL's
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

    return -((2.0f * t) - 3.0f) * (t * t);
}

/**
 * @note Address: 0x80143570
 * @note Size: 0x3C
 * @note Match: 100.00% (fuzzy)
 *
 * Computes all 4 cubic Hermite spline basis weights for parameter t,
 * confirmed via the retail literal-pool constants (1.0f = 1.0f,
 * 3.0f = 3.0f):
 *   t2 = t*t, t3 = t*t2
 *   out[0] = 1 - (3*t2 - 2*t3)      = 2t^3 - 3t^2 + 1        = h00(t)
 *   out[1] =     (3*t2 - 2*t3)      = -2t^3 + 3t^2           = h01(t)
 *   out[2] = t + (t3 - t2) - t2     = t^3 - 2t^2 + t         = h10(t)
 *   out[3] = t3 - t2                = t^3 - t^2              = h11(t)
 * which are exactly the textbook cubic Hermite basis functions (h00/h01
 * scale the two endpoint positions, h10/h11 scale the two endpoint
 * tangents). out[1] is computed with the identical expression as
 * GetHermiteWeight01 above. Used by EvaluateCurveChannel's spline
 * segments.
 */
void GetHermiteBasis(f32 *out, f32 t) {

    f32 h11;
    f32 t2;
    f32 t3;
    f32 h01;

    t2 = t * t;
    t3 = t * t2;
    h11 = t3 - t2;
    h01 = ((3.0f * t2) - t3) - t3;
    out[0] = (f32) (1.0f - h01);
    out[1] = h01;
    out[2] = (f32) (t + (h11 - t2));
    out[3] = h11;
}
