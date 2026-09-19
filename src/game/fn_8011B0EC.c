#include <dolphin/types.h>
#include <math.h>
#include "game/fn_8011B0EC.h"

/**
 * @note Address: 0x8011B0EC
 * @note Size: 0xAC
 * @note Match: 98.60% (fuzzy)
 *
 * `out = pose->rot * point + pose->pos` - see game/Pose.h for the real
 * struct shape (a 3x3 rotation matrix followed by a separate translation
 * vector, not a standard row-major 4-column Mtx).
 *
 * NonMatching: the 2nd/3rd output components are byte-identical; only the
 * 1st is a pure register-number tiebreak (same instruction sequence,
 * different FPR assignment) - not chased further.
 */
void fn_8011B0EC(Pose *pose, f32 *point, f32 *out) {
    f32 t0, t1, t2;

    t0 = pose->rot[0][0] * point[0];
    t1 = pose->rot[0][1] * point[1];
    t2 = pose->rot[0][2] * point[2];
    out[0] = t0 + t1 + t2 + pose->pos.x;

    t0 = pose->rot[1][0] * point[0];
    t1 = pose->rot[1][1] * point[1];
    t2 = pose->rot[1][2] * point[2];
    out[1] = t0 + t1 + t2 + pose->pos.y;

    t0 = pose->rot[2][0] * point[0];
    t1 = pose->rot[2][1] * point[1];
    t2 = pose->rot[2][2] * point[2];
    out[2] = t0 + t1 + t2 + pose->pos.z;
}

extern const f32 lbl_8029FCA0; /* 0.0f - degenerate-length threshold */
extern const f64 lbl_8029FCA8; /* 0.5 - Newton-Raphson rsqrt refinement coefficient */
extern const f64 lbl_8029FCB0; /* 3.0 - Newton-Raphson rsqrt refinement coefficient */

/**
 * @note Address: 0x8011B198
 * @note Size: 0xB4
 * @note Match: 86.27% (fuzzy)
 *
 * Normalizes `vec` in place by its own real length - same
 * `__frsqrte`-based 3x Newton-Raphson refinement idiom as `dolsqrtf`
 * (include/math.h), hand-inlined here (rather than calling `dolsqrtf`
 * itself) since this call site's own pooled 0.5/3.0 constants are real
 * named `.sdata2` symbols, not `dolsqrtf`'s own internal file-static
 * ones (calling `dolsqrtf` directly produced anonymous pool relocations
 * instead). Below the degenerate-length threshold, divides by the raw
 * squared length instead of a real sqrt.
 *
 * NonMatching: every operation/relocation in the refinement loop matches
 * retail exactly - remaining gap is a register-number tiebreak throughout
 * (same instructions, different FPR assignment) plus retail's real ELSE
 * path falling straight through to the tail with `lenSq` still live in
 * its own register (no store), while this compile always stores through
 * the `volatile` local - tried a non-volatile/no-else variant (matching
 * that shape more directly) but it regressed further by losing the IF
 * branch's own real stack round-trip. Not chased further this pass.
 */
void fn_8011B198(f32 *vec) {
    f32 lenSq = vec[0] * vec[0] + vec[1] * vec[1] + vec[2] * vec[2];
    volatile f32 len;

    if (lenSq > lbl_8029FCA0) {
        f64 y = __frsqrte((f64) lenSq);
        f64 ySq;

        ySq = y * y * lenSq;
        y = lbl_8029FCA8 * y * (lbl_8029FCB0 - ySq);
        ySq = y * y * lenSq;
        y = lbl_8029FCA8 * y * (lbl_8029FCB0 - ySq);
        ySq = y * y * lenSq;
        y = lbl_8029FCA8 * y * (lbl_8029FCB0 - ySq);
        len = (f32) (lenSq * y);
    } else {
        len = lenSq;
    }

    vec[0] /= len;
    vec[1] /= len;
    vec[2] /= len;
}
