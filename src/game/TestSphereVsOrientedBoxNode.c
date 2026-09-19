#include <dolphin/types.h>
#include "game/CollisionNode.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/TransformPoints.h"
#include "game/PSMathAsm.h"
#include "game/ComputeTriangleNormal.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/ActorManager.h"
#include "game/AlignedMtx44.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* still undecompiled: reciprocal XZ-length, 1/sqrt(x^2+z^2) */
extern f32 lbl_8029ED60;
extern f32 lbl_8029ED64;
extern f32 lbl_8029ED6C;

typedef struct {
    s32 field0;
    u8 pad[4];
} TableEntry8;

/* the 12 edges of a cube, indexing the 8 transformed corners below */
typedef struct {
    u8 v0, v1;
} EdgeIdx;
extern EdgeIdx lbl_8024FE00[12];

/* the 6 quad faces of a cube, same vertex-index convention as lbl_8024FE00 */
typedef struct {
    u8 v0, v1, v2, v3;
} FaceIdx;
extern FaceIdx lbl_8024FE18[6];

/* delta.xz = b - a (paired-single, x/y then z/pad - same MaybeComputeVec4Delta
 * idiom used throughout this cluster, see game/fn_80025F50.c). */
static void MaybeComputeVtxDeltaXZ(register f32 *dst, register void *a, register void *b) {
#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l    f3, 0(b), 1, 0
        psq_l    f0, 0(a), 1, 0
        psq_l    f2, 8(b), 1, 0
        ps_sub   f3, f3, f0
        psq_l    f1, 8(a), 1, 0
        ps_sub   f2, f2, f1
        psq_st   f3, 0(dst), 0, 0
        psq_st   f2, 8(dst), 1, 0
    }
#endif // clang-format on
}

/**
 * @note Address: 0x800B5C60
 * @note Size: 0x390
 * @note Match: 80.27% (fuzzy)
 *
 * Sphere-vs-oriented-bounding-box collision test (query point = the
 * local-space origin after transforming `b`'s 8 corners into `a`'s own
 * frame; radius from the SAME `g_actorManager+0x4c` table lookup as
 * game/TestPointWithinScaledRadiusOfAabb.c: `idx=a->0x14`, `entry=table[idx+1].field0`,
 * `radiusSq=(entry->0x1c)^2`). Builds a matrix from `a` via
 * BuildNodeWorldToLocalMtx, transforms `b`'s 8 points through it via TransformPoints.
 *
 * Loop 1 (12 iterations, `lbl_8024FE00`'s 12 cube edges): for each edge,
 * finds the closest point to the origin on segment [vtxA,vtxB] in the
 * XZ plane (Y ignored throughout, a ground-plane game) via the standard
 * clamped-projection formula, calling the still-undecompiled
 * ComputeXZInverseDistance for the interior-projection case. Returns 1 immediately
 * if any edge's closest-point distance-squared is under radiusSq.
 *
 * Loop 2 (6 iterations, `lbl_8024FE18`'s 6 cube faces): for each face,
 * builds its normal via game/ComputeTriangleNormal.c, computes
 * the plane constant, guards against a near-zero Y-extent (skip if
 * `|normal.y * (a->0x30-a->0x24)| < lbl_8029ED60`), computes a
 * parametric Y-clip value and requires it strictly inside
 * `(lbl_8029ED64, lbl_8029ED6C)`, then tests the origin against all 4
 * quad edges via 2D cross products (pure scalar, no radius term - this
 * loop tests exact face containment, complementing loop 1's edge/radius
 * test). Returns 1 if a face passes every check.
 *
 * Returns 0 if neither loop finds a hit. Real struct/field names beyond
 * the confirmed offsets are unconfirmed. First-pass control flow
 * confirmed via m2c against build/GKREB2/asm/auto_01_800B5C60_text.s
 * (m2c decoded everything except the 2 paired-single chunks m2c can't
 * handle, both hand-transcribed here). NonMatching, 190/912 bytes - the
 * biggest and most intricate function in this cluster (previously
 * deferred as too complex in an earlier pass). 2 real bugs found and
 * fixed while chasing this: several squared-sum/dot-product expressions
 * needed splitting into 2 sequential statements (matching retail's
 * fused fmadds accumulation order) instead of one combined `a*a+b*b`
 * expression; and the 4 face-edge cross products needed an explicit
 * separate-subtract-then-negate-then-fmadd form (matching retail's
 * `fneg`+`fmadds`) rather than the algebraically-equal but
 * differently-compiled `a*(c-d)-b*(e-f)` subtract form. Tried a
 * `ps_abs`-based asm fix for the face-loop's guard computation
 * (retail's own instruction); it forced a register class the compiler
 * didn't want, regressing the diff, and was reverted. Remaining
 * residual is register-numbering/scheduling noise, not further logic
 * bugs, confirmed via a full instruction-level diff pass.
 */
