#include <dolphin/types.h>
#include <dolphin/vec.h>
#include "game/ActorManager.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/ClipSegmentAgainstAabbPlanes.h"
#include "game/CollisionNode.h"
#include "game/GetArrayElementField0xC.h"
#include "game/QueryCollisionTreeRange.h"
#include "game/TestSegmentVsCapsuleNode.h"
#include "game/TestSegmentVsFaceNode.h"
#include "game/TransformPoints.h"
#include "game/fn_800B6FE0.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern f32 lbl_8029ED70; /* Y-band padding constant - see game/ResolveSweepVsCapsuleNode.c/game/ResolveSweepVsQuadFootprint.c */
extern f32 lbl_8029ED78; /* likely -1.0f - real disasm uses it as a sign-flip multiplier making the bottom-cap plane test algebraically symmetric to the top-cap test (see this file's own comment); not independently confirmed */
extern const f32 kSegmentIntersectZero; /* 0.0f */
extern const f32 kSegmentIntersectOne;
extern const f32 kSegmentIntersectEpsilon;
extern u8 lbl_8029BDB8[8]; /* per-dominant-axis "other two axes" index table - see game/TestSweepVsFacePlaneAndPolygon.c's own comment */
/* lbl_8029ED5C is read as 2 different roles by 2 different callers in this
 * cluster: TestPointVsCollisionNode's own "large 'no hit yet' sentinel"
 * (see game/FindNearestSteppableNodeY.c) and fn_800B6FE0's own "no
 * candidate yet"/init sentinel (same value AccumulateSweepAgainstFaceRecordList.c
 * writes into its own record's +0xc field; unread by fn_800B6FE0's own body
 * but kept for parity with the shared "record" scratch layout this whole
 * cluster reuses) - same global, both real uses. */
extern f32 lbl_8029ED5C;
extern f32 lbl_8029ED74; /* half-width scale factor multiplied against `threshold` to pad the octree range query box on every axis - unconfirmed real value. */

typedef struct {
    s32 field0;
    u8 pad[4];
} TableEntry8;

/**
 * @note Address: 0x800B66E0
 * @note Size: 0x32C
 * @note Match: 43.08%
 *
 * Tests a segment (`record`'s own cached `self`/`other` positions,
 * `posA`/`posB` - see game/ResolveActorSweepCollision.c's own doc
 * comment for this shared `record`/`sweep` layout) against `node`'s own
 * capsule shape (a vertical cylinder with 2 flat disk caps at local
 * Y=`extentMax.y` (top) and Y=`extentMin.y` (bottom), radius from the
 * same `g_actorManager->0x4c` shape table lookup used throughout this
 * cluster). Dispatched from game/TestPointVsCollisionNode.c's own
 * type-3 (capsule) case.
 *
 * Builds `node`'s world-to-local matrix (BuildNodeWorldToLocalMtx) and transforms the
 * cached segment endpoints into `record+0xb8`/`record+0xc4` (posA/posB,
 * now in `node`-local space - X/Z distances below are relative to the
 * capsule's own central axis at local X=Z=0).
 *
 * Early-out: rejects immediately if both endpoints sit entirely above
 * the top cap's own padded Y-band (`extentMax.y - lbl_8029ED70`) or
 * entirely below the bottom cap (`extentMin.y`).
 *
 * Two near-identical ray-vs-plane tests follow (real disasm confirms
 * these are algebraically equivalent to a clean closed-form parametric
 * plane intersection, `t = (planeY - posA.y) / segDelta.y`, once
 * `lbl_8029ED78`'s role as a sign-flip constant is accounted for - the
 * paired-single form m2c can't decode was not chased byte-for-byte,
 * only its closed-form result):
 *   - top cap: only attempted if the segment moves downward
 *     (`segDelta.y <= 0`, i.e. can approach the top disk from above).
 *     Computes `t = (extentMax.y - posA.y) / segDelta.y`; if strictly
 *     inside (0,1), computes the hit point `posA + segDelta*t` and
 *     accepts if its local X/Z magnitude is within the capsule's own
 *     `radius + threshold`.
 *   - bottom cap: same idiom, only attempted if `segDelta.y >= 0`
 *     (moving upward), against `extentMin.y`.
 * If neither cap test commits, falls back to a direct "is `posB` itself
 * already inside the capsule" test: `posB`'s full 3D distance from the
 * local origin under `radius + threshold`, AND `posB.y` strictly inside
 * `(extentMin.y, extentMax.y)`.
 *
 * Real struct/field names beyond the confirmed offsets are unconfirmed.
 * NonMatching first pass, written as scalar C rather than retail's real
 * paired-single instruction selection (m2c can't decode it and this
 * function's own control flow/closed-form math needed working out from
 * disasm first) - control flow and the closed-form math for every branch
 * confirmed via full instruction cross-check against ground-truth disasm.
 * Found and fixed a real bug while landing this: game/TestPointVsCollisionNode.c's
 * own local `record` scratch buffer was undersized (0x1c bytes) for what
 * this function actually writes into it (posA/posB at +0xb8..+0xcf) -
 * widened there to fix a genuine stack-buffer overrun.
 *
 * Improved 34.3% -> 43.1% fuzzy (int register usage now byte-identical:
 * only r30/r31, matching retail exactly) via 2 confirmed register-tiebreak
 * levers: (1) `threshold`/`topBand` are read fresh AFTER the
 * BuildNodeWorldToLocalMtx/TransformPoints setup calls, not cached into
 * locals before them (retail reads them at that exact point too - caching
 * earlier forces extra callee-saved registers to survive the calls, which
 * retail's own compiled code never does); (2) `posA`/`posB` are addressed
 * directly as `record`-relative immediate offsets at every use site
 * instead of through separate pointer locals - confirmed via disasm that
 * retail never holds a persistent posA/posB pointer register anywhere in
 * the real compiled function. The remaining gap is the same paired-single-
 * vs-scalar structural difference noted above (target 812 bytes vs our
 * 552 - a real, not just register-order, size difference).
 */
