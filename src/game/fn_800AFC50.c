#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/fn_800AFC50.h"
#include "game/CollisionNode.h"
#include "game/ActorManager.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/TransformPoint.h"

extern f32 lbl_8029ED38; /* 0.3f - the per-face closest-vertex search's squared-distance
                           * acceptance threshold: a candidate vertex only becomes the new
                           * "best" (closest to the query point, in local XZ, from ITS OWN
                           * preceding polygon edge's start vertex) if its squared distance
                           * beats this running threshold. */
extern f32 lbl_8029ED3C; /* 8400.0f - per-edge outside tolerance for the point-in-polygon
                           * cross-product test below (world-unit-scale cross product, not
                           * normalized - a genuinely large real retail constant, re-verified
                           * against raw .sdata2 bytes, not a guess). */

/**
 * @note Address: 0x800AFC50
 * @note Size: 0x364
 * @note Match: 34.18% (fuzzy) (NonMatching first pass - see include/game/fn_800AFC50.h's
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
 * Otherwise looks up `node`'s shape record via `g_actorManager->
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
 * `cross <= lbl_8029ED3C` tolerance rejects the WHOLE face immediately.
 * While walking, also tracks whichever vertex sits closest (squared XZ
 * distance from ITS OWN preceding edge's start vertex, not from the query
 * point directly) within `lbl_8029ED38`, to use as the shared point for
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

    shapeEntry = (u8 *) g_actorManager->shapeTable + (node->shapeIndex * 8);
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
        f32 bestDistSq = lbl_8029ED38;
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
                if (cross > lbl_8029ED3C) {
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