s32 TestSphereVsOrientedBoxNode(void *a, void *b) {
    CollisionNode *a1 = (CollisionNode *) a;
    TableEntry8 *table = (TableEntry8 *) g_actorManager->shapeTable;
    u16 idx = a1->shapeIndex;
    u8 *entry = (u8 *) (void *) (s32) table[idx + 1].field0;
    f32 radiusSq = *(f32 *) (entry + 0x1c) * *(f32 *) (entry + 0x1c);
    AlignedMtx44 mtx;
    f32 pts[8][3] __attribute__((aligned(8)));
    s32 i;

    BuildNodeWorldToLocalMtx(mtx.m, a1);
    TransformPoints(mtx.m, pts, b, 8);

    for (i = 0; i < 12; i++) {
        register u8 *vtxA = (u8 *) pts[lbl_8024FE00[i].v0];
        register u8 *vtxB = (u8 *) pts[lbl_8024FE00[i].v1];
        f32 hi = a1->extentMin.y;
        f32 lo = a1->extentMax.y;
        s32 hit;

        if (*(f32 *) (vtxA + 4) < hi && *(f32 *) (vtxB + 4) < hi) {
            hit = 0;
        } else if (*(f32 *) (vtxA + 4) > lo && *(f32 *) (vtxB + 4) > lo) {
            hit = 0;
        } else {
            f32 delta[3] __attribute__((aligned(8)));
            f32 lenSq;
            f32 distSq;

            MaybeComputeVtxDeltaXZ(delta, vtxA, vtxB);
            lenSq = delta[0] * delta[0];
            lenSq = delta[2] * delta[2] + lenSq;

            if (lenSq < lbl_8029ED60) {
                f32 ax = *(f32 *) (vtxA + 0);
                f32 az = *(f32 *) (vtxA + 8);
                distSq = ax * ax;
                distSq = az * az + distSq;
            } else {
                f32 ax = *(f32 *) (vtxA + 0);
                f32 az = *(f32 *) (vtxA + 8);
                f32 tNum;

                tNum = delta[0] * ax;
                tNum = delta[2] * az + tNum;
                tNum = -tNum;

                if (tNum <= lbl_8029ED64) {
                    distSq = ax * ax;
                    distSq = az * az + distSq;
                } else if (tNum >= lenSq) {
                    f32 bx = *(f32 *) (vtxB + 0);
                    f32 bz = *(f32 *) (vtxB + 8);
                    distSq = bx * bx;
                    distSq = bz * bz + distSq;
                } else {
                    f32 cross;

                    cross = delta[0] * az;
                    cross = -delta[2] * ax + cross;
                    distSq = cross * ComputeXZInverseDistance(delta);
                    distSq = distSq * distSq;
                }
            }

            hit = (distSq > radiusSq) ? 0 : 1;
        }

        if (hit != 0) {
            return 1;
        }
    }

    for (i = 0; i < 6; i++) {
        register u8 *pv0 = (u8 *) pts[lbl_8024FE18[i].v0];
        register u8 *pv1 = (u8 *) pts[lbl_8024FE18[i].v1];
        u8 *pv2 = (u8 *) pts[lbl_8024FE18[i].v2];
        u8 *pv3 = (u8 *) pts[lbl_8024FE18[i].v3];
        f32 normal[3] __attribute__((aligned(8)));
        f32 d;
        f32 normalY;
        f32 boxHeight;
        f32 guard;

        ComputeTriangleNormal(normal, pv0, pv1, pv2);

        {
            register f32 ps_0, ps_1, ps_2, ps_3;
            register f32 *pNormal = normal;
#ifdef __MWERKS__ // clang-format off
            ASM {
                psq_l    ps_3, 0(pv0), 0, 0
                psq_l    ps_0, 0(pNormal), 0, 0
                psq_l    ps_1, 8(pv0), 1, 0
                ps_mul   ps_3, ps_3, ps_0
                psq_l    ps_0, 8(pNormal), 1, 0
                lfs      ps_2, 4(pNormal)
                PS_DOT_MADD_SUM0(ps_3, ps_1, ps_3, ps_1, ps_0)
                fneg     ps_3, ps_3
            }
#endif // clang-format on
            d = ps_3;
            normalY = ps_2;
        }

        boxHeight = a1->extentMax.y - a1->extentMin.y;
        guard = normalY * boxHeight;
        if (guard < 0.0f) {
            guard = -guard;
        }

        if (guard >= lbl_8029ED60) {
            f32 maxY = a1->extentMin.y;
            f32 t = -(normalY * maxY + d) / (normalY * boxHeight);

            if (t > lbl_8029ED64) {
            if (t < lbl_8029ED6C) {
                f32 e0z = *(f32 *) (pv0 + 8);
                f32 e0x = *(f32 *) (pv0 + 0);
                f32 e1x = *(f32 *) (pv1 + 0);
                f32 e1z = *(f32 *) (pv1 + 8);
                f32 dx, dz, cross;

                dx = e1x - e0x;
                dz = e1z - e0z;
                cross = -e0z * dx;
                cross = e0x * dz + cross;

                if (cross < lbl_8029ED64) {
                    f32 e2x = *(f32 *) (pv2 + 0);
                    f32 e2z = *(f32 *) (pv2 + 8);

                    dx = e2x - e1x;
                    dz = e2z - e1z;
                    cross = -e1z * dx;
                    cross = e1x * dz + cross;

                    if (cross < lbl_8029ED64) {
                        f32 e3x = *(f32 *) (pv3 + 0);
                        f32 e3z = *(f32 *) (pv3 + 8);

                        dx = e3x - e2x;
                        dz = e3z - e2z;
                        cross = -e2z * dx;
                        cross = e2x * dz + cross;

                        if (cross < lbl_8029ED64) {
                            dx = e0x - e3x;
                            dz = e0z - e3z;
                            cross = -e3z * dx;
                            cross = e3x * dz + cross;

                            if (cross < lbl_8029ED64) {
                                return 1;
                            }
                        }
                    }
                }
            }
            }
        }
    }

    return 0;
}
