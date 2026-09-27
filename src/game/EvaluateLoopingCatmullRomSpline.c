#include <dolphin/types.h>
#include "game/EvaluateLoopingCatmullRomSpline.h"
#include "game/FloatSplitUtil.h"

extern const f32 lbl_802A00A0; /* -0.5f - Catmull-Rom basis coefficient */
extern const f32 lbl_802A00A4; /* 0.5f */
extern const f32 kHermiteOne;  /* 1.0f - same shared constant game/HermiteBasis.c uses */
extern const f32 lbl_802A00AC; /* 2.5f */
extern const f32 lbl_802A00B0; /* 1.5f */
extern const f32 kHermiteTwo;  /* 2.0f - same shared constant game/HermiteBasis.c uses */

/**
 * @note Address: 0x801433B4
 * @note Size: 0x1A4
 * @note Match: 33.11% (fuzzy)
 *
 * A real 4-argument `(count, points, out, t) -> out` looping
 * Catmull-Rom spline sample: splits `t` into a whole segment index and
 * a fractional local parameter via `MaybeSplitFloatToInt`, wraps the
 * whole index down into `[0, count]` if it overshot, then gathers the
 * 4 surrounding Vec3 control points (`points` is a flat array, stride
 * 0xc) with the classic looping-spline index math:
 *   i1 = whole                                  (current segment)
 *   i0 = (whole > 0 ? whole : count) - 1         (previous, wraps 0->count-1)
 *   i2 = (whole < count) ? whole + 1 : 0         (next, wraps count->0)
 *   i3 = (whole <= count - 2) ? whole + 2 : whole + 2 - count  (next-next)
 * `points` itself must therefore hold `count + 1` entries (index
 * `count` duplicates index 0), matching why `i1`/`i2` never need to
 * subtract `count` themselves. Blends the 4 points by the standard
 * Catmull-Rom basis weights (confirmed via the real -0.5/0.5/1/2.5/
 * 1.5/2 retail literal-pool constants, shared with game/HermiteBasis.c's
 * own kHermiteOne/kHermiteTwo):
 *   b0 = -0.5t^3 +   t^2 - 0.5t
 *   b1 =  1.5t^3 - 2.5t^2 + 1
 *   b2 = -1.5t^3 +  2t^2 + 0.5t
 *   b3 =  0.5t^3 - 0.5t^2
 * writing `b0*p[i0] + b1*p[i1] + b2*p[i2] + b3*p[i3]` into `out` and
 * returning `out`. Real Gekko paired-single SIMD in retail (one
 * `psq_l`/`ps_muls0`/`ps_madds0` chain per point, xy paired + z
 * single) - written here as plain per-component C for a first cut
 * (index/wraparound correctness matters far more than matching the
 * exact instruction schedule). Was previously unclaimed; no real
 * caller found via static analysis. Real name/field types beyond the
 * confirmed math are unconfirmed - kept as a raw `f32*` array of Vec3s.
 */
void *EvaluateLoopingCatmullRomSpline(s32 count, void *points, void *out, f32 t) {
    s32 whole;
    f32 local = MaybeSplitFloatToInt(&whole, t);
    f32 t2 = local * local;
    f32 t3 = t2 * local;
    s32 i0, i1, i2, i3;
    f32 *p0, *p1, *p2, *p3;
    f32 *dst = (f32 *) out;
    f32 b0, b1, b2, b3;

    if (whole > count) {
        whole %= count;
    }

    i1 = whole;
    i0 = ((whole > 0) ? whole : count) - 1;
    i2 = (whole < count) ? (whole + 1) : 0;
    i3 = (whole <= count - 2) ? (whole + 2) : (whole + 2 - count);

    p0 = (f32 *) ((u8 *) points + i0 * 0xc);
    p1 = (f32 *) ((u8 *) points + i1 * 0xc);
    p2 = (f32 *) ((u8 *) points + i2 * 0xc);
    p3 = (f32 *) ((u8 *) points + i3 * 0xc);

    b0 = (lbl_802A00A0 * t3) + t2 - (lbl_802A00A0 * local);
    b1 = (kHermiteOne - (lbl_802A00AC * t2)) + (lbl_802A00B0 * t3);
    b2 = (lbl_802A00A4 * local) + (kHermiteTwo * t2) - (lbl_802A00B0 * t3);
    b3 = (lbl_802A00A4 * t3) - (lbl_802A00A4 * t2);

    dst[0] = (b0 * p0[0]) + (b1 * p1[0]) + (b2 * p2[0]) + (b3 * p3[0]);
    dst[1] = (b0 * p0[1]) + (b1 * p1[1]) + (b2 * p2[1]) + (b3 * p3[1]);
    dst[2] = (b0 * p0[2]) + (b1 * p1[2]) + (b2 * p2[2]) + (b3 * p3[2]);

    return out;
}