s32 TestSegmentVsCapsuleNode(void *record, void *node) {
    CollisionNode *n = (CollisionNode *) node;
    u8 *rec = (u8 *) record;
    u8 mtx[0x40] __attribute__((aligned(16)));
    f32 threshold;
    f32 topBand;
    f32 radiusPlusThresh;
    f32 segDelta[3];

    BuildNodeWorldToLocalMtx(mtx, node);
    TransformPoints(mtx, rec + 0xb8, rec + 0x28, 2);

    /* threshold/topBand deliberately read fresh here, AFTER the 2 setup
     * calls above (not cached before them), and posA/posB deliberately
     * addressed directly off `rec` at every use rather than through a
     * separate pointer local - retail reads/addresses this way too
     * (confirmed via disasm: no persistent posA/posB pointer register
     * exists anywhere in the real compiled function, every access is a
     * `record`-relative immediate offset). A cached pointer/value local
     * here would force extra callee-saved registers to survive the 2
     * calls above, which retail's own compiled code doesn't do. */
    threshold = *(f32 *) (rec + 4);
    topBand = n->extentMax.y - lbl_8029ED70;

    if (((*(f32 *) (rec + 0xc8) - threshold) > topBand && (*(f32 *) (rec + 0xbc) - threshold) > topBand) ||
        ((*(f32 *) (rec + 0xc8) + threshold) < n->extentMin.y && (*(f32 *) (rec + 0xbc) + threshold) < n->extentMin.y)) {
        return 0;
    }

    {
        u8 *table = (u8 *) g_actorManager->shapeTable;
        u8 *entry = table + n->shapeIndex * 8;
        void *shapeData = *(void **) (entry + 8);
        radiusPlusThresh = *(f32 *) ((u8 *) shapeData + 0x1c) + threshold;
    }

    segDelta[0] = *(f32 *) (rec + 0xc4) - *(f32 *) (rec + 0xb8);
    segDelta[1] = *(f32 *) (rec + 0xc8) - *(f32 *) (rec + 0xbc);
    segDelta[2] = *(f32 *) (rec + 0xcc) - *(f32 *) (rec + 0xc0);

    if (!(segDelta[1] > kSegmentIntersectZero) &&
        !((segDelta[1] < kSegmentIntersectZero ? -segDelta[1] : segDelta[1]) < kSegmentIntersectEpsilon)) {
        f32 t = (n->extentMax.y - *(f32 *) (rec + 0xbc)) / segDelta[1];

        if (t > kSegmentIntersectZero && t < kSegmentIntersectOne) {
            f32 hitX = *(f32 *) (rec + 0xb8) + segDelta[0] * t;
            f32 hitZ = *(f32 *) (rec + 0xc0) + segDelta[2] * t;

            if ((hitX * hitX + hitZ * hitZ) < (radiusPlusThresh * radiusPlusThresh)) {
                return 1;
            }
        }
    }

    if (!(segDelta[1] < kSegmentIntersectZero) &&
        !((segDelta[1] < kSegmentIntersectZero ? -segDelta[1] : segDelta[1]) < kSegmentIntersectEpsilon)) {
        f32 t = (n->extentMin.y - *(f32 *) (rec + 0xbc)) / segDelta[1];

        if (t > kSegmentIntersectZero && t < kSegmentIntersectOne) {
            f32 hitX = *(f32 *) (rec + 0xb8) + segDelta[0] * t;
            f32 hitZ = *(f32 *) (rec + 0xc0) + segDelta[2] * t;

            if ((hitX * hitX + hitZ * hitZ) < (radiusPlusThresh * radiusPlusThresh)) {
                return 1;
            }
        }
    }

    {
        f32 posBx = *(f32 *) (rec + 0xc4);
        f32 posBy = *(f32 *) (rec + 0xc8);
        f32 posBz = *(f32 *) (rec + 0xcc);

        if ((posBx * posBx + posBy * posBy + posBz * posBz) < (radiusPlusThresh * radiusPlusThresh)) {
            if (posBy < n->extentMax.y && posBy > n->extentMin.y) {
                return 1;
            }
        }
    }

    return 0;
}

