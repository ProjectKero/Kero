#include <dolphin/types.h>

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern f32 lbl_8029ED58;
extern f32 lbl_8029ED5C;
extern f32 lbl_8029ED60;
extern f32 lbl_8029ED64;

/* 6 axis-aligned half-space planes, {normal[3], dist}; SEPARATE fixed
 * scratch table from lbl_8024FDA0/fn_800B5FF0.c - same struct shape,
 * different normal order: -X,+Z,+X,-Z,+Y,-Y. Only `dist` gets patched
 * per-call below, matching the same technique. */
typedef struct {
    f32 normal[3];
    f32 dist;
} CullPlane;
extern CullPlane lbl_8024FE70[6];

/* delta = p1 - p0 (full 3D, paired-single, x/y then z/pad). */
static void MaybeComputeVtxDelta(register f32 *dst, register void *p0, register void *p1) {
#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l    f2, 0(p1), 0, 0
        psq_l    f0, 0(p0), 0, 0
        psq_l    f3, 8(p1), 1, 0
        ps_sub   f2, f2, f0
        psq_l    f1, 8(p0), 1, 0
        ps_sub   f3, f3, f1
        psq_st   f2, 0(dst), 0, 0
        psq_st   f3, 8(dst), 1, 0
    }
#endif // clang-format on
}

/**
 * @note Address: 0x800B27CC
 * @note Size: 0x15C
 *
 * Cyrus-Beck-style segment-vs-6-plane clip test (same family as
 * game/MaybeSegmentIntersect2D.c, generalized to a full 3D AABB rather
 * than 2 planes). Builds 6 plane equations into `lbl_8024FE70` from
 * `a`'s own AABB (max at +0x20/+0x24/+0x28, min at +0x2c/+0x30/+0x34,
 * same layout as the rest of this cluster), computes `delta = p1-p0`
 * once, then for each plane: `dotDelta = dot(delta,normal)`, `planeVal
 * = dot(p0,normal) + dist`.
 * - If `|dotDelta| < lbl_8029ED60` (segment parallel to this plane):
 *   fail (return 0) if `planeVal > lbl_8029ED64` (p0 already outside).
 * - Else `t = -planeVal / dotDelta`:
 *   - if `dotDelta < lbl_8029ED64` ("entering" this plane): fail if
 *     `t > tMax`; else raise `tMin` to `t` if `t > tMin`.
 *   - else ("exiting"): fail if `t < tMin`; else lower `tMax` to `t` if
 *     `t < tMax`.
 * `tMin`/`tMax` start at `lbl_8029ED58`/`lbl_8029ED5C` respectively.
 * After all 6 planes pass: returns 1 if `tMin >= lbl_8029ED64` (the
 * segment was clipped from its very start, i.e. p0 itself is inside),
 * else returns 1 only if `tMax` was never tightened from its own
 * initial value (`tMax < lbl_8029ED5C`), 0 otherwise. Real struct/field
 * names beyond the confirmed offsets are unconfirmed. NonMatching,
 * 76/348 bytes - m2c gave a correct control-flow skeleton (verified
 * against a fresh manual disasm read too), 2 paired-single chunks
 * hand-transcribed. One real bug found while closing the gap: the
 * final boolean return needed writing as a direct relational
 * expression (`return tMax < lbl_8029ED5C;`) rather than an explicit
 * ternary, to get retail's branchless `mfcr`/`srwi` idiom instead of a
 * branch pair. Remaining residual is pure register-numbering noise
 * plus one single-instruction scheduling swap inside the inlined delta
 * helper - not chased further.
 */
s32 fn_800B27CC(void *a, void *p0, void *p1) {
    u8 *a1 = (u8 *) a;
    f32 delta[3] __attribute__((aligned(8)));
    f32 tMin;
    f32 tMax;
    s32 i;

    MaybeComputeVtxDelta(delta, p0, p1);

    lbl_8024FE70[0].dist = *(f32 *) (a1 + 0x20);
    lbl_8024FE70[1].dist = -*(f32 *) (a1 + 0x34);
    lbl_8024FE70[2].dist = -*(f32 *) (a1 + 0x2c);
    lbl_8024FE70[3].dist = *(f32 *) (a1 + 0x28);
    lbl_8024FE70[4].dist = -*(f32 *) (a1 + 0x30);
    lbl_8024FE70[5].dist = *(f32 *) (a1 + 0x24);

    tMin = lbl_8029ED58;
    tMax = lbl_8029ED5C;

    for (i = 0; i < 6; i++) {
        register f32 ps_0, ps_1, ps_3, ps_4, ps_5;
        register f32 *pDelta = delta;
        register void *pP0 = p0;
        register CullPlane *plane = &lbl_8024FE70[i];
        f32 dotDelta;
        f32 dotDeltaAbs;
        f32 planeVal;

#ifdef __MWERKS__ // clang-format off
        ASM {
            psq_l    ps_4, 0(pDelta), 0, 0
            psq_l    ps_1, 0(plane), 0, 0
            psq_l    ps_5, 0(pP0), 0, 0
            ps_mul   ps_4, ps_4, ps_1
            psq_l    ps_3, 8(pDelta), 1, 0
            psq_l    ps_0, 8(plane), 1, 0
            ps_mul   ps_5, ps_5, ps_1
            psq_l    ps_1, 8(pP0), 1, 0
            ps_madd  ps_3, ps_3, ps_0, ps_4
            ps_madd  ps_1, ps_1, ps_0, ps_5
            lfs      ps_0, 0xc(plane)
            ps_sum0  ps_4, ps_3, ps_4, ps_4
            ps_sum0  ps_5, ps_1, ps_5, ps_5
            ps_abs   ps_1, ps_4
            fadds    ps_3, ps_0, ps_5
        }
#endif // clang-format on
        dotDelta = ps_4;
        dotDeltaAbs = ps_1;
        planeVal = ps_3;

        if (dotDeltaAbs < lbl_8029ED60) {
            if (planeVal > lbl_8029ED64) {
                return 0;
            }
        } else {
            f32 t = -planeVal / dotDelta;

            if (dotDelta < lbl_8029ED64) {
                if (t > tMax) {
                    return 0;
                }
                if (t > tMin) {
                    tMin = t;
                }
            } else {
                if (t < tMin) {
                    return 0;
                }
                if (t < tMax) {
                    tMax = t;
                }
            }
        }
    }

    if (tMin >= lbl_8029ED64) {
        return 1;
    }
    return tMax < lbl_8029ED5C;
}
