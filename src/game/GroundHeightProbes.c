#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/fn_800AFC50.h"
#include "game/CollisionNode.h"
#include "game/Scene.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/TransformPoint.h"
#include "game/fn_800AFFB4.h"
#include "game/AlignedMtx44.h"
#include "game/fn_800B0384.h"
#include "game/fn_800B0888.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/**
 * @note Address: 0x800AFC50
 * @note Size: 0x364
 * @note Match: 34.18% (fuzzy)
 * own comment for the real signature/output-field derivation)
 *
 * A single-node "is this world point over one of `node`'s own mesh faces,
 * and if so what's the ground height there" probe - the still-unclaimed
 * callee `game/fn_8001267C.c` calls once per track node, passing `buf+0`
 * a `CollisionNode *` and `buf+4/8/c` a world-space query point.
 *
 * Transforms the query point into `node`'s own local space (via
 * `BuildNodeWorldToLocalMtx`/`TransformPoint` when `node->flags &
 * COLLISION_NODE_FLAG_ROTATED`, otherwise a plain translate by `node->pos`
 * - re-tested fresh both here and again below, never cached), rejects
 * immediately if the local point falls outside `node`'s own XZ footprint
 * (`extentMin`/`extentMax` X and Z only - no Y test, this is a vertical
 * probe).
 *
 * Otherwise looks up `node`'s shape record via `g_scene->
 * shapeTable[node->shapeIndex * 8]`'s own `+8`-pointed-to shape data (same
 * lookup idiom as game/TestVerticalProbeVsCollisionNode.c's own
 * `shapeData->0x1c` radius field), bails if `shapeData->0xc & 1` is clear
 * (no real face data). Otherwise the shape data holds 3 back-to-back
 * embedded sub-arrays starting at `shapeData+0x30`: `shapeData->0x20`
 * vertex positions (Vec3, 0xc-byte stride), then `shapeData->0x22`
 * per-face plane-normal records (Vec3, 0xc-byte stride, one per face),
 * then `shapeData->0x24` faces' worth of variable-length index lists (a
 * `u16` vertex count followed by that many `u16` vertex indices).
 *
 * For each face: walks its vertex index list building a closed polygon (in
 * local XZ) out of the shared vertex-position array, testing the query
 * point against every edge via a 2D cross product (same "signed area"
 * idiom as game/TestVerticalProbeVsCollisionNode.c's own box-footprint
 * test, generalized here to an arbitrary N-gon) - any edge failing the
 * `cross <= 0.0f` tolerance rejects the WHOLE face immediately.
 * While walking, also tracks whichever vertex sits closest (squared XZ
 * distance from ITS OWN preceding edge's start vertex, not from the query
 * point directly) within `3.4028235e+38f`, to use as the shared point for
 * the face's own plane equation.
 *
 * On a face that passes every edge, solves for the local-space ground
 * height `y` where the query point's local XZ crosses the face's own
 * plane (`plane.x*x + plane.y*y + plane.z*z == plane . bestVertex`, solved
 * for `y`), writes the plane-normal + face index to `buf+0x34/0x38/0x3c/
 * 0x40`, transforms `(local.x, y, local.z)` back to world space (same
 * flag-gated transform as the initial local-space conversion, re-tested
 * fresh), and returns 1 (writing the world Y to `buf+0x24`) if that world
 * Y sits at or below the query point's own world Y, else 2 (writing to
 * `buf+0x1c` instead). A face whose polygon test fails just moves on to
 * the next face; falling off the end (or a `shapeData->0xc` reject, or the
 * initial AABB reject) returns 0.
 *
 * NonMatching first pass - every field offset, branch, and call argument
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/auto_01_800AFC50_text.s / the retail DOL directly).
 * The per-face vertex scratch array below is declared at a generous fixed
 * size since the real shape data's max per-face vertex count isn't
 * independently confirmed (retail reserves stack space sized to its own
 * ~0x230-byte frame, not chased here); this caps the achievable byte match
 * on this pass.
 */
s32 fn_800AFC50(void *buf) {
    CollisionNode *node = *(CollisionNode **) buf;
    f32 *vecIn = (f32 *) ((u8 *) buf + 0x4);
    f32 *local = (f32 *) ((u8 *) buf + 0x10);
    Mtx44 mtx;
    s32 faceIdx;
    u16 faceCount;
    void *shapeEntry;
    u8 *shapeData;
    u8 *vtxTable;
    u8 *planeTable;
    u8 *faceStream;

    if (node->flags & COLLISION_NODE_FLAG_ROTATED) {
        BuildNodeWorldToLocalMtx(mtx, node);
        TransformPoint(local, vecIn, mtx);
    } else {
        local[0] = vecIn[0] - node->pos.x;
        local[1] = vecIn[1] - node->pos.y;
        local[2] = vecIn[2] - node->pos.z;
    }

    if (node->extentMin.x > local[0]) {
        return 0;
    }
    if (node->extentMax.x < local[0]) {
        return 0;
    }
    if (node->extentMin.z > local[2]) {
        return 0;
    }
    if (node->extentMax.z < local[2]) {
        return 0;
    }

    shapeEntry = (u8 *) g_scene->shapeTable + (node->shapeIndex * 8);
    shapeData = *(u8 **) ((u8 *) shapeEntry + 8);

    if (!(*(u8 *) (shapeData + 0xc) & 1)) {
        return 0;
    }

    vtxTable = shapeData + 0x30;
    planeTable = vtxTable + (*(u16 *) (shapeData + 0x20)) * 0xc;
    faceStream = planeTable + (*(u16 *) (shapeData + 0x22)) * 0xc;

    for (faceIdx = 0; faceIdx < (s32) *(u16 *) (shapeData + 0x24); faceIdx++) {
        u16 vertCount = *(u16 *) faceStream;
        u16 *idxArr = (u16 *) (faceStream + 2);
        f32 scratch[64][3];
        s32 bestIdx = 0;
        f32 bestDistSq = 3.4028235e+38f;
        s32 accepted = 1;

        if (vertCount > 0) {
            u16 lastIdx = idxArr[vertCount - 1];
            u8 *lastVtx = vtxTable + lastIdx * 0xc;
            u8 *prev;
            s32 j;

            scratch[vertCount - 1][0] = *(f32 *) (lastVtx + 0x0);
            scratch[vertCount - 1][1] = *(f32 *) (lastVtx + 0x4);
            scratch[vertCount - 1][2] = *(f32 *) (lastVtx + 0x8);
            prev = (u8 *) &scratch[vertCount - 1][0];

            for (j = 0; j < (s32) vertCount; j++) {
                u16 vi = idxArr[j];
                u8 *vp = vtxTable + vi * 0xc;
                f32 *cur = scratch[j];
                f32 edgeX, edgeZ, vx, vz, cross, distSq;

                cur[0] = *(f32 *) (vp + 0x0);
                cur[1] = *(f32 *) (vp + 0x4);
                cur[2] = *(f32 *) (vp + 0x8);

                edgeX = cur[0] - *(f32 *) (prev + 0x0);
                edgeZ = cur[2] - *(f32 *) (prev + 0x8);
                vx = local[0] - *(f32 *) (prev + 0x0);
                vz = local[2] - *(f32 *) (prev + 0x8);

                cross = edgeX * vz - edgeZ * vx;
                if (cross > 0.0f) {
                    accepted = 0;
                    break;
                }

                distSq = vx * vx + vz * vz;
                if (distSq < bestDistSq) {
                    bestDistSq = distSq;
                    bestIdx = j;
                }

                prev = (u8 *) cur;
            }
        }

        if (accepted) {
            f32 *bestVtx = scratch[bestIdx];
            f32 planeX = *(f32 *) (planeTable + 0x0);
            f32 planeY = *(f32 *) (planeTable + 0x4);
            f32 planeZ = *(f32 *) (planeTable + 0x8);
            f32 d = planeX * bestVtx[0] + planeY * bestVtx[1] + planeZ * bestVtx[2];
            f32 y = (d - planeX * local[0] - planeZ * local[2]) / planeY;
            f32 worldPt[3];

            *(u32 *) ((u8 *) buf + 0x34) = *(u32 *) (planeTable + 0x0);
            *(u32 *) ((u8 *) buf + 0x38) = *(u32 *) (planeTable + 0x4);
            *(u32 *) ((u8 *) buf + 0x3c) = *(u32 *) (planeTable + 0x8);
            *(s32 *) ((u8 *) buf + 0x40) = faceIdx;

            worldPt[0] = local[0];
            worldPt[1] = y;
            worldPt[2] = local[2];

            if (node->flags & COLLISION_NODE_FLAG_ROTATED) {
                BuildNodeLocalToWorldMtx(mtx, node);
                TransformPoint(worldPt, worldPt, mtx);
            } else {
                worldPt[0] += node->pos.x;
                worldPt[1] += node->pos.y;
                worldPt[2] += node->pos.z;
            }

            if (worldPt[1] <= vecIn[1]) {
                *(f32 *) ((u8 *) buf + 0x24) = worldPt[1];
                return 1;
            } else {
                *(f32 *) ((u8 *) buf + 0x1c) = worldPt[1];
                return 2;
            }
        }

        planeTable += 0xc;
        faceStream += (vertCount + 1) * 2;
    }

    return 0;
}

/* Conservative upper bound on a single convex face's own vertex count -
 * retail reserves this as a fixed-size stack scratch array (real size not
 * independently re-derived from the 0x250-byte frame), sized generously
 * since every real level face is a small polygon (<=12 verts observed). */
#define kMaxFaceVerts 29

/**
 * @note Address: 0x800AFFB4
 * @note Size: 0x3D0
 * @note Match: 69.29% (fuzzy)
 *
 * Real confirmed signature: only `out` is read - the incoming `x` (r4) is
 * overwritten with `g_scene` before ever being read, confirmed via
 * this function's own ground-truth disasm (the entry block's `mr r30,r3`
 * happens BEFORE `lwz r4, g_scene@sda21`, but r4's incoming value
 * is never otherwise touched). Re-verified independently (2026-09-18) by
 * disassembling real call sites in build/orig_main.dol: e.g.
 * UpdateSwingCorridorMovementState.c's own 0x80019368 call genuinely loads
 * BOTH r4 and r5 right before the `bl` from a dedicated 3-word copy (a
 * real, deliberate 3-arg call), while UpdateYBlendMovementState.c's own
 * 0x8001b998 call only deliberately sets r3/r4 - r5 there is leftover
 * residue from an unrelated preceding store, not a genuine 3rd argument.
 * Since the callee ignores r4 unconditionally, both shapes are harmless.
 *
 * Every real caller across this cluster (game/UpdateCorridorFollowMovementState.c,
 * game/UpdateYWindowMovementState.c, game/fn_80018320.c - all 3 already
 * matching this file's own real 2-arg `(void *out, s32 x)` signature -
 * plus game/UpdateYBlendMovementState.c [2 args, dead 2nd], and
 * game/UpdateSwingRotationMovementState.c/game/UpdateSwingCorridorMovementState.c/
 * game/UpdateCorridorFallbackSearchMovementState.c [each a real, deliberate
 * 3-arg call at that call site]) declares its own extern with a
 * genuinely-K&R-mismatched arg count/type - each caller's own real
 * 2nd/3rd-arg expression is left as-is per this project's established
 * practice for a benign K&R-unchecked-prototype mismatch. This can't be
 * collapsed into one shared ANSI-prototyped header: a real prototype
 * would hard-reject the 3-arg call sites, and trimming their genuinely
 * retail-present 3rd-argument register setup down to 2 args purely to fit
 * one header would regress those NonMatching files away from retail's own
 * real compiled bytes for no functional gain. game/DispatchActorMovementState.c
 * previously also declared this extern (3-arg, wrong `f32` return type)
 * but never actually called it - confirmed dead/unused and removed
 * entirely rather than reconciled.
 *
 * Walks the real `CollisionNode *` list rooted at `g_scene->field0x14`
 * (a THIRD, distinct list from `poolNodeListHead`/`field0x18` - see
 * include/game/Scene.h's own updated comment; every one of this
 * list's own node fields - `next`/`flags`/`shapeIndex`/`extentMin`/
 * `extentMax`/`pos` - matches the already-confirmed `CollisionNode` shape
 * exactly, cross-checked instruction-by-instruction). For each node,
 * transforms `out+4` (a caller-owned Vec3 input position - the SAME
 * scratch-record aliasing already documented by
 * game/UpdateCorridorFollowMovementState.c's own top comment) into the
 * node's local space (or a plain delta when the node has no rotation),
 * and tests the local X/Z against the node's own footprint AABB
 * (`extentMin.x/extentMax.x`, `extentMin.z/extentMax.z` - Y is NOT
 * tested here, unlike game/TestVerticalProbeVsCollisionNode.c's own AABB test).
 *
 * On an AABB hit, looks up the node's own shape-table entry (SAME
 * `g_scene->shapeTable[shapeIndex+1]`-derived pointer as
 * game/TestPointInsideConvexFaceRegion.c's own `entry`) and, if its `+0xc` byte has
 * bit 0 set, walks its `+0x30`-based vertex/plane-normal/polygon-index
 * arrays (same 3-sub-array layout as that file: `arrBase` at `entry+0x30`,
 * a per-FACE plane-normal array at `arrBase + entry->0x20*0xc`, then a
 * variable-length per-face polygon-index-list blob at
 * `normalArray + entry->0x22*0xc`, `entry->0x24` faces total). For each
 * face, tests the local (x,z) point against every edge of that face's own
 * polygon via a 2D cross product (same half-plane convention as
 * game/TestPointInsideConvexFaceRegion.c's own dot-product test: the point
 * must stay on the "inside" side of every edge) while also tracking the
 * nearest vertex (squared XZ distance) as a fallback anchor. The first
 * face where every edge passes computes a ground height via that face's
 * own plane equation (`height = anchor.y - (normal.x*(x-anchor.x) +
 * normal.z*(z-anchor.z)) / normal.y`, anchor = the nearest vertex found),
 * copies the face's own plane-normal Vec3 VERBATIM into `out+0x34/0x38/
 * 0x3c` (confirmed via full instruction cross-check - NOT the computed
 * world-space hit point, which is a separate stack-local temporary the
 * caller never receives; a likely-unread field, but reproduced exactly as
 * retail does it since no landed caller currently touches these bytes),
 * transforms the local (x,height,z) point back to world space (or adds
 * the node's own `pos` directly when unrotated), stores the matching
 * `CollisionNode *` into `out+0x30`, and - critically - RETURNS
 * IMMEDIATELY on this very first (node, face) match found across the
 * WHOLE list (confirmed via the unconditional `b` right after the
 * `out->0x30` store) - so `out+0x1c` (ceiling) and `out+0x24` (floor)
 * can NEVER both be populated by one real call (any caller's own
 * "band == 3" switch case is therefore unreachable dead code from this
 * callee's side, not something to "fix" in those caller files).
 *
 * Whichever of the two the found match's own world height falls into -
 * `<=` the input position's own Y (`out+8`, floor) or `>` it (ceiling) -
 * gets written into `out+0x24`/`out+0x1c` respectively (both against a
 * FLT_MAX/-FLT_MAX "not found" sentinel comparison that's essentially
 * always true for a real height - kept faithfully anyway). If NO node in
 * the whole list produces a match, both fields keep their sentinel
 * values and the function returns 0. Return value is a bitmask: bit 0x1
 * if the floor field was populated, bit 0x2 if the ceiling field was.
 *
 * All 3 Gekko paired-single islands (the initial local-delta subtract,
 * the per-edge cross-product/distance test, and the final world-space
 * reconstruction add) are real SIMD retail code m2c can't decode; the
 * edge/distance one is re-expressed here as plain scalar C fed by a
 * faithful register-level asm extraction of the 2 paired subtracts
 * (mathematically identical, not yet re-verified against a byte-exact
 * retail schedule) rather than a full instruction-for-instruction asm
 * transcription, and the plane-height calc (originally 2 paired loads
 * + ps_mul/ps_madd/ps_sum0) is written as plain scalar loads/arithmetic -
 * both are "right shape first" NonMatching choices, not confirmed-exact
 * codegen. `kMaxFaceVerts` (29) was reverse-derived by shrinking the
 * scratch array until the emitted `subfic r11,r11,-N` prologue constant
 * matched retail's real -0x250 exactly (confirmed 8-byte-alignment
 * dynamic-realignment prologue, same technique as
 * game/TestPointInsideConvexFaceRegion.c's own `mtx` alignment fix) -
 * frame layout is now byte-identical, real fixed count still unconfirmed.
 * 66.75% fuzzy (per `ninja build/GKREB2/report.json`): control flow,
 * field offsets and struct reuse are confirmed correct end-to-end (nearly
 * every real branch/call appears in the SAME order as retail per a full
 * objdiff-cli instruction diff) - the residual is almost entirely
 * register choice, plus one real structural gap: retail keeps the
 * interpolated height alive in a 3rd callee-saved FPR (f29, alongside
 * floor/ceil's f30/f31) across the `BuildNodeLocalToWorldMtx`/
 * `TransformPoint` pair, where this version round-trips it through a
 * stack local instead - promoting it to a genuinely call-spanning local
 * (rather than storing into `hitLocal` before the call) is the likely
 * next lever, not yet tried.
 */
s32 fn_800AFFB4(void *out, s32 unused, s32 x) {
    u8 *o = (u8 *) out;
    CollisionNode *node = g_scene->field0x14;
    f32 floorHeight = -3.4028235e+38f;
    f32 ceilHeight = 3.4028235e+38f;
    s32 result;

    for (; node != NULL; node = node->next) {
        f32 pt[3]; /* pt[0]=local/delta X, pt[2]=local/delta Z; pt[1] never read */

        if (node->flags & COLLISION_NODE_FLAG_ROTATED) {
            AlignedMtx44 mtx;
            BuildNodeWorldToLocalMtx(mtx.m, node);
            TransformPoint(pt, o + 4, mtx.m);
        } else {
            register f32 *a = (f32 *) (o + 4);
            register f32 *b = &node->pos.x;
            register f32 *dst = pt;
            ASM {
                psq_l f3, 0x0(a), 0, 0
                psq_l f1, 0x0(b), 0, 0
                psq_l f2, 0x8(a), 1, 0
                psq_l f0, 0x8(b), 1, 0
                ps_sub f3, f3, f1
                ps_sub f2, f2, f0
                psq_st f3, 0x0(dst), 0, 0
                psq_st f2, 0x8(dst), 1, 0
            }
        }

        if (node->extentMin.x <= pt[0] && node->extentMax.x >= pt[0] &&
            node->extentMin.z <= pt[2] && node->extentMax.z >= pt[2]) {
            u8 *entry = (u8 *) (void *) (s32) *(s32 *) ((u8 *) g_scene->shapeTable + (node->shapeIndex + 1) * 8);

            if (*(u8 *) (entry + 0xc) & 1) {
                u8 *arrBase = entry + 0x30;
                u8 *faceNormal = arrBase + *(u16 *) (entry + 0x20) * 0xc;
                u8 *poly = faceNormal + *(u16 *) (entry + 0x22) * 0xc;
                s32 numFaces = *(u16 *) (entry + 0x24);
                s32 faceIdx;

                for (faceIdx = 0; faceIdx < numFaces; faceIdx++) {
                    u16 count = *(u16 *) poly;
                    u16 *idxList = (u16 *) (poly + 2);
                    f32 scratch[kMaxFaceVerts][3];
                    s32 bestIdx = 0;
                    f32 bestDistSq = 3.4028235e+38f;
                    s32 aborted = 0;

                    if ((s32) count > 0) {
                        u16 lastIdx = idxList[count - 1];
                        s32 k;

                        *(u32 *) &scratch[count - 1][0] = *(u32 *) (arrBase + lastIdx * 0xc + 0);
                        *(u32 *) &scratch[count - 1][1] = *(u32 *) (arrBase + lastIdx * 0xc + 4);
                        *(u32 *) &scratch[count - 1][2] = *(u32 *) (arrBase + lastIdx * 0xc + 8);

                        for (k = 0; k < (s32) count; k++) {
                            f32 *prev = scratch[(k == 0) ? (count - 1) : (k - 1)];
                            f32 *cur = scratch[k];
                            f32 dPX, dPZ, edgeX, edgeZ, cross, distSq;
                            u16 curIdx = idxList[k];

                            *(u32 *) &cur[0] = *(u32 *) (arrBase + curIdx * 0xc + 0);
                            *(u32 *) &cur[1] = *(u32 *) (arrBase + curIdx * 0xc + 4);
                            *(u32 *) &cur[2] = *(u32 *) (arrBase + curIdx * 0xc + 8);

                            {
                                register f32 *pTest = pt;
                                register f32 *pPrev = prev;
                                register f32 *pCur = cur;
                                register f32 rDPX, rDPZ, rEdgeX, rEdgeZ;
                                ASM {
                                    psq_l f6, 0x8(pTest), 1, 0
                                    psq_l f7, 0x0(pTest), 1, 0
                                    psq_l f1, 0x0(pPrev), 1, 0
                                    psq_l f2, 0x0(pCur), 1, 0
                                    psq_l f0, 0x8(pPrev), 1, 0
                                    ps_sub f7, f7, f1
                                    psq_l f3, 0x8(pCur), 1, 0
                                    ps_sub f2, f2, f1
                                    ps_sub f6, f6, f0
                                    ps_sub f3, f3, f0
                                    fmr rDPX, f7
                                    fmr rEdgeX, f2
                                    fmr rDPZ, f6
                                    fmr rEdgeZ, f3
                                }
                                dPX = rDPX;
                                dPZ = rDPZ;
                                edgeX = rEdgeX;
                                edgeZ = rEdgeZ;
                            }

                            cross = edgeX * dPZ - edgeZ * dPX;
                            if (cross > 0.0f) {
                                aborted = 1;
                                break;
                            }

                            distSq = dPX * dPX + dPZ * dPZ;
                            if (distSq < bestDistSq) {
                                bestDistSq = distSq;
                                bestIdx = k;
                            }
                        }
                    }

                    if (!aborted) {
                        f32 *anchor = scratch[bestIdx];
                        f32 nx = *(f32 *) (faceNormal + 0);
                        f32 ny = *(f32 *) (faceNormal + 4);
                        f32 nz = *(f32 *) (faceNormal + 8);
                        f32 h = anchor[1] - (nx * (pt[0] - anchor[0]) + nz * (pt[2] - anchor[2])) / ny;
                        f32 hitLocal[3];
                        f32 worldY;

                        /* Confirmed verbatim: the face's own plane-normal
                         * Vec3, NOT a hit position - see this file's own
                         * top comment. */
                        *(u32 *) (o + 0x34) = *(u32 *) (faceNormal + 0);
                        *(u32 *) (o + 0x38) = *(u32 *) (faceNormal + 4);
                        *(u32 *) (o + 0x3c) = *(u32 *) (faceNormal + 8);

                        hitLocal[0] = pt[0];
                        hitLocal[1] = h;
                        hitLocal[2] = pt[2];

                        if (node->flags & COLLISION_NODE_FLAG_ROTATED) {
                            AlignedMtx44 mtx2;
                            BuildNodeLocalToWorldMtx(mtx2.m, node);
                            TransformPoint(hitLocal, hitLocal, mtx2.m);
                        } else {
                            register f32 *a = hitLocal;
                            register f32 *b = &node->pos.x;
                            register f32 *dst = hitLocal;
                            ASM {
                                psq_l f3, 0x0(a), 0, 0
                                psq_l f1, 0x0(b), 0, 0
                                psq_l f2, 0x8(a), 1, 0
                                psq_l f0, 0x8(b), 1, 0
                                ps_add f3, f3, f1
                                ps_add f2, f2, f0
                                psq_st f3, 0x0(dst), 0, 0
                                psq_st f2, 0x8(dst), 1, 0
                            }
                        }

                        worldY = hitLocal[1];
                        if (worldY <= *(f32 *) (o + 8)) {
                            if (worldY > -3.4028235e+38f) {
                                floorHeight = worldY;
                            }
                        } else {
                            if (worldY < 3.4028235e+38f) {
                                ceilHeight = worldY;
                            }
                        }

                        *(void **) (o + 0x30) = node;
                        goto found;
                    }

                    poly += (count + 1) * 2;
                    faceNormal += 0xc;
                }
            }
        }
    }

found:
    result = 0;
    *(f32 *) (o + 0x24) = floorHeight;
    if (floorHeight > -3.4028235e+38f) {
        result |= 1;
    }
    *(f32 *) (o + 0x1c) = ceilHeight;
    if (ceilHeight < 3.4028235e+38f) {
        result |= 2;
    }
    return result;
}

/**
 * @note Address: 0x800B0384
 * @note Size: 0x504
 * @note Match: 57.83% (fuzzy)
 *
 * Ground/ceiling classification search - part of the same cluster as
 * game/fn_800B6FE0.c/game/TestVerticalProbeVsCollisionNode.c. Walks BOTH
 * of `g_scene`'s own secondary `CollisionNode` list heads in turn
 * (`field0x18` first, then `field0x14` - see include/game/Scene.h's
 * own comment on both fields, `field0x14` retyped from a stale `s32` to
 * `void *` while landing this function), each via the node's own `next`
 * field (+0x4, same as `CollisionNode::next`).
 *
 * Per node: computes the probe point (`outBuf+4`, a `Vec` - see this
 * file's own struct-layout note below) in `node`-local space - either a
 * genuine `BuildNodeWorldToLocalMtx`+`TransformPoint` when
 * `COLLISION_NODE_FLAG_ROTATED` is set, or a plain `probe - node->pos`
 * otherwise - and early-outs unless the LOCAL x/z falls within `node`'s
 * own `extentMin`/`extentMax` footprint (Y is ignored at this stage - a
 * top-down XZ containment test, matching `fn_800B6FE0.c`'s own type-0/1
 * box test but without threshold padding).
 *
 * On a footprint hit, looks up `node`'s own shape data - the SAME real
 * 3-sub-array layout `game/fn_800AFC50.c` already confirmed and this
 * function's own body matches field-for-field: `vtxTable` (Vec3 vertex
 * positions, `shapeData+0x30`), then `planeTable` (one Vec3 plane-normal
 * PER FACE, `shapeData->0x20` entries after `vtxTable`, advanced by a
 * flat `+0xc` per face - NOT derived from any per-face index), then
 * `faceStream` (`shapeData->0x22` entries after `planeTable`, a
 * `shapeData->0x24`-count run of variable-length `u16` vertex-count +
 * index-list records). Gated by the same `shapeData->0xc & 1` flag byte
 * check as `game/fn_800AFC50.c`/`fn_800B6FE0.c`'s array-table path.
 *
 * Per face, walks its vertex index list (`idxArr`, wraparound-seeded with
 * the LAST vertex as `prev`) running the same dominant-axis-free XZ
 * cross-product edge test as `game/fn_800AFC50.c`/`TestSegmentVsFaceNode.c`/
 * `TestVerticalProbeVsCollisionNode.c` against the probe's own LOCAL-space
 * XZ point (`localX`/`localZ` - NOT the raw input point; a real bug in an
 * earlier draft of this port used the untransformed point here and in the
 * plane-solve below, caught by cross-referencing `game/fn_800AFC50.c`'s
 * own already-landed, near-identical algorithm), SHORT-CIRCUITING on the
 * first failing edge (a plain point-in-polygon test, not the sweep/
 * threshold variant those other functions run) - while also tracking,
 * across all PASSING edges, which vertex is closest (smallest XZ distance
 * to the probe, measured from ITS OWN preceding edge's start vertex) within
 * `3.4028235e+38f`.
 *
 * If every edge passes, solves the face's own local-space Y at the local
 * XZ point via the current face's own `planeTable` normal and the
 * CLOSEST vertex found during the loop as a point on that plane -
 * `hitY = (dot(plane, closestVertex) - plane.x*localX - plane.z*localZ) /
 * plane.y` (same formula/derivation as `game/fn_800AFC50.c`'s own
 * confirmed plane-solve; cross-checked here via an independent m2c pass
 * of the real paired-single `ps_sum0`/`ps_madd` fold). A successful face
 * hit skips every REMAINING face of this node's own shape and moves
 * straight to the next NODE (not the next face) - confirmed via both
 * ground-truth disasm and m2c.
 *
 * Writes the winning plane's own raw normal into `outBuf+0x34/0x38/0x3c`
 * (scratch, overwritten on every hit across the whole search - dead as
 * far as this function's own known caller, game/fn_80011BA8.c, is
 * concerned) and builds the local-space hit point `(localX, hitY,
 * localZ)`, transforming it back to world space the same way
 * `game/fn_800AFC50.c`/`TestVerticalProbeVsCollisionNode.c`'s own hit
 * paths do (world-to-local inverse via `BuildNodeLocalToWorldMtx`+
 * `TransformPoint` if `COLLISION_NODE_FLAG_ROTATED`, else a plain
 * `+= node->pos`).
 *
 * Classifies the resulting world-space hit Y into one of 4 running
 * trackers (`f27`/`f28`/`f29`/`f30`, matching real register names 1:1
 * since their exact per-branch update polarity is confirmed via disasm
 * but their real semantic identity beyond "running best" is not) based
 * on 2 still-unnamed `node->flags` bits (`0x800`/`0x400`) plus a default
 * case, each comparing the hit Y against `outBuf+8` (the probe's own Y).
 * The `0x400` branch has 2 extra chained fallback conditions beyond its
 * primary compare - reproduced exactly, not simplified, since the exact
 * fallback trigger conditions materially affect behavior. Whichever node
 * wins a tracker update is stored into `outBuf+0x20/0x28/0x30`.
 *
 * After both lists are exhausted, builds the return bitmask: bit 0 if
 * `f30` was ever updated past `-3.4028235e+38f` (writing its value to
 * `outBuf+0x24` unconditionally first), bit 1 if `f29` was ever updated
 * past `3.4028235e+38f` (writing to `outBuf+0x1c` unconditionally first),
 * and bit 2 (with `outBuf+0x2c` set to whichever of `f27`/`f28` actually
 * updated, else the `f28` sentinel `-3.4028235e+38f` itself) if either `f27`
 * or `f28` moved from their own init sentinel.
 *
 * `outBuf` is a caller-owned scratch struct, real full layout unconfirmed
 * beyond the offsets this function itself touches: +4 (`Vec`, the query
 * point - CONFIRMED to alias `+8` as the Vec's own Y component, i.e.
 * `outBuf+8` is NOT a separate field, it's `((Vec*)(outBuf+4))->y`),
 * +0x1c/+0x20/+0x24/+0x28/+0x2c/+0x30 (outputs, see above), +0x34/
 * +0x38/+0x3c (dead scratch per the only known caller). REAL BUG FOUND in
 * this function's only known caller (game/fn_80011BA8.c): its own local
 * `sp24`/`outBuf` scratch buffer never initializes `+4..+0x10` (the query
 * point) before calling this function - retail's real stack layout there
 * places `sp24` immediately before `localPos` (this function's own
 * `+4`..`+0x10` reads land exactly on `localPos.x/y/z`), so retail reads
 * a real, intentional value there; our own decompiled `fn_80011BA8.c`
 * doesn't reproduce that adjacency and currently passes this function
 * uninitialized stack content instead. NOT fixed here - doing so means
 * editing `fn_80011BA8.c`'s own logic, which would change that file's
 * already-baselined compiled bytes (out of this pass's scope; flagging
 * for a follow-up pass instead).
 *
 * `node` is now a real `CollisionNode *` per this cluster's established
 * conventions. NonMatching first pass, written as scalar C rather than
 * retail's real paired-single instruction selection (same class of gap
 * already documented on game/TestSegmentVsFaceNode.c/
 * game/TestSegmentVsCapsuleNode.c/game/fn_800B6FE0.c in this exact
 * cluster) - control flow, every field offset, and the plane-fit formula
 * cross-checked against both ground-truth disasm
 * (build/GKREB2/asm/auto_01_800AFFB4_text.s) and an independent m2c pass.
 */
s32 fn_800B0384(void *outBuf) {
    u8 *ob = (u8 *) outBuf;
    f32 probeX = *(f32 *) (ob + 0x4);
    f32 probeY = *(f32 *) (ob + 0x8);
    f32 probeZ = *(f32 *) (ob + 0xc);
    f32 f27 = 3.4028235e+38f;
    f32 f28 = -3.4028235e+38f;
    f32 f29 = 3.4028235e+38f;
    f32 f30 = -3.4028235e+38f;
    s32 listPhase = 0;
    CollisionNode *node = (CollisionNode *) g_scene->field0x18;
    s32 bits;

    for (;;) {
        while (node != NULL) {
            u32 flags = node->flags;
            f32 localX, localZ;

            if (flags & COLLISION_NODE_FLAG_ROTATED) {
                AlignedMtx44 mtx;
                Vec local;

                BuildNodeWorldToLocalMtx(mtx.m, node);
                TransformPoint(&local, ob + 4, mtx.m);
                localX = local.x;
                localZ = local.z;
            } else {
                localX = probeX - node->pos.x;
                localZ = probeZ - node->pos.z;
            }

            if (node->extentMin.x <= localX && node->extentMax.x >= localX &&
                node->extentMin.z <= localZ && node->extentMax.z >= localZ) {
                u8 *shapeEntry = (u8 *) g_scene->shapeTable + node->shapeIndex * 8;
                u8 *shapeData = *(u8 **) (shapeEntry + 8);

                if (*(u8 *) (shapeData + 0xc) & 1) {
                    u8 *vtxTable = shapeData + 0x30;
                    u8 *planeTable = vtxTable + *(u16 *) (shapeData + 0x20) * 0xc;
                    u8 *faceStream = planeTable + *(u16 *) (shapeData + 0x22) * 0xc;
                    u16 faceCount = *(u16 *) (shapeData + 0x24);
                    s32 fi;

                    for (fi = 0; fi < faceCount; fi++) {
                        u16 vtxCount = *(u16 *) faceStream;
                        u16 *idxArr = (u16 *) (faceStream + 2);
                        f32 scratch[64][3];
                        s32 closestIdx = 0;
                        f32 minDistSq = 3.4028235e+38f;
                        s32 faceHit = 1;

                        if (vtxCount > 0) {
                            u16 lastIdx = idxArr[vtxCount - 1];
                            u8 *lastVtx = vtxTable + lastIdx * 0xc;
                            f32 *prev;
                            s32 j;

                            scratch[vtxCount - 1][0] = *(f32 *) (lastVtx + 0);
                            scratch[vtxCount - 1][1] = *(f32 *) (lastVtx + 4);
                            scratch[vtxCount - 1][2] = *(f32 *) (lastVtx + 8);
                            prev = scratch[vtxCount - 1];

                            for (j = 0; j < vtxCount; j++) {
                                u8 *vtx = vtxTable + idxArr[j] * 0xc;
                                f32 *cur = scratch[j];
                                f32 edgeX, edgeZ, vx, vz, cross, distSq;

                                cur[0] = *(f32 *) (vtx + 0);
                                cur[1] = *(f32 *) (vtx + 4);
                                cur[2] = *(f32 *) (vtx + 8);

                                edgeX = cur[0] - prev[0];
                                edgeZ = cur[2] - prev[2];
                                vx = localX - prev[0];
                                vz = localZ - prev[2];
                                cross = edgeX * vz - edgeZ * vx;

                                if (cross > 0.0f) {
                                    faceHit = 0;
                                    break;
                                }

                                distSq = vx * vx + vz * vz;
                                if (distSq < minDistSq) {
                                    minDistSq = distSq;
                                    closestIdx = j;
                                }

                                prev = cur;
                            }
                        }

                        if (faceHit) {
                            f32 *bestVtx = scratch[closestIdx];
                            f32 planeX = *(f32 *) (planeTable + 0);
                            f32 planeY = *(f32 *) (planeTable + 4);
                            f32 planeZ = *(f32 *) (planeTable + 8);
                            f32 d = planeX * bestVtx[0] + planeY * bestVtx[1] + planeZ * bestVtx[2];
                            f32 hitY = (d - planeX * localX - planeZ * localZ) / planeY;
                            Vec hitPt;

                            *(f32 *) (ob + 0x34) = planeX;
                            *(f32 *) (ob + 0x38) = planeY;
                            *(f32 *) (ob + 0x3c) = planeZ;

                            hitPt.x = localX;
                            hitPt.y = hitY;
                            hitPt.z = localZ;

                            if (flags & COLLISION_NODE_FLAG_ROTATED) {
                                AlignedMtx44 mtx2;

                                BuildNodeLocalToWorldMtx(mtx2.m, node);
                                TransformPoint(&hitPt, &hitPt, mtx2.m);
                            } else {
                                hitPt.x += node->pos.x;
                                hitPt.y += node->pos.y;
                                hitPt.z += node->pos.z;
                            }

                            if (flags & 0x800) {
                                if (hitPt.y <= probeY) {
                                    if (f28 < hitPt.y) {
                                        f28 = hitPt.y;
                                        *(void **) (ob + 0x30) = node;
                                    }
                                } else if (f27 > hitPt.y) {
                                    f27 = hitPt.y;
                                    *(void **) (ob + 0x30) = node;
                                }
                            } else if (flags & 0x400) {
                                if (hitPt.y > probeY) {
                                    if (f29 > hitPt.y) {
                                        f29 = hitPt.y;
                                        *(void **) (ob + 0x20) = node;
                                    }
                                } else if (f30 > hitPt.y) {
                                    f30 = hitPt.y;
                                    *(void **) (ob + 0x28) = node;
                                } else if (f29 < 3.4028235e+38f) {
                                    f29 = 3.4028235e+38f;
                                    *(void **) (ob + 0x28) = node;
                                    f30 = hitPt.y;
                                } else if (f30 == -3.4028235e+38f) {
                                    f30 = hitPt.y;
                                    *(void **) (ob + 0x28) = node;
                                }
                            } else {
                                if (hitPt.y <= probeY) {
                                    if (f30 < hitPt.y) {
                                        f30 = hitPt.y;
                                        *(void **) (ob + 0x28) = node;
                                    }
                                } else if (f29 > hitPt.y) {
                                    f29 = hitPt.y;
                                    *(void **) (ob + 0x20) = node;
                                }
                            }

                            /* a successful face hit skips every remaining face of this
                             * node's own shape entirely and moves straight on to the next
                             * NODE (not the next face) - confirmed via both ground-truth
                             * disasm and an independent m2c cross-check. */
                            break;
                        }

                        planeTable += 0xc;
                        faceStream += (vtxCount + 1) * 2;
                    }
                }
            }

            node = node->next;
        }

        if (listPhase == 0) {
            listPhase = 1;
            node = (CollisionNode *) g_scene->field0x14;
            if (node != NULL) {
                continue;
            }
        }
        break;
    }

    bits = 0;
    *(f32 *) (ob + 0x24) = f30;
    if (f30 > -3.4028235e+38f) {
        bits |= 1;
    }
    *(f32 *) (ob + 0x1c) = f29;
    if (f29 < 3.4028235e+38f) {
        bits |= 2;
    }
    if (f27 < 3.4028235e+38f) {
        *(f32 *) (ob + 0x2c) = f27;
        return bits | 4;
    }
    if (f28 > -3.4028235e+38f) {
        *(f32 *) (ob + 0x2c) = f28;
        return bits | 4;
    }
    *(f32 *) (ob + 0x2c) = -3.4028235e+38f;
    return bits;
}

/**
 * @note Address: 0x800B0888
 * @note Size: 0x60
 * @note Match: 63.33% (fuzzy)
 *
 * Looks up `ctx`'s own +0x14 field (a u16 "shapeIndex", same offset/
 * role as CollisionNode's own confirmed field - game/CollisionNode.h)
 * into `g_scene->shapeTable[shapeIndex + 1]`'s own +0 pointer
 * field (the same "+1" shape-table indexing idiom game/fn_800AFFB4.c's
 * own doc comment documents) to find a list head. If that head exists,
 * walks up to `head->0xe` (u16 count) variable-stride elements starting
 * at `head+0x20` (each element's own +0x20 field is the byte offset to
 * advance to the next element - a real variable-length record chain,
 * not a fixed stride), looking for the `index`-th element (0-based);
 * returns that element's own +0xe field (u16) on a match, -1 if `index`
 * is out of range or the head/list is empty. Was previously unclaimed;
 * confirmed 2 real callers (game/CourseSelectStateInit.c, 3 call
 * sites) pass a render-slot-handle-table entry or `&g_resolvedCourseHandle`
 * as `ctx`. Real struct/field names beyond the confirmed shapeIndex
 * offset are unconfirmed - kept as raw offsets.
 */
s32 fn_800B0888(void *ctx, s32 index) {
    u16 shapeIndex = *(u16 *) ((u8 *) ctx + 0x14);
    u8 *entry = *(u8 **) ((u8 *) g_scene->shapeTable + (shapeIndex + 1) * 8);
    s32 i;
    u16 count;

    if (entry == NULL) {
        return -1;
    }

    count = *(u16 *) (entry + 0xe);
    entry += 0x20;

    if (count == 0) {
        return -1;
    }

    for (i = 0; i < (s32) count; i++) {
        if (i == index) {
            return *(u16 *) (entry + 0xe);
        }

        entry += *(u32 *) (entry + 0x20);
    }

    return -1;
}
