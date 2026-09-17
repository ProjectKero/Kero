#include <dolphin/types.h>
#include "game/fn_80140A30.h"
#include "game/QuatSlerp.h"

extern f32 lbl_8029C898; /* .sbss float, always runtime-zero (never written anywhere in
                           * this project) - used here as the "dot < 0" shortest-arc-flip
                           * threshold, same shared zero-compare idiom as game/AxisAngleToMtx44.c's
                           * neighboring fn_80142768's own vector-normalize guard. */
extern f32 lbl_802A0098; /* .sdata2 float constant, real value 0.001 (confirmed via direct
                           * DOL read) - slerp epsilon: below this, sin(angle) would be too
                           * close to a divide-by-zero, so the lerp fallback is used instead. */
extern const f32 kHalfPi; /* .sdata float constant, real value PI/2 - same shared constant
                           * game/GetReflectionAngle.c's own fn_801405A4 uses. */

/* fn_801405CC (see game/GetReflectionAngle.c, whose own fn_801405A4 is
 * `kHalfPi - fn_801405CC()`) is a standalone arcsin-poly approximation -
 * confirmed via its own real disasm (build/GKREB2/asm/auto_01_801405CC_text.s):
 * `fmr f9, f1` captures a real float argument at entry, clamps near +-1 to
 * +-kHalfPi (+-PI/2), otherwise evaluates a minimax polynomial in that
 * argument. Both game/fn_801405CC.h and game/GetReflectionAngle.h declare
 * their functions `(void)` - retail's real ABI passes the value through f1
 * with NO corresponding named C parameter (confirmed still live at THIS
 * function's own real call site: `dot` stays in f1 continuously from the
 * dot-product computation through `bl fn_801405A4`, see
 * build/GKREB2/asm/auto_01_80142768_text.s @ 0x80142B40) - the same "hidden
 * f1 forward" idiom already used at game/DrawItemListSetup.c's own bare
 * `fn_801405A4()` call. That idiom is fine for a simple pass-through wrapper,
 * but far too fragile to rely on for a from-scratch NonMatching body like
 * this one (nothing guarantees MWCC keeps `dot` sitting in f1 across the
 * statements below), so this file calls fn_801405CC directly with an
 * explicit `dot` argument instead - a local extern (rather than
 * game/fn_801405CC.h's own `(void)` one) is used for that reason, per this
 * project's local-extern exception for a genuinely-disagreeing real ABI.
 * `kHalfPi - fn_801405CC(dot)` is exactly fn_801405A4()'s own real
 * formula (PI/2 - arcsin(x) = arccos(x)). */
extern f32 fn_801405CC(f32 x);

/**
 * @note Address: 0x80142A94
 * @note Size: 0x178
 * @note Match: 88.4%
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
 * `sin()` here is fn_80140A30 (see that header for its own confirmed 2-arg
 * ABI at ITS OTHER real call sites) - its 2nd parameter is confirmed dead in
 * THIS function's own body specifically: fn_80140A30's real definition
 * (build/GKREB2/asm/auto_01_801409B0_text.s @ 0x80140A30) only ever reads
 * f1, and the real disasm here never sets up f2 before any of the 3
 * `bl fn_80140A30` sites - so a harmless placeholder is passed below.
 *
 * Called from game/MaybeEvaluateAnimChannel.c's own interpolation path;
 * its output subsequently feeds game/QuatToMtx44.c.
 */
f32 *QuatSlerp(f32 *outQuat, f32 *fromQuat, f32 *toQuat, f32 ratio) {
    f32 dot = fromQuat[0] * toQuat[0] + fromQuat[1] * toQuat[1] +
        fromQuat[2] * toQuat[2] + fromQuat[3] * toQuat[3];
    s32 negate = 0;
    f32 coeffFrom = 1.0f - ratio;
    f32 coeffTo = ratio;
    s32 i;

    if (dot < lbl_8029C898) {
        dot = -dot;
        negate = 1;
    }

    if (1.0f - dot > lbl_802A0098) {
        f32 angle = kHalfPi - fn_801405CC(dot);
        f32 invSinAngle = 1.0f / fn_80140A30(angle, 0.0f);

        coeffFrom = fn_80140A30(angle * coeffFrom, 0.0f) * invSinAngle;
        coeffTo = fn_80140A30(angle * ratio, 0.0f) * invSinAngle;
    }

    if (negate) {
        coeffTo = -coeffTo;
    }

    for (i = 0; i < 4; i++) {
        outQuat[i] = coeffFrom * fromQuat[i] + coeffTo * toQuat[i];
    }
    return outQuat;
}
