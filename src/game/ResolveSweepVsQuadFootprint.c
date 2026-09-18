#include <dolphin/types.h>
#include <math.h>
#include "game/BuildNodeWorldAabbCorners.h"

extern const f32 kSegmentIntersectZero; /* 0.0f */
extern const f32 kSegmentIntersectOne; /* small corner-push-scale constant, unconfirmed real value */
extern f32 lbl_8029ED70; /* Y-band padding constant, unconfirmed real value */

/* not independently landed - real signature/behavior unconfirmed. Fills
 * `quad` (4 XZ corners of a footprint, one float3 each, plus a trailing
 * bottom-Y float - see this function's own comment for the exact layout)
 * from `node` (a pointer - game/ResolveActorSweepCollision.c's own driver also calls this
 * same function passing its own `self` actor record, so this 2nd param is
 * some shared "shape descriptor" pointer type, not an integer id), using
 * `scratch` as extra working space this function never reads back from.
 * Same "unclear signature" situation already documented for
 * fn_8012C5C4/TestCollisionNodeAabbOverlap in game/QueryCollisionTreeRange.c. */

/**
 * @note Address: 0x800B4D38
 * @note Size: 0x314
 * @note Match: 19.16% (fuzzy)
 *
 * Sweep-vs-quad-footprint collision resolve, the 3rd of the shape tests
 * game/ResolveActorSweepCollision.c's driver dispatches into (siblings:
 * game/TestSweepVsFacePlaneAndPolygonWithThreshold.c's face/polygon test, game/ResolveSweepVsCapsuleNode.c's capsule
 * test). Builds a 4-corner XZ footprint (plus a shared top-Y from the
 * first corner and a trailing bottom-Y float) via the not-independently-
 * landed BuildNodeWorldAabbCorners, then:
 *
 * 1. Early-out unless `pos` (the point being tested/pushed)'s Y overlaps
 *    the footprint's [bottomY, topY] band (plus `yPad` padding) - same
 *    band-test style as ResolveSweepVsCapsuleNode.c's Y check.
 * 2. Walks the 4 footprint edges (wrapping corner 3 back to corner 0).
 *    Degenerate (zero-length) edges are skipped. For each edge, tests
 *    which side `refPos` (a separate XZ-only reference point - `other`'s
 *    role here, no Y field of its own is read) falls on via a 2D cross
 *    product; edges `refPos` is strictly inside of are skipped (only the
 *    "outward" edges/corners relative to `refPos` can be the blocking
 *    feature).
 * 3. For each surviving edge, classifies `pos`'s projection onto the
 *    edge as before-start, past-end, or interior, and computes a
 *    time-of-impact fraction plus a push-out vector for `pos`. Both are
 *    real, structurally different for the interior-vs-corner cases
 *    (confirmed via full instruction cross-check):
 *    - Interior: uses the edge's own unit normal `n` for everything -
 *      `dist = dot(n, pos-corner)`, `proj = dot(n, refPos-corner)`,
 *      `*outT = (proj-radius)/(proj-dist)`, push = `n*(radius-dist)`.
 *    - Before-start/past-end (nearest corner `c` = start or end
 *      respectively): `*outT` uses the SAME edge-unit-normal `n` as the
 *      interior case (a genuine 2nd `1/sqrt(edgeLenSq)` computed
 *      in parallel with the corner-distance one, NOT a corner-relative
 *      normal) dotted against the SAME cur-relative `refOffX/refOffZ`/
 *      `posOff` already computed once per edge above - retail never
 *      recomputes a corner-relative reference offset even in the
 *      past-end case. Only the push direction/magnitude uses the corner
 *      vector `d = pos-c`, scaled by `radius/|d| - kSegmentIntersectOne`
 *      (an extra small constant retail subtracts here that has no
 *      counterpart in the interior case).
 *    Retail computes both branches' reciprocal square roots via the
 *    standard Gekko rsqrte+3x-Newton-Raphson idiom (see
 *    game/Vec3NormalizeH.c) - the corner case genuinely runs 2 independent
 *    refinement chains in parallel (one from edgeLenSq, one from distSq);
 *    this rewrite uses `sqrtf` instead - same tradeoff already applied
 *    throughout this cluster.
 * 4. Commits (`*outT`, `pos`'s push) only if the surviving edge/corner's
 *    squared distance is within `radius`; the first qualifying edge
 *    wins (no "closest of all 4" comparison - matches retail returning
 *    immediately from inside the edge loop).
 *
 * Real struct/field names beyond the confirmed offsets are unconfirmed;
 * `BuildNodeWorldAabbCorners`'s exact output layout/scratch usage is best-effort.
 *
 * FIXED (this session): the before-start/past-end corner branch had 2 real
 * bugs, found via a full instruction cross-check against ground-truth
 * disasm (orig/GKREB2/sys/main.dol @ 0x800B4D38+0x158-0x214) - it used
 * `invDist` (the corner-distance reciprocal) instead of `invLen` (the
 * edge-length reciprocal) for the normal feeding `dist`/`projRef`/`*outT`,
 * and it recomputed a corner-relative reference offset instead of reusing
 * the cur-relative `refOffX`/`refOffZ` already computed per-edge. This is
 * a real gameplay bug (wrong time-of-impact fraction and push direction
 * whenever `pos` sweeps past a footprint corner, specifically the
 * past-end case - the before-start case's corner-relative refOff
 * coincidentally equaled the correct cur-relative one, masking half the
 * bug there), not just a register/codegen residual - see the branch's own
 * comment below for the exact fix.
 *
 * NonMatching: written as plain scalar C (incl. `sqrtf` in place of
 * retail's inline rsqrte+Newton-Raphson refine), no byte-match attempted
 * given the unlanded BuildNodeWorldAabbCorners dependency and the scalar/paired-single
 * rewrite gap.
 */
