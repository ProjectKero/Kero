#include <dolphin/types.h>
#include "game/SinPoly.h"
#include "game/QuatSlerp.h"
#include "game/SharedConstants.h"

extern f32 lbl_8029C898; /* .sbss float, always runtime-zero (never written anywhere in
                           * this project) - used here as the "dot < 0" shortest-arc-flip
                           * threshold, same shared zero-compare idiom as game/AxisAngleToMtx44.c's
                           * neighboring fn_80142768's own vector-normalize guard. */
extern f32 lbl_802A0098; /* .sdata2 float constant, real value 0.001 (confirmed via direct
                           * DOL read) - slerp epsilon: below this, sin(angle) would be too
                           * close to a divide-by-zero, so the lerp fallback is used instead. */
#include "game/GetReflectionAngle.h"

/**
 * @note Address: 0x80142A94
 * @note Size: 0x178
 * @note Match: 91.01% (fuzzy)
 *
 * Spherical linear interpolation (SLERP) between two quaternions `fromQuat`
 * and `toQuat` (real 4-component `{x,y,z,w}` layout confirmed both from this
 * function's own dot-product loop, which reads all 4 floats of each, AND
 * from the real call site in game/MaybeEvaluateAnimChannel.c, which packs a
 * genuine 4-component keyframe quaternion into each - an earlier pass had
 * assumed a 3-float "rot" plus a padding halfword; the real keyframe layout
 * has no padding, the 4th `s16` is the quaternion's own `w`). Writes the
 * blended result into `outQuat`, which is also returned (matches retail's
 * real `mr r3, r28` right before the final store loop - unused by
 * MaybeEvaluateAnimChannel's own call site).
 *
 * `dot = fromQuat . toQuat` (all 4 components). If negative, negate it and
 * remember to take the shorter arc (by flipping `toQuat`'s own blend
 * coefficient at the very end, rather than negating `toQuat` itself). If
 * `1 - dot` is small enough (`<= lbl_802A0098`, 0.001 - i.e. the two
 * quaternions are nearly identical and `sin(angle)` would be close to 0),
 * skip the trig path and fall back to a plain lerp
 * (`coeffFrom = 1-ratio`, `coeffTo = ratio` - the standard slerp
 * near-parallel special case). Otherwise: `angle = acos(dot)`,
 * `coeffFrom = sin(angle*(1-ratio)) / sin(angle)`,
 * `coeffTo = sin(angle*ratio) / sin(angle)` (the textbook slerp formula).
 * Finally `outQuat[i] = coeffFrom*fromQuat[i] + coeffTo*toQuat[i]` for all 4
 * components.
 *
 * `sin()` here is SinPoly.
 *
 * Called from game/MaybeEvaluateAnimChannel.c's own interpolation path;
 * its output subsequently feeds game/QuatToMtx44.c.
 */
f32 *QuatSlerp(f32 *outQuat, f32 *fromQuat, f32 *toQuat, f32 ratio) {
    f32 dot = fromQuat[0] * toQuat[0] + fromQuat[1] * toQuat[1] +
        fromQuat[2] * toQuat[2] + fromQuat[3] * toQuat[3];
    s32 negate = 0;
    f32 coeffFrom = kFloatOne - ratio;
    f32 coeffTo = ratio;
    s32 i;

    if (dot < lbl_8029C898) {
        dot = -dot;
        negate = 1;
    }

    if (kFloatOne - dot > lbl_802A0098) {
        f32 angle = GetReflectionAngle(dot);
        f32 invSinAngle = kFloatOne / SinPoly(angle);

        coeffFrom = SinPoly(angle * coeffFrom) * invSinAngle;
        coeffTo = SinPoly(angle * ratio) * invSinAngle;
    }

    if (negate) {
        coeffTo = -coeffTo;
    }

    for (i = 0; i < 4; i++) {
        outQuat[i] = coeffFrom * fromQuat[i] + coeffTo * toQuat[i];
    }
    return outQuat;
}
