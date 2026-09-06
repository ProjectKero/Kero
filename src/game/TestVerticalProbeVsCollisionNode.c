#include <dolphin/types.h>
#include <math.h>
#include "game/CollisionNode.h"
#include "game/TransformPoint.h"
#include "game/TransformPoints.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/BuildNodeLocalToWorldMtx.h"

extern void *g_actorManager;
extern const f32 kSegmentIntersectEpsilon; /* small positive epsilon, 1e-7f */
extern const f32 kSegmentIntersectZero; /* 0.0f */
/* small constant, already declared elsewhere in this cluster as an
 * "unconfirmed corner-push scale" (see game/ResolveSweepVsQuadFootprint.c) - reused here
 * for two more, apparently unrelated roles: the lower probe point's Y
 * offset below `pos`, and (separately) the upper bound a solved fraction
 * must stay under to count as a hit. Same address/value, different
 * caller-specific meaning - a real small-epsilon-style SDK constant
 * retail reuses across several distinct "close enough" tests. */
extern const f32 kSegmentIntersectOne;
extern f32 kHalf; /* 0.5f */

/* not independently landed - real signature/behavior unconfirmed. Called
 * here a 2nd time right before the final world-space commit, mirroring
 * game/ResolveActorSweepCollision.c's own identical (mtx, node) re-derive-transform call
 * right after a face hit - presumably produces the inverse/reverse
 * transform needed to map the local-space hit point this function solves
 * for back out to world space. */