s32 ResolveSweepVsQuadFootprint(void *node, void *refPos, void *pos, f32 *outT, f32 radius, f32 yPad) {
    u8 quad[0x38] __attribute__((aligned(16))); /* 4x {x,y,z} corners (0x00-0x2f), pad (0x30), bottomY (0x34) */
    u8 scratch[0x40] __attribute__((aligned(16)));
    u8 *ref = (u8 *) refPos;
    u8 *p = (u8 *) pos;
    f32 posY = *(f32 *) (p + 4);
    f32 radiusSq = radius * radius;
    s32 i;

    BuildNodeWorldAabbCorners(quad, node, scratch);

    if ((lbl_8029ED70 + posY) > *(f32 *) (quad + 4) ||
        (posY + yPad) < *(f32 *) (quad + 0x34)) {
        return 0;
    }

    for (i = 0; i < 4; i++) {
        f32 *cur = (f32 *) (quad + i * 0xc);
        f32 *next = (i < 3) ? (f32 *) (quad + (i + 1) * 0xc) : (f32 *) quad;
        f32 edgeX = next[0] - cur[0];
        f32 edgeZ = next[2] - cur[2];
        f32 refOffX, refOffZ;
        f32 posOffX, posOffZ;
        f32 edgeLenSq;
        f32 proj;

        if (edgeX == kSegmentIntersectZero && edgeZ == kSegmentIntersectZero) {
            continue;
        }

        {
            f32 refX = *(f32 *) (ref + 0x38);
            f32 refZ = *(f32 *) (ref + 0x40);
            f32 cross;

            refOffX = refX - cur[0];
            refOffZ = refZ - cur[2];
            cross = edgeX * refOffZ + (-edgeZ) * refOffX;
            if (cross < kSegmentIntersectZero) {
                continue;
            }
        }

        posOffX = *(f32 *) (p + 0) - cur[0];
        posOffZ = *(f32 *) (p + 8) - cur[2];
        edgeLenSq = edgeX * edgeX + edgeZ * edgeZ;
        proj = edgeX * posOffX + edgeZ * posOffZ;

        if (proj >= kSegmentIntersectZero && proj <= edgeLenSq) {
            /* interior: closest feature is the edge's own line, use its unit normal */
            f32 invLen = 1.0f / sqrtf(edgeLenSq);
            f32 nX = -edgeZ * invLen;
            f32 nZ = edgeX * invLen;
            f32 dist = nX * posOffX + nZ * posOffZ;

            if (dist < radius) {
                f32 projRef = nX * refOffX + nZ * refOffZ;

                *outT = (projRef - radius) / (projRef - dist);
                *(f32 *) (p + 0) += nX * (radius - dist);
                *(f32 *) (p + 8) += nZ * (radius - dist);
                return 1;
            }
        } else {
            /* before-start (proj<0, corner=cur) or past-end (proj>edgeLenSq,
             * corner=next): the push direction/magnitude is corner-relative
             * (scaled by 1/|d| against the corner, radius*invDist minus the
             * small constant), but the time-of-impact projection (*outT*)
             * uses the SAME edge-unit-normal as the interior case (1/edgeLen,
             * not 1/|d|) dotted against the ORIGINAL cur-relative
             * refOffX/refOffZ/posOff - retail never recomputes a
             * corner-relative refOff, it reuses the one already computed
             * once per edge above.
             *
             * CORRECTED (this session, was a real bug): a full instruction
             * cross-check against ground-truth disasm (0x800B4D38+0x158-
             * 0x214) found this port had been using invDist (the
             * corner-distance reciprocal) for nX/nZ here, AND recomputing
             * refOffCX/refOffCZ relative to the dynamic corner (cX/cZ)
             * instead of cur - both wrong. Retail literally computes TWO
             * separate reciprocal-sqrts in this branch: one from edgeLenSq
             * (for nX/nZ, feeding dist/projRef/outT) and one from distSq
             * (for pushScale only) - confirmed via 2 independent parallel
             * rsqrte+3x-Newton-Raphson refinement chains in the real disasm,
             * one per input. This bug only produced a wrong result in the
             * past-end case (corner=next) - in the before-start case
             * (corner=cur) the corner-relative refOff coincidentally equaled
             * the real cur-relative one, masking half the bug there. */
            f32 cX = (proj > edgeLenSq) ? next[0] : cur[0];
            f32 cZ = (proj > edgeLenSq) ? next[2] : cur[2];
            f32 dX = *(f32 *) (p + 0) - cX;
            f32 dZ = *(f32 *) (p + 8) - cZ;
            f32 distSq = dX * dX + dZ * dZ;

            if (distSq < radiusSq) {
                f32 invLen = 1.0f / sqrtf(edgeLenSq);
                f32 invDist = 1.0f / sqrtf(distSq);
                f32 nX = -edgeZ * invLen;
                f32 nZ = edgeX * invLen;
                f32 pushScale = radius * invDist - kSegmentIntersectOne;
                f32 projRef = nX * refOffX + nZ * refOffZ;
                f32 dist = nX * dX + nZ * dZ;

                *outT = (projRef - radius) / (projRef - dist);
                *(f32 *) (p + 0) += dX * pushScale;
                *(f32 *) (p + 8) += dZ * pushScale;
                return 1;
            }
        }
    }

    return 0;
}
