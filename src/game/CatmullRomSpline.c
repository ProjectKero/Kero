#include <dolphin/types.h>

#include "game/CatmullRomSpline.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/PsVec.h"
#include "dolphin/mtx.h"

/**
 * @note Address: 0x80143570
 * @note Size: 0x3C
 * @note Match: 100%
 *
 * Computes all 4 cubic Hermite spline basis weights for parameter t:
 *   t2 = t*t, t3 = t*t2
 *   out[0] = 1 - (3*t2 - 2*t3)      = 2t^3 - 3t^2 + 1        = h00(t)
 *   out[1] =     (3*t2 - 2*t3)      = -2t^3 + 3t^2           = h01(t)
 *   out[2] = t + (t3 - t2) - t2     = t^3 - 2t^2 + t         = h10(t)
 *   out[3] = t3 - t2                = t^3 - t^2              = h11(t)
 * which are exactly the textbook cubic Hermite basis functions (h00/h01
 * scale the two endpoint positions, h10/h11 scale the two endpoint
 * tangents). out[1] is the same expression as GetHermiteWeight01 below.
 * Used by EvaluateCurveChannel's spline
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
    out[0] = (1.0f - h01);
    out[1] = h01;
    out[2] = (t + (h11 - t2));
    out[3] = h11;
}

/**
 * @note Address: 0x80143558
 * @note Size: 0x18
 * @note Match: 100%
 *
 *   -((2*t) - 3) * t^2  =  (3 - 2t) * t^2  =  3t^2 - 2t^3
 * which is the standard cubic Hermite/smoothstep "arrival" weight
 * h01(t) = -2t^3 + 3t^2 (smoothstep(t) unclamped). This is the same
 * expression GetHermiteBasis above computes as its out[1], for callers
 * that need only that one weight; the eased-motion code uses it widely.
 */
f32 GetHermiteWeight01(f32 t) {

    return -((2.0f * t) - 3.0f) * (t * t);
}

static inline f32 Square(f32 x) {
    return x * x;
}

/**
 * @note Address: 0x801433B4
 * @note Size: 0x1A4
 * @note Match: 98.57% (fuzzy) 20 (objcmp) 20 (rawdiff) equivalent
 *
 * A looping Catmull-Rom spline sample: splits `t` into a whole segment index and
 * a fractional local parameter via `SplitFloatToInt`, wraps the
 * whole index down into `[0, count]` if it overshot, then gathers the
 * 4 surrounding Vec3 control points (`points` is a flat array, stride
 * 0xc) with the classic looping-spline index math:
 *   i1 = whole                                  (current segment)
 *   i0 = (whole > 0 ? whole : count) - 1         (previous, wraps 0->count-1)
 *   i2 = (whole < count - 1) ? whole + 1 : 0     (next, wraps count-1->0)
 *   i3 = (whole < count - 2) ? whole + 2 : whole + 2 - count   (next-next)
 * When `t` lands exactly on `count` (which the wrap leaves alone), `i1`
 * is `count`, so `points` needs `count + 1` entries. Blends the 4 points by the standard
 * Catmull-Rom basis weights:
 *   b0 = -0.5t^3 +   t^2 - 0.5t
 *   b1 =  1.5t^3 - 2.5t^2 + 1
 *   b2 = -1.5t^3 +  2t^2 + 0.5t
 *   b3 =  0.5t^3 - 0.5t^2
 * writing `b0*p[i0] + b1*p[i1] + b2*p[i2] + b3*p[i3]` into `out` (one
 * BlendVec4) and returning `out`.
 */
Vec *EvaluateLoopingCatmullRomSpline(s32 count, Vec *points, Vec *out, f32 t) {
    s32 whole;
    f32 local = SplitFloatToInt(&whole, t);
    f32 t2;
    f32 t3;
    Vec *p0;
    s32 i3;
    s32 segment;
    Vec *p1, *p2, *p3;
    f32 b0, b1, b2, b3;

    if (whole > count) {
        whole %= count;
    }
    segment = whole;

    p0 = &points[((segment > 0) ? segment : count) - 1];
    p1 = &points[segment];
    p2 = &points[(segment < count - 1) ? (segment + 1) : 0];
    if (segment < count - 2) {
        i3 = segment + 2;
    } else {
        i3 = (segment - count) + 2;
    }
    p3 = &points[i3];

    t2 = Square(local);
    t3 = t2 * local;

    b0 = (-0.5f * local + t2) - (0.5f * t3);
    b1 = (1.0f - (2.5f * t2)) + (1.5f * t3);
    b2 = (0.5f * local + 2.0f * t2) - (1.5f * t3);
    b3 = -0.5f * t2 + 0.5f * t3;

    BlendVec4(out, p0, b0, p1, b1, p2, b2, p3, b3);

    return out;
}