/* Sweep(a-vs-b)-plane clip test against `node`'s own 6-plane AABB, real
 * 3-arg signature (see game/ClipSegmentAgainstAabbPlanes.c's own doc comment) - m2c
 * mis-guesses 6 args at THIS call site since it can't decode the
 * caller's own paired-single delta computation feeding the call. */

/* Real disasm uses `ps_abs` (not a ternary/`__fabsf`-as-scalar-`fabs`) for
 * the per-axis normal-component abs below - same MWCC-intrinsic-vs-real-
 * instruction gap and same fix as game/MaybeDrawActorMarkerGeometry.c/
 * game/FindNearestSteppableNodeY.c. */
static f32 PsAbs(register f32 x) {
    register f32 result;
#ifdef __MWERKS__ // clang-format off
    asm {
        ps_abs result, x
    }
#endif // clang-format on
    return result;
}

/**
 * @note Address: 0x800B6A0C
 * @note Size: 0x388
 * @note Match: 51.61%
 *
 * Tests a segment (`record`'s cached `posA`/`posB`, see
 * game/ResolveActorSweepCollision.c's own doc comment for this shared
 * `record`/`sweep` layout) against `node`'s own face/polygon
 * shape-record list. Dispatched from game/TestPointVsCollisionNode.c
 * both for face-flagged nodes (`entry` passed as NULL, self-derives the
 * table entry from `node`'s own `shapeIndex`, same `table[idx+1].field0`
 * convention as game/TestSphereVsOrientedBoxNode.c/game/TestPointInsideConvexFaceRegion.c)
 * and for individual array-table entries (`entry` passed directly).
 *
 * Builds `node`'s world-to-local matrix (BuildNodeWorldToLocalMtx), transforms the
 * segment endpoints into `record+0xb8`/`record+0xc4` (posA/posB), caches
 * their delta at `record+0xa0..0xa8` (the same field
 * game/ResolveActorSweepCollision.c's own doc comment calls `faceDelta`),
 * then runs an early-out plane/AABB clip via the already-landed
 * game/ClipSegmentAgainstAabbPlanes.c.
 *
 * Walks every face record in the table entry's variable-length list
 * (same node/entry co-iteration idiom as game/fn_800B3C44.c/
 * game/AccumulateSweepAgainstFaceRecordList.c). For each face:
 *   - rejects the face if `dot(posA - vtx0, normal) < 0` or
 *     `dot(posB - vtx0, normal) > threshold` (`record`'s own `+0x4`
 *     field) - `vtx0` is the face's own first listed vertex, same
 *     shared-`vtx0`-for-both-tests convention as
 *     game/TestSweepVsFacePlaneAndPolygonWithThreshold.c.
 *   - otherwise projects `posB` onto the face plane along its own
 *     normal (`posB + normal * -dotB`) and runs the SAME dominant-
 *     axis-drop point-in-polygon edge test as
 *     game/TestSweepVsFacePlaneAndPolygonWithThreshold.c (shared
 *     `lbl_8029BDB8` axis table, same cross-product-per-edge loop, same
 *     `kSegmentIntersectEpsilon` tolerance) against the PROJECTED point
 *     rather than a moving sweep.
 *   - on a full pass, sets `record->0x08 = node` (the same "winner node"
 *     field game/ResolveActorSweepCollision.c/game/TestPointVsCollisionNode.c
 *     both use) and marks a running hit flag - processing continues
 *     through every remaining face rather than returning early.
 *
 * Real struct/field names beyond the confirmed offsets are unconfirmed.
 * NonMatching, improved 42.9% -> 51.6% fuzzy this pass (bonus target
 * beyond this session's original 3, picked because it unblocks
 * game/TestPointVsCollisionNode.c's own real byte-match). Written as
 * scalar C rather than retail's real paired-single instruction
 * selection (m2c can't decode it) - control flow, every field offset,
 * and the shared axis-select/cross-product idiom confirmed via full
 * instruction cross-check against ground-truth disasm. Two register-
 * tiebreak fixes applied: the per-axis normal-component abs (`ax`/`ay`/
 * `az`) is a real `PsAbs` (`ps_abs`) helper call, not a ternary - same
 * gap as game/FindNearestSteppableNodeY.c; and `posA`/`posB` are
 * declared where first genuinely needed (right after
 * `BuildNodeWorldToLocalMtx`/`TransformPoints` respectively), not
 * hoisted to function top - retail computes both addresses fresh at
 * that point rather than caching them across the whole function.
 * Remaining gap is still substantial: retail's `posB - posA` delta and
 * the corner/face math further down are real paired-single
 * (`ps_sub`/`psq_l`/`psq_st`), not yet converted from this pass's scalar
 * per-component form - a genuine follow-up, same class of work flagged
 * on game/CollectAabbNodesAlongClippedSegment.c.
 */