/**
 * @note Address: 0x800B3F90
 * @note Size: 0x558
 *
 * A 4-way shape test dispatched on `node`'s own low 2 flag bits (`node->
 * 0x10 & 3`) - the "bigger, not yet attempted" switch flagged for this
 * cluster. `node` is the same AABB+position record family used throughout
 * this cluster (flags @0x10, shapeIndex @0x14, extents min @0x20/0x24/0x28
 * and max @0x2c/0x30/0x34, position @0x38/0x3c/0x40 - see game/
 * ResolveActorSweepCollision.c's own driver comment for the confirmed field layout).
 * `unused` is a genuine pointer at both call sites found so far (still
 * inside an unclaimed function, `auto_01_800114F4_text.s`) but is never
 * read anywhere in this function's own body - kept only for signature
 * parity with however that (not yet identified) caller's shape-test table
 * is shaped. `pos` is the point being tested; `out` (may be NULL - guarded
 * before every write) receives the world-space contact point on a hit;
 * `threshold` extends the probe upward.
 *
 * Builds `node`'s own local-space matrix (`BuildNodeWorldToLocalMtx`) and transforms 2
 * vertical probe points - `(pos.x, pos.y+threshold, pos.z)` and
 * `(pos.x, pos.y-kSegmentIntersectOne, pos.z)` - into it via `TransformPoints`,
 * then dispatches by `node`'s 2-bit type field. NOTE: this dispatch
 * convention is its own, independent of game/ResolveActorSweepCollision.c's driver
 * (which treats types 0/1/2 uniformly as one "quad" case and only 3 as
 * "capsule") - here type 2 gets its own dedicated branch, and only 0/1
 * share code with 3's initial fraction solve:
 *
 * - Types 0/1/3 (shared code): solves for the fraction `t` along the
 *   probe segment (from the upper to the lower probe, in local space)
 *   where the segment crosses `node`'s local Y boundary
 *   (`node->0x30`, treated here as a canonical local-space "1.0 unit"
 *   plane per the confirmed [[kero_ps_math_asm_blocks|homogeneous-w
 *   convention]] this project has already found in game/Vec3NormalizeH.c
 *   - a bare `1.0` is subtracted here too, confirmed real via full
 *   instruction cross-check, not a translation artifact), rejecting
 *   degenerate/wrong-sign denominators and requiring
 *   `0 < t < kSegmentIntersectOne`. On success, lerps the local-space hit point
 *   `posB_local + t*(posA_local - posB_local)`, then:
 *   - type 3: accepts if the hit point's local XZ falls within `node`'s
 *     own shape radius (`g_actorManager->0x4c[node->shapeIndex]`'s
 *     `+8`-pointed-to shape data's `+0x1c` field) of the local origin - a
 *     circle-footprint containment test, same shape-data lookup idiom as
 *     game/ResolveSweepVsCapsuleNode.c's own `shapeData->0x1c` radius field.
 *   - types 0/1: accepts if the hit point's local XZ falls inside
 *     `node`'s own AABB top-face footprint (4 XZ corners built directly
 *     from `node`'s min/max extents at its local top, `node->0x30`) via
 *     the standard 4-edge cross-product convex-quad test, same idea as
 *     game/ResolveSweepVsQuadFootprint.c's quad footprint but built straight from the
 *     AABB fields instead of an external shape query. Retail implements
 *     this as a partial-increment-counter form capped by short-circuit
 *     exits (2 unrolled edges per outer loop iteration, `var_r5 >= 4` to
 *     accept) - reproduced here as a plain equivalent 4-edge loop, fully
 *     confirmed behaviorally identical (any single failing edge fails the
 *     whole test either way).
 * - Type 2 (own branch, no fraction pre-solve): builds `node`'s AABB
 *   center, offsets by `node`'s own position to get a world-space sphere
 *   center, and runs a standard ray-vs-sphere discriminant test of the
 *   probe direction (`posA_local - posB_local`) against that center from
 *   `posB_local`, using the same `shapeData->0x1c` radius field (no
 *   `threshold` added, unlike game/ResolveSweepVsCapsuleNode.c's own capsule test).
 *   `disc = lenSq*(radius^2 - |centerDelta|^2) + dot^2` (the `|centerDelta|^2`
 *   term also carries the same confirmed `+1.0` homogeneous-w bias as
 *   above). On `disc >= 0`, solves the near root
 *   `t = (dot - sqrt(disc)) / lenSq` and accepts if `t < kSegmentIntersectOne`
 *   (retail only checks this upper bound here, asymmetric with the
 *   0/1/3 branch's both-sided check - confirmed via disasm, not a
 *   simplification).
 *
 * On any accepted hit, re-derives `node`'s transform (`BuildNodeLocalToWorldMtx`,
 * mirroring game/ResolveActorSweepCollision.c's own identical post-hit call) and
 * transforms the local-space hit point back to world space into `*out`
 * via `TransformPoint`.
 *
 * `node` is now a real `CollisionNode *` (see include/game/CollisionNode.h)
 * rather than a raw offset-cast pointer; `BuildNodeLocalToWorldMtx`'s exact purpose is best-effort (see its own extern
 * comment). NonMatching: every instruction in every branch (including the
 * 2-bit-field dispatch, the homogeneous-w `+1.0` terms, and the
 * asymmetric type-2 bound check) was cross-checked against ground-truth
 * disasm; retail's paired-single register math (dz/dy/dx packed 2-per-
 * register, the `ps_sum0` dot-product-fold idiom, 3x Newton-Raphson
 * `rsqrte` refine for type 2's sqrt) is rewritten as plain scalar C with
 * `sqrtf` (same tradeoff as game/ResolveSweepVsQuadFootprint.c), and the box-footprint
 * loop is written as its simpler proven-equivalent form rather than
 * retail's literal partial-increment-counter shape - no byte-match
 * attempted.
 */
