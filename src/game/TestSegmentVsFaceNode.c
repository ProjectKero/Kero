#include <dolphin/types.h>
#include "game/CollisionNode.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/TransformPoints.h"
#include "game/ClipSegmentAgainstAabbPlanes.h"
#include "game/ActorManager.h"

extern u8 lbl_8029BDB8[8]; /* per-dominant-axis "other two axes" index table - see game/TestSweepVsFacePlaneAndPolygon.c's own comment */
extern const f32 kSegmentIntersectZero;
extern const f32 kSegmentIntersectEpsilon;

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

typedef struct {
    s32 field0;
    u8 pad[4];
} TableEntry8;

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