s32 TestSegmentVsFaceNode(void *record, void *node, void *entry) {
    CollisionNode *n = (CollisionNode *) node;
    u8 *rec = (u8 *) record;
    u8 mtx[0x40] __attribute__((aligned(16)));
    f32 threshold = *(f32 *) (rec + 4);
    u8 *tableEntry = (u8 *) entry;
    u8 *arrBase, *faceNode, *cur;
    f32 *posA, *posB;
    u16 faceCount;
    s32 hit = 0;
    s32 i;

    if (tableEntry == NULL) {
        TableEntry8 *table = (TableEntry8 *) g_actorManager->shapeTable;
        tableEntry = (u8 *) (void *) (s32) table[n->shapeIndex + 1].field0;
    }

    BuildNodeWorldToLocalMtx(mtx, node);
    posA = (f32 *) (rec + 0xb8);
    TransformPoints(mtx, posA, rec + 0x28, 2);
    posB = (f32 *) (rec + 0xc4);
    *(f32 *) (rec + 0xa0) = posB[0] - posA[0];
    *(f32 *) (rec + 0xa4) = posB[1] - posA[1];
    *(f32 *) (rec + 0xa8) = posB[2] - posA[2];

    if (!ClipSegmentAgainstAabbPlanes(node, posA, posB)) {
        return 0;
    }

    arrBase = tableEntry + 0x30;
    faceNode = arrBase + *(u16 *) (tableEntry + 0x20) * 0xc;
    cur = faceNode + *(u16 *) (tableEntry + 0x22) * 0xc;
    faceCount = *(u16 *) (tableEntry + 0x24);

    for (i = 0; i < faceCount; i++) {
        u16 vtxCount = *(u16 *) cur;
        u16 *idxArr = (u16 *) (cur + 2);
        f32 *normal = (f32 *) faceNode;
        f32 *vtx0 = (f32 *) (arrBase + idxArr[0] * 0xc);
        f32 dotA = (posA[0] - vtx0[0]) * normal[0] + (posA[1] - vtx0[1]) * normal[1] + (posA[2] - vtx0[2]) * normal[2];
        s32 faceHit = 0;

        if (dotA >= kSegmentIntersectZero) {
            f32 dotB = (posB[0] - vtx0[0]) * normal[0] + (posB[1] - vtx0[1]) * normal[1] + (posB[2] - vtx0[2]) * normal[2];

            if (dotB <= threshold) {
                f32 ax = PsAbs(normal[0]);
                f32 ay = PsAbs(normal[1]);
                f32 az = PsAbs(normal[2]);
                s32 axis, axisA, axisB;
                f32 proj[3];
                f32 lastA, lastB;
                u16 lastIdx;
                f32 *lastVtx;
                s32 j;

                proj[0] = posB[0] - normal[0] * dotB;
                proj[1] = posB[1] - normal[1] * dotB;
                proj[2] = posB[2] - normal[2] * dotB;

                if (ax > ay) {
                    axis = (ax > az) ? 0 : 2;
                } else if (ay > az) {
                    axis = 1;
                } else {
                    axis = 2;
                }

                if (normal[axis] > kSegmentIntersectZero) {
                    axisB = lbl_8029BDB8[axis * 2 + 0];
                    axisA = lbl_8029BDB8[axis * 2 + 1];
                } else {
                    axisA = lbl_8029BDB8[axis * 2 + 0];
                    axisB = lbl_8029BDB8[axis * 2 + 1];
                }

                lastIdx = idxArr[vtxCount - 1];
                lastVtx = (f32 *) (arrBase + lastIdx * 0xc);
                lastB = lastVtx[axisB];
                lastA = lastVtx[axisA];

                faceHit = 1;
                for (j = 0; j < vtxCount; j++) {
                    f32 *vtx = (f32 *) (arrBase + idxArr[j] * 0xc);
                    f32 curB = vtx[axisB];
                    f32 curA = vtx[axisA];
                    f32 edgeB = curB - lastB;
                    f32 edgeA = curA - lastA;
                    f32 cross = edgeB * (proj[axisA] - lastA) - edgeA * (proj[axisB] - lastB);

                    if (cross > kSegmentIntersectEpsilon) {
                        faceHit = 0;
                        break;
                    }
                    lastB = curB;
                    lastA = curA;
                }
            }
        }

        if (faceHit) {
            *(void **) (rec + 8) = node;
            hit = 1;
        }

        faceNode += 0xc;
        cur += (vtxCount + 1) * 2;
    }

    return hit;
}

/* not independently landed - shape test dispatched for face/polygon
 * candidates (flag bit 0x80, and each 0x20-flagged array-table entry),
 * matching this cluster's usual (record, node, entry) shape-test call
 * shape (entry may be NULL for the "whole node is one face" case). */
/* not independently landed - shape test for type-3 (capsule) nodes. */