s32 TestVerticalProbeVsCollisionNode(void *node, void *unused, f32 *pos, f32 *out, f32 threshold) {
    CollisionNode *n = (CollisionNode *) node;
    f32 probes[2][3];
    u8 mtx[0x40] __attribute__((aligned(16)));
    f32 *posBLocal;
    f32 *posALocal;
    f32 delta[3];
    u32 shapeType;
    f32 hitLocal[3];
    s32 hit = 0;

    probes[0][0] = pos[0];
    probes[0][1] = pos[1] + threshold;
    probes[0][2] = pos[2];
    probes[1][0] = pos[0];
    probes[1][1] = pos[1] - kSegmentIntersectOne;
    probes[1][2] = pos[2];

    BuildNodeWorldToLocalMtx(mtx, node);
    TransformPoints(mtx, probes, probes, 2);

    posBLocal = probes[0];
    posALocal = probes[1];
    delta[0] = posALocal[0] - posBLocal[0];
    delta[1] = posALocal[1] - posBLocal[1];
    delta[2] = posALocal[2] - posBLocal[2];

    shapeType = n->flags & 3;

    if (shapeType == 2) {
        f32 minX = n->extentMin.x, minY = n->extentMin.y, minZ = n->extentMin.z;
        f32 maxX = n->extentMax.x, maxY = n->extentMax.y, maxZ = n->extentMax.z;
        f32 worldCenter[3];
        f32 deltaC[3];
        f32 lenSq, dot, distSqPlus1, radius, disc;
        void *shapeEntry, *shapeData;

        worldCenter[0] = (minX + maxX) * kHalf + n->pos.x;
        worldCenter[1] = (minY + maxY) * kHalf + n->pos.y;
        worldCenter[2] = (minZ + maxZ) * kHalf + n->pos.z;

        deltaC[0] = worldCenter[0] - posBLocal[0];
        deltaC[1] = worldCenter[1] - posBLocal[1];
        deltaC[2] = worldCenter[2] - posBLocal[2];

        lenSq = delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2];
        dot = deltaC[0] * delta[0] + deltaC[1] * delta[1] + deltaC[2] * delta[2];
        /* the trailing +1.0f is real - see doc comment */
        distSqPlus1 = deltaC[0] * deltaC[0] + deltaC[1] * deltaC[1] + deltaC[2] * deltaC[2] + 1.0f;

        shapeEntry = (u8 *) (*(u8 **) ((u8 *) g_actorManager + 0x4c)) + (n->shapeIndex * 8);
        shapeData = *(void **) ((u8 *) shapeEntry + 8);
        radius = *(f32 *) ((u8 *) shapeData + 0x1c);

        disc = lenSq * (radius * radius - distSqPlus1) + dot * dot;
        if (disc >= kSegmentIntersectZero) {
            f32 t = (dot - sqrtf(disc)) / lenSq;

            if (t < kSegmentIntersectOne) {
                hitLocal[0] = delta[0] * t + posBLocal[0];
                hitLocal[1] = delta[1] * t + posBLocal[1];
                hitLocal[2] = delta[2] * t + posBLocal[2];
                hit = 1;
            }
        }
    } else {
        f32 maxY = n->extentMax.y;
        f32 denom = delta[1] * kSegmentIntersectOne;
        f32 absDenom = (denom < kSegmentIntersectZero) ? -denom : denom;

        if (absDenom >= kSegmentIntersectEpsilon && denom <= kSegmentIntersectZero) {
            f32 t = (maxY - 1.0f - posBLocal[1] * kSegmentIntersectOne) / denom;

            if (t > kSegmentIntersectZero && t < kSegmentIntersectOne) {
                hitLocal[0] = delta[0] * t + posBLocal[0];
                hitLocal[1] = delta[1] * t + posBLocal[1];
                hitLocal[2] = delta[2] * t + posBLocal[2];

                if (shapeType == 3) {
                    void *shapeEntry = (u8 *) (*(u8 **) ((u8 *) g_actorManager + 0x4c)) +
                                        (n->shapeIndex * 8);
                    void *shapeData = *(void **) ((u8 *) shapeEntry + 8);
                    f32 radius = *(f32 *) ((u8 *) shapeData + 0x1c);

                    hit = (hitLocal[0] * hitLocal[0] + hitLocal[2] * hitLocal[2]) <
                          (radius * radius);
                } else {
                    /* types 0/1: AABB top-face footprint, 4-edge cross-product test */
                    f32 minX = n->extentMin.x, minZ = n->extentMin.z;
                    f32 maxX = n->extentMax.x, maxZ = n->extentMax.z;
                    f32 cornerX[4];
                    f32 cornerZ[4];
                    f32 prevX, prevZ;
                    s32 k;
                    s32 inside = 1;

                    cornerX[0] = minX;
                    cornerX[1] = maxX;
                    cornerX[2] = maxX;
                    cornerX[3] = minX;
                    cornerZ[0] = maxZ;
                    cornerZ[1] = maxZ;
                    cornerZ[2] = minZ;
                    cornerZ[3] = minZ;
                    prevX = cornerX[3];
                    prevZ = cornerZ[3];

                    for (k = 0; k < 4; k++) {
                        f32 edgeX = cornerX[k] - prevX;
                        f32 edgeZ = cornerZ[k] - prevZ;
                        f32 cross = edgeX * (hitLocal[2] - prevZ) - edgeZ * (hitLocal[0] - prevX);

                        if (cross >= kSegmentIntersectZero) {
                            inside = 0;
                            break;
                        }
                        prevX = cornerX[k];
                        prevZ = cornerZ[k];
                    }
                    hit = inside;
                }
            }
        }
    }

    if (hit) {
        BuildNodeLocalToWorldMtx(mtx, node);
        TransformPoint(out, hitLocal, mtx);
        return 1;
    }

    return 0;
}
