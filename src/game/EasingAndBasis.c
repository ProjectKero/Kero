#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <stddef.h>

#include "game/MathConstants.h"
#include "game/Trampoline.h"
#include "game/Fly.h"
#include "game/EasingAndBasis.h"
#include "game/Vec3Math.h"
#include "game/PsVec.h"
#include "game/UnitAxes.h"
#include "game/TrigPoly.h"
#include "game/fabsf.h"
#include "game/ActorTreeOps.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/AnimationNodeState.h"
#include "game/Actor.h"

/**
 * @note Address: 0x80042AE8
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Returns -1 or 1 based on MTRandomSmall's low bit - a random sign.
 */
s32 RandomSign(void) {
    return (MTRandomSmall() & 1) ? 1 : -1;
}

/**
 * @note Address: 0x80042A88
 * @note Size: 0x60
 * @note Match: 100%
 *
 * Allocates a motion actor (shape -1) under `parent` and, on success, sets
 * its motion `kind` and `easing`.
 */
Actor *AllocAnimationNode(Actor *parent, s8 kind, s8 easing) {
    Actor *actor = AllocActor(ACTOR_TYPE_ANIMATION, parent, -1);

    if (actor != NULL) {
        ((AnimationNodeState *) actor->extraData)->kind = kind;
        ((AnimationNodeState *) actor->extraData)->easing = easing;
    }

    return actor;
}

/**
 * @note Address: 0x8004298C
 * @note Size: 0xFC
 * @note Match: 100%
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
    if (fabsf(duration) > kFloatEpsilon) {
        t /= duration;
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
    case 2:
        t = SinPoly(PI_F * t / 2.0f);
        break;
    case 3:
        t = 1.0f - CosPoly(PI_F * t / 2.0f);
        break;
    }
    return t;
}

/**
 * @note Address: 0x8004281C
 * @note Size: 0x170
 * @note Match: 100%
 *
 * Builds an orthonormal basis looking along `dir` into the 4x4 matrix
 * `out`: row 2 is the normalized direction, row 0 is the up axis crossed
 * with it, row 1 is the direction crossed with row 0, each row's w is 0
 * and m[3][3] is 1 (row 3's xyz are left alone). Returns `out`.
 */
MtxPtr BuildBasisFromDirection(Vec *dir, Mtx44 out) {
    f32 *m = &out[0][0];
    Vec side;
    Vec up;
    Vec forward;

    forward.x = dir->x;
    forward.y = dir->y;
    forward.z = dir->z;
    NormalizeVec3(&forward);
    m[8] = forward.x;
    m[9] = forward.y;
    m[10] = forward.z;
    m[11] = 0.0f;

    CrossVec(&g_unitAxes[1], &forward, &side);
    CrossVec(&forward, &side, &up);
    NormalizeVec3(&side);
    NormalizeVec3(&up);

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

/**
 * @note Address: 0x80042794
 * @note Size: 0x88
 * @note Match: 100%
 *
 * Copies the xyz of the first three rows of the 4x4 matrix `src` into the
 * three Vecs at `dst` and normalizes each. Returns `dst`, which both
 * callers (in TickFrogLauncher) ignore.
 */
Vec *CopyMtx34ToVecRows(Vec *dst, Mtx44 src) {
    dst[0] = *(Vec *) src[0];
    dst[1] = *(Vec *) src[1];
    dst[2] = *(Vec *) src[2];

    NormalizeVec3(&dst[0]);
    NormalizeVec3(&dst[1]);
    NormalizeVec3(&dst[2]);

    return dst;
}

/**
 * @note Address: 0x80042724
 * @note Size: 0x70
 * @note Match: 100%
 *
 * Expands a 3x3 rotation matrix into a 4x4 homogeneous matrix: copies
 * src's 3x3 block into dst's upper-left 3x3, zeroes dst's last column
 * and the first 3 entries of its last row, and sets dst[3][3] = 1.0f.
 */
void Mtx33ToMtx44(Mtx44 dst, Vec src[3]) {
    dst[0][0] = src[0].x;
    dst[0][1] = src[0].y;
    dst[0][2] = src[0].z;
    dst[0][3] = 0.0f;
    dst[1][0] = src[1].x;
    dst[1][1] = src[1].y;
    dst[1][2] = src[1].z;
    dst[1][3] = 0.0f;
    dst[2][0] = src[2].x;
    dst[2][1] = src[2].y;
    dst[2][2] = src[2].z;
    dst[2][3] = 0.0f;
    dst[3][2] = 0.0f;
    dst[3][1] = 0.0f;
    dst[3][0] = 0.0f;
    dst[3][3] = 1.0f;
}

/**
 * @note Address: 0x80042700
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Calls ResetSpiderGlobals (resets 6 s32
 * globals) then ResetFlyKindCounts (game/Fly.c,
 * resets 2 more). Sole caller is ExitLevelState
 * (ExitLevelState), called unconditionally as its very first
 * step.
 */
void ResetLevelExitState(void) {
    ResetSpiderGlobals();
    ResetFlyKindCounts();
}