/**
 * @note Address: 0x800B6D94
 * @note Size: 0x24C
 * @note Match: 82.29%
 *
 * A point-vs-node shape test, same family as game/TestVerticalProbeVsCollisionNode.c/
 * game/ResolveActorSweepCollision.c (`node`'s own flags @0x10, shapeIndex @0x14,
 * extents min @0x20/0x24/0x28 and max @0x2c/0x30/0x34, position
 * @0x38/0x3c/0x40). `self` carries a Vec3 at @0x38/0x3c/0x40 (copied
 * into a small local "record" together with `pos` and `threshold`,
 * then passed by address to `TestSegmentVsFaceNode`/`TestSegmentVsCapsuleNode` - same
 * (record, node[, entry]) call shape used throughout this cluster).
 *
 * - If `node` has flag bit 0x80 (face/polygon), dispatches straight to
 *   `TestSegmentVsFaceNode(record, node, NULL)`.
 * - Otherwise walks `node`'s array-table entries
 *   (`g_actorManager->0x4c[node->shapeIndex]`, each via its own `+0x2c`
 *   "next" field), dispatching every entry with flag bit 0x20 to
 *   `TestSegmentVsFaceNode(record, node, entry)` - returning 1 immediately on the
 *   first hit. If the table exists but no entry hits, returns 0
 *   outright (unlike game/fn_800B32D0.c's sibling dispatcher, which
 *   falls through to the type-based tests below even after an
 *   unsuccessful table walk).
 * - Only when `node` has no array table at all does it fall through to
 *   `node`'s own 2-bit type field: type 2 is a sphere test (`|node's
 *   position - pos|^2 < (shapeData->0x1c * node->0x68 + threshold)^2`,
 *   the same `shapeData->0x1c` radius lookup as game/ResolveSweepVsCapsuleNode.c,
 *   scaled by a node-local factor `node->0x68`); type 3 dispatches to
 *   `TestSegmentVsCapsuleNode(record, node)`; types 0/1 build `node`'s local matrix
 *   (`BuildNodeWorldToLocalMtx`) and transform `pos` into it, testing the threshold-
 *   padded local point against `node`'s own local min/max extents
 *   directly (no polygon/footprint test, unlike game/TestVerticalProbeVsCollisionNode.c's
 *   own types 0/1 - this is a plain padded-AABB containment check).
 *
 * `node` is now a real `CollisionNode *` (see include/game/CollisionNode.h);
 * `node->scale.x`'s exact meaning is best-effort ("scale factor" per its
 * multiplicative use against the shape radius). NonMatching, improved
 * 39.3% -> 82.3% fuzzy this pass: every branch's real math and control
 * flow (including the array-table early-return asymmetry vs
 * game/fn_800B32D0.c) confirmed via full instruction cross-check against
 * ground-truth disasm and m2c.
 *
 * TWO real bugs found and fixed this pass (see inline comments at their
 * exact sites below): (1) `record`'s own +0x28/+0x34 "posA/posB" segment-
 * endpoint fields (self's world position, then `pos`) were never
 * populated - every callee reading them (TestSegmentVsFaceNode/
 * TestSegmentVsCapsuleNode, and this function's own default-case
 * TransformPoints call) was reading uninitialized stack garbage; (2)
 * `record` itself was undersized (0xd0 bytes, from an earlier pass) -
 * ground-truth disasm's real 0x1c0-byte stack frame only makes sense as
 * the FULL 0x160-byte `sweep`-shaped struct game/ResolveActorSweepCollision.c
 * uses for this identical shared record layout, so widened accordingly.
 * The type-2 (sphere) case's squared-distance math is real Gekko paired-
 * single SIMD (`ps_sub`/`ps_mul`/`ps_madd`/`ps_sum0`, same idiom as
 * game/ComputeDistanceHelpers.c/game/ResolveCircleOverlapXZ.c) - m2c can't decode
 * it, hand-transcribed from ground-truth disasm as an inline asm block.
 * Still NonMatching: TestSegmentVsFaceNode is unlanded, so full byte-
 * match isn't attempted; the remaining ~115 real diffs are register/
 * instruction-scheduling residuals (a load-both-then-store-both ordering
 * on the self/pos word copies, a couple of register-numbering swaps in
 * the paired-single math) not yet chased further.
 */
