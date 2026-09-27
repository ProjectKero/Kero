#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/ResetLevelExitGlobalsGroupA.h"
#include "game/ResetLevelExitGlobalsGroupB.h"
#include "game/fn_80042794.h"
#include "game/Vec3NormalizeH.h"
#include "game/PsVec.h"
#include "game/UnitAxes.h"
#include "game/fn_8004281C.h"
#include "game/CosPoly.h"
#include "game/EvaluateEasingCurve.h"
#include "game/SinPoly.h"
#include "game/fabsf.h"

extern const f32 lbl_8029D330; /* pi */
extern const f32 lbl_8029D334; /* 0.5f */

/* fn_80140E6C's real signature confirmed in
                                     * game/Vec3MathUtils.c's own
                                     * definition. */


/**
 * @note Address: 0x80042700
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Calls fn_80086624 (game/ResetLevelExitGlobalsGroupA.c, resets 6 s32
 * globals) then fn_8004DB48 (game/ResetLevelExitGlobalsGroupB.c,
 * resets 2 more). Sole caller is ExitLevelState
 * (game/LevelStateExit.c), called unconditionally as its very first
 * step.
 */
void fn_80042700(void) {
    fn_80086624();
    fn_8004DB48();
}

/**
 * @note Address: 0x80042724
 * @note Size: 0x70
 * @note Match: 100% (fuzzy)
 *
 * Expands a 3x3 rotation matrix into a 4x4 homogeneous matrix: copies
 * src's 3x3 block into dst's upper-left 3x3, zeroes dst's last column
 * and the first 3 entries of its last row, and sets dst[3][3] = 1.0f.
 */
void Mtx33ToMtx44(Mtx44 dst, Mtx33 src) {
    dst[0][0] = src[0][0];
    dst[0][1] = src[0][1];
    dst[0][2] = src[0][2];
    dst[0][3] = 0.0f;
    dst[1][0] = src[1][0];
    dst[1][1] = src[1][1];
    dst[1][2] = src[1][2];
    dst[1][3] = 0.0f;
    dst[2][0] = src[2][0];
    dst[2][1] = src[2][1];
    dst[2][2] = src[2][2];
    dst[2][3] = 0.0f;
    dst[3][2] = 0.0f;
    dst[3][1] = 0.0f;
    dst[3][0] = 0.0f;
    dst[3][3] = 1.0f;
}

/**
 * @note Address: 0x80042794
 * @note Size: 0x88
 * @note Match: 100.00% (fuzzy)
 *
 * Copies the 3 rows of a 3x4 matrix `src` into the 3 packed Vecs at
 * `dst` (Vec struct copies): `dst[0..8]=src[0..8]`,
 * `dst[0xc..0x14]=src[0x10..0x18]`, `dst[0x18..0x20]=src[0x20..0x28]`
 * (each dest Vec3 packed with no padding at +0xc stride, but each
 * source Vec3 has a 4-byte pad after it at +0x10 stride), then
 * normalizes each of the 3 copied Vec3s in place via fn_80140E6C
 * (game/Vec3MathUtils.c), discarding its own real magnitude return
 * value each time. Returns `dst` - retail's own body always sets it
 * (leftover r3), even though both real callers discard it. Was
 * previously unclaimed; 2 real call sites confirmed (game/
 * DispatchChampionBallMarker.c).
 */
void *fn_80042794(void *dst, void *src) {
    u8 *d = (u8 *) dst;
    u8 *s = (u8 *) src;

    *(Vec *) (d + 0x0) = *(Vec *) (s + 0x0);
    *(Vec *) (d + 0xc) = *(Vec *) (s + 0x10);
    *(Vec *) (d + 0x18) = *(Vec *) (s + 0x20);

    fn_80140E6C(d);
    fn_80140E6C(d + 0xc);
    fn_80140E6C(d + 0x18);

    return dst;
}

/**
 * @note Address: 0x8004281C
 * @note Size: 0x170
 * @note Match: 99.18% (fuzzy)
 *
 * Builds an orthonormal basis looking along `dir` into the 4x4 matrix
 * `out`: row 2 is the normalized direction, row 0 is the up axis crossed
 * with it, row 1 is the direction crossed with row 0, each row's w is 0
 * and m[3][3] is 1 (row 3's xyz are left alone). Returns `out`. Real
 * signature confirmed via tools/audit_call_signatures.py: a would-be
 * 3rd argument is never live-in at any of the 5 real call sites nor
 * read by the body - fixed to the real 2-argument signature.
 *
 * NonMatching: 9/92 insns, a pure f1/f2 register-rotation tiebreak
 * confined to the SECOND CrossVec(&forward, &side, &up) inline-asm
 * call site (the first CrossVec call matches exactly). Tried swapping
 * the fn_80140E6C(&side)/fn_80140E6C(&up) call order (9->14), swapping
 * `up`/`side` declaration order (9->19), and reordering the m[0..3]/
 * m[4..7] store groups (9->23) - all regressed. Confirmed permuter
 * territory, not chased further this pass.
 */
void *BuildBasisFromDirection(void *dir, void *out) {
    f32 *m = (f32 *) out;
    Vec side;
    Vec up;
    Vec forward;

    forward.x = ((Vec *) dir)->x;
    forward.y = ((Vec *) dir)->y;
    forward.z = ((Vec *) dir)->z;
    fn_80140E6C(&forward);
    m[8] = forward.x;
    m[9] = forward.y;
    m[10] = forward.z;
    m[11] = 0.0f;

    CrossVec(&g_unitAxes[1], &forward, &side);
    CrossVec(&forward, &side, &up);
    fn_80140E6C(&side);
    fn_80140E6C(&up);

    m[0] = side.x;
    m[1] = side.y;
    m[2] = side.z;
    m[3] = 0.0f;
    m[4] = up.x;
    m[5] = up.y;
    m[6] = up.z;
    m[7] = 0.0f;
    m[11] = 0.0f;
    m[7] = 0.0f;
    m[3] = 0.0f;
    m[15] = 1.0f;
    return out;
}

extern f32 lbl_8029BFE8;   /* smallest usable duration */

/**
 * @note Address: 0x8004298C
 * @note Size: 0xFC
 * @note Match: 100.00% (fuzzy)
 *
 * Maps time `t` in a `duration`-long ease onto 0..1 with curve `type`:
 * 0 (and unknown types) linear, 1 smoothstep (3t^2 - 2t^3), 2 sine
 * ease-out, 3 cosine ease-in. Types 0 and 1 run there and back over two
 * durations; `t` wraps after that.
 */
f32 EvaluateEasingCurve(s32 type, f32 t, f32 duration) {
    if (t > duration) {
        f32 period = 2.0f * duration;

        if (t >= period) {
            t -= period;
        }
    }
    if (fabsf(duration) > lbl_8029BFE8) {
        t = t / duration;
    } else {
        t = 0.0f;
    }
    switch (type) {
    default:
    case 0:
        if (t > 1.0f) {
            t = 2.0f - t;
        }
        break;
    case 1:
        if (t > 1.0f) {
            t = 2.0f - t;
        }
        t = (3.0f - 2.0f * t) * (t * t);
        break;
    case 2: {
        f32 angle = lbl_8029D330 * t;

        t = SinPoly(angle * lbl_8029D334);
        break;
    }
    case 3: {
        f32 angle = lbl_8029D330 * t;

        t = 1.0f - CosPoly(angle * lbl_8029D334);
        break;
    }
    }
    return t;
}