s32 TestPointVsCollisionNode(void *self, void *node, f32 *pos, f32 threshold) {
    CollisionNode *n = (CollisionNode *) node;
    /* REVISED this pass: the earlier "0xd0 bytes, not the full 0x160"
     * sizing was itself wrong - ground-truth disasm's real stack frame
     * (0x1c0 vs the 0xd0-sized version's 0x130) is only explained by the
     * FULL 0x160-byte `sweep`-shaped struct game/ResolveActorSweepCollision.c
     * uses for this exact same shared (self, threshold, ..., posA, posB)
     * record layout - even though this function itself only ever reads/
     * writes up to +0xcf, retail declares the real struct TYPE as its
     * local (not a byte-count-trimmed array), so its full `sizeof`
     * still reserves the stack space regardless of which fields this
     * particular caller touches. */
    u8 record[0x160] __attribute__((aligned(4)));
    void *entry;

    *(void **) (record + 0x00) = self;
    *(f32 *) (record + 0x04) = threshold;
    /* Real stack-buffer-overrun-fix bug found this pass: record's own
     * +0x28/+0x34 segment-endpoint fields (self's own world position,
     * then `pos`) were never populated here - TestSegmentVsFaceNode/
     * TestSegmentVsCapsuleNode (and this function's own default-case
     * TransformPoints call, +0x28..+0x3f as its 2-point source) all read
     * these fields as their real world-space input, so every one of
     * their calls was reading uninitialized stack garbage. Confirmed via
     * m2c against ground-truth disasm (`self->unk38/3c/40`, `pos->unk0/
     * 4/8` written to these exact offsets before any branch). Also raw
     * u32 word copies (not f32) - retail's real disasm uses plain lwz/
     * stw here, not lfs/stfs, confirming these are treated as bare
     * relocated bytes, not floating-point loads. Statement order matters
     * too: retail populates this segment BEFORE the +0x08..+0x18
     * zero/sentinel fields below, not after. */
    *(u32 *) (record + 0x28) = *(u32 *) ((u8 *) self + 0x38);
    *(u32 *) (record + 0x2c) = *(u32 *) ((u8 *) self + 0x3c);
    *(u32 *) (record + 0x30) = *(u32 *) ((u8 *) self + 0x40);
    *(u32 *) (record + 0x34) = *(u32 *) (pos + 0);
    *(u32 *) (record + 0x38) = *(u32 *) (pos + 1);
    *(u32 *) (record + 0x3c) = *(u32 *) (pos + 2);
    *(s32 *) (record + 0x08) = 0;
    *(f32 *) (record + 0x0c) = lbl_8029ED5C;
    *(f32 *) (record + 0x10) = kSegmentIntersectZero;
    *(f32 *) (record + 0x14) = kSegmentIntersectZero;
    *(f32 *) (record + 0x18) = kSegmentIntersectZero;

    if (n->flags & 0x80) {
        return TestSegmentVsFaceNode(record, node, NULL);
    }

    entry = (void *) (s32) GetArrayElementField0xC(
        g_actorManager->shapeTable, n->shapeIndex);
    if (entry != NULL) {
        for (; entry != NULL; entry = *(void **) ((u8 *) entry + 0x2c)) {
            if ((*(u8 *) ((u8 *) entry + 0xc) & 0x20) &&
                TestSegmentVsFaceNode(record, node, entry) != 0) {
                return 1;
            }
        }
        return 0;
    }

    /* Case bodies written in this specific order (default, 3, 2) because
     * MWCC lays out a switch's case bodies in SOURCE TEXTUAL order after
     * the dispatch chain, not numeric order - ground-truth disasm shows
     * retail's default-case code immediately after the dispatch, with
     * case 2's body last (near the function's very end); the dispatch
     * comparisons themselves are unaffected (still value-based, not
     * position-based) so this is purely a code-layout/register-pressure
     * fix, not a logic change. */
    switch (n->flags & 3) {
    default: {
        u8 mtx[0x40];
        /* Retail transforms BOTH `record`'s own posA (self's position,
         * +0x28) AND posB (`pos`, +0x34) through `mtx` in one 2-point
         * TransformPoints call - the exact same (record, mtx, count=2)
         * shape TestSegmentVsFaceNode/TestSegmentVsCapsuleNode use for
         * their own segment endpoints - writing the results back into
         * this same shared buffer at +0xb8 (posA', discarded - only
         * `pos`'s own transform is actually tested below) and +0xc4
         * (posB', the local-space point this switch case really wants).
         * Confirmed via m2c against ground-truth disasm: a plain
         * `TransformPoints(mtx, local, pos, 1)` into a separate small
         * local (this cluster's earlier guess) is numerically equivalent
         * but not the real call shape - it also explained an entire
         * unexplained ~0x70-byte stack-frame-size gap once fixed. */
        Vec *localPos = (Vec *) (record + 0xc4);

        BuildNodeWorldToLocalMtx(mtx, node);
        TransformPoints(mtx, record + 0xb8, record + 0x28, 2);

        if ((localPos->x + *(f32 *) (record + 0x04)) < n->extentMin.x ||
            (localPos->x - *(f32 *) (record + 0x04)) > n->extentMax.x ||
            (localPos->y + *(f32 *) (record + 0x04)) < n->extentMin.y ||
            (localPos->y - *(f32 *) (record + 0x04)) > n->extentMax.y ||
            (localPos->z + *(f32 *) (record + 0x04)) < n->extentMin.z ||
            (localPos->z - *(f32 *) (record + 0x04)) > n->extentMax.z) {
            return 0;
        }
        return 1;
    }
    case 3:
        return TestSegmentVsCapsuleNode(record, node);
    case 2: {
        u8 *shapeEntry = (u8 *) ((u8 *) g_actorManager->shapeTable) +
                          (n->shapeIndex * 8);
        void *shapeData = *(void **) (shapeEntry + 8);
        /* Real Gekko paired-single squared-distance idiom (same ps_sub/
         * ps_mul/ps_madd/ps_sum0 shape as game/ComputeDistanceHelpers.c/
         * game/ResolveCircleOverlapXZ.c) - `n->pos` vs `record`'s own copy of `pos`
         * at +0x34 (not `pos` directly - matches this cluster's usual
         * "read through the shared record buffer" convention). m2c can't
         * decode paired-single, hand-transcribed from ground-truth disasm. */
        register f32 *a = &n->pos.x;
        register f32 *b = (f32 *) (record + 0x34);
        register f32 xy, z1;
        register f32 distSq;
#ifdef __MWERKS__ // clang-format off
        ASM {
            psq_l    xy, 0(a), 0, 0
            psq_l    z1, 0(b), 0, 0
            ps_sub   xy, xy, z1
            psq_l    z1, 8(a), 1, 0
            psq_l    distSq, 8(b), 1, 0
            ps_sub   z1, z1, distSq
            ps_mul   xy, xy, xy
            ps_madd  z1, z1, z1, xy
            ps_sum0  distSq, z1, xy, xy
        }
#endif // clang-format on
        {
            f32 radius = *(f32 *) ((u8 *) shapeData + 0x1c) * n->scale.x + *(f32 *) (record + 0x04);
            if (distSq < (radius * radius)) {
                return 1;
            }
            return 0;
        }
    }
    }
}

 /* half-width scale factor multiplied against `threshold` to pad the octree range
                           * query box on every axis - unconfirmed real value. */

/**
 * @note Address: 0x800B6FE0
 * @note Size: 0x348
 * @note Match: 15.36% (43/280 instructions)
 *
 * NonMatching: prologue shape itself differs (retail uses a plain fixed
 * `stwu` frame, this compile uses a dynamic stack-realignment prologue -
 * `clrlwi`/`subfic`/`stwux`), cascading through the whole function. Was
 * 23.86% before this file's own fusion (game/fn_800B6FE0.c ->
 * TestNodeCollisionCluster.c) - a real register-pressure/prologue shift
 * from sharing a TU with 3 siblings, not chased further given the
 * pre-fusion match was already far from close.
 *
 * Collects every `CollisionNode` within `threshold` of the segment from
 * `actor`'s own cached position (`actor+0x38`, the same AABB-shaped
 * record layout as `CollisionNode` itself - `extentMin`@0x20/`extentMax`@0x2c/
 * `pos`@0x38) to `*pos`, returning them spliced into a singly-linked
 * result list via each node's own `resultNext` field (same convention as
 * every other search in this cluster).
 *
 * Builds an axis-aligned query box from `actor`'s own `pos +/- extentMin/
 * extentMax`, padded by `threshold * lbl_8029ED74` on every axis, and
 * range-queries the world octree (`g_actorManager->poolNodeListHead`) via
 * the already-landed `QueryCollisionTreeRange` (mask `0x104`). Walks the
 * returned candidate chain (NOT the octree's own sibling `next` - the
 * `resultNext` field QueryCollisionTreeRange already spliced), skipping
 * `actor`'s own node (pointer-identity self-exclusion) and any node with
 * `COLLISION_NODE_FLAG_TABLE_ENTRY` set.
 *
 * Populates a shared "record" scratch (same layout as the sibling
 * `TestSegmentVsFaceNode`/`TestSegmentVsCapsuleNode` callees expect: +0
 * self, +4 threshold, +8 winner-node out slot, +0x28/+0x34 the raw
 * world-space point pair `actor->pos`/`*pos`) once up front, then per
 * candidate:
 *   - `COLLISION_NODE_FLAG_FACE` nodes: `TestSegmentVsFaceNode(record,
 *     node, NULL)` (self-derives its own table entry from `node`'s
 *     `shapeIndex`).
 *   - otherwise, looks up `node`'s own array-table entry chain via
 *     `GetArrayElementField0xC(g_actorManager->shapeTable, node->
 *     shapeIndex)`; if one exists, walks it (`entry+0x2c` next pointer),
 *     testing each entry whose own `+0xc` flag byte has bit `0x20` set via
 *     `TestSegmentVsFaceNode(record, node, entry)`, stopping at the first
 *     hit.
 *   - otherwise dispatches on `node->flags & 3` (same box/quad(0-1),
 *     sphere(2), capsule(3) convention as `TestVerticalProbeVsCollisionNode`):
 *     types 0/1 build `node`'s world-to-local matrix and transform the
 *     stashed point pair into `record+0xb8`/`record+0xc4`, then test
 *     whether the local-space `*pos` point (posB, `record+0xc4`) falls
 *     within `node`'s own `extentMin/extentMax` padded by `threshold` on
 *     each axis (a simple point-vs-padded-AABB test, `posA`/`actor->pos`
 *     is transformed too but never read back); type 3 forwards straight
 *     to `TestSegmentVsCapsuleNode`; type 2 runs the same inline
 *     `radius*node->scale.x + threshold` XZ-distance sphere test as this
 *     cluster's other type-2 branches (`TestVerticalProbeVsCollisionNode`),
 *     using the node's own world `pos`/point B directly (no local-space
 *     transform needed for a sphere).
 *
 * On any hit, splices `node` onto the accumulating result list (via
 * `resultNext`) and continues to the next candidate (no early return -
 * every matching candidate in the queried box is collected).
 *
 * `node`/`actor` are now real `CollisionNode *`/offset-cast pointers per
 * this cluster's established conventions (see include/game/CollisionNode.h).
 * NonMatching first pass, written as scalar C rather than retail's real
 * paired-single instruction selection for the delta/box-overlap math (same
 * class of gap already documented on game/TestSegmentVsFaceNode.c/
 * game/TestSegmentVsCapsuleNode.c in this exact cluster) - every field
 * offset, flag bit, and helper call argument confirmed via full
 * instruction cross-check against ground-truth disasm
 * (build/GKREB2/asm/auto_01_800B6FE0_text.s).
 */
CollisionNode *fn_800B6FE0(void *actor, Vec *pos, f32 threshold) {
    u8 *a = (u8 *) actor;
    f32 pad = lbl_8029ED74 * threshold;
    f32 boxMin[3];
    f32 boxMax[3];
    CollisionNode *node;
    CollisionNode *result = NULL;
    u8 mtx[0x40] __attribute__((aligned(16)));
    u8 record[0xd0];

    boxMin[0] = *(f32 *) (a + 0x38) + *(f32 *) (a + 0x20) - pad;
    boxMin[1] = *(f32 *) (a + 0x3c) + *(f32 *) (a + 0x24) - pad;
    boxMin[2] = *(f32 *) (a + 0x40) + *(f32 *) (a + 0x28) - pad;
    boxMax[0] = *(f32 *) (a + 0x38) + *(f32 *) (a + 0x2c) + pad;
    boxMax[1] = *(f32 *) (a + 0x3c) + *(f32 *) (a + 0x30) + pad;
    boxMax[2] = *(f32 *) (a + 0x40) + *(f32 *) (a + 0x34) + pad;

    node = (CollisionNode *) QueryCollisionTreeRange(
        g_actorManager->poolNodeListHead, boxMin, boxMax, 0x104);
    if (node == NULL) {
        return NULL;
    }

    *(void **) (record + 0x00) = actor;
    *(f32 *) (record + 0x04) = threshold;
    *(void **) (record + 0x08) = NULL;
    *(f32 *) (record + 0x0c) = lbl_8029ED5C;
    *(f32 *) (record + 0x28) = *(f32 *) (a + 0x38);
    *(f32 *) (record + 0x2c) = *(f32 *) (a + 0x3c);
    *(f32 *) (record + 0x30) = *(f32 *) (a + 0x40);
    *(f32 *) (record + 0x34) = pos->x;
    *(f32 *) (record + 0x38) = pos->y;
    *(f32 *) (record + 0x3c) = pos->z;

    while (node != NULL) {
        CollisionNode *next = node->resultNext;
        s32 hit = 0;

        if ((void *) node != actor) {
            u32 flags = node->flags;

            if (flags & COLLISION_NODE_FLAG_TABLE_ENTRY) {
                /* excluded entirely */
            } else if (flags & COLLISION_NODE_FLAG_FACE) {
                hit = TestSegmentVsFaceNode(record, node, NULL);
            } else {
                u8 *entry = (u8 *) (void *) (s32) GetArrayElementField0xC(
                    (u8 *) g_actorManager->shapeTable, node->shapeIndex);

                if (entry != NULL) {
                    while (entry != NULL) {
                        if (entry[0xc] & 0x20) {
                            hit = TestSegmentVsFaceNode(record, node, entry);
                        }
                        if (hit != 0) {
                            break;
                        }
                        entry = *(u8 **) (entry + 0x2c);
                    }
                } else {
                    s32 shapeType = flags & COLLISION_NODE_FLAG_SHAPE_KIND_MASK;

                    if (shapeType == 2) {
                        u8 *shapeEntry = (u8 *) g_actorManager->shapeTable + node->shapeIndex * 8;
                        u8 *shapeData = *(u8 **) (shapeEntry + 8);
                        f32 radius = *(f32 *) (shapeData + 0x1c);
                        f32 paddedRadius = radius * node->scale.x + threshold;
                        f32 dx = node->pos.x - pos->x;
                        f32 dz = node->pos.z - pos->z;

                        hit = ((dx * dx + dz * dz) < (paddedRadius * paddedRadius)) ? 1 : 0;
                    } else if (shapeType == 3) {
                        hit = TestSegmentVsCapsuleNode(record, node);
                    } else {
                        BuildNodeWorldToLocalMtx(mtx, node);
                        TransformPoints(mtx, record + 0xb8, record + 0x28, 2);

                        hit = 1;
                        if (*(f32 *) (record + 0xc4) + threshold < node->extentMin.x) {
                            hit = 0;
                        } else if (*(f32 *) (record + 0xc4) - threshold > node->extentMax.x) {
                            hit = 0;
                        } else if (*(f32 *) (record + 0xc8) + threshold < node->extentMin.y) {
                            hit = 0;
                        } else if (*(f32 *) (record + 0xc8) - threshold > node->extentMax.y) {
                            hit = 0;
                        } else if (*(f32 *) (record + 0xcc) + threshold < node->extentMin.z) {
                            hit = 0;
                        } else if (*(f32 *) (record + 0xcc) - threshold > node->extentMax.z) {
                            hit = 0;
                        }
                    }
                }
            }
        }

        if (hit) {
            node->resultNext = result;
            result = node;
        }
        node = next;
    }

    return result;
}
