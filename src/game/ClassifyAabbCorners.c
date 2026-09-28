#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/TransformPoints.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/AlignedMtx44.h"
#include "game/BuildAabbCorners.h"
#include "game/fn_8012C5C4.h"
#include "game/BuildNodeWorldAabbCorners.h"
#include "game/PlaneOutcode.h"
#include "game/ClassifyAabbCorners.h"

/* Deferred code generation emits this file's functions in reverse
 * definition order, so they are defined here in reverse address order. */
#pragma defer_codegen on
#pragma inline_depth(5)

/**
 * @note Address: 0x8012C874
 * @note Size: 0x80
 *
 * Classifies a box's 8 corners against `planeCount` planes: 1 if every
 * corner is inside all of them, -1 if every corner is outside one same
 * plane, 0 if the box straddles.
 */
s32 ClassifyAabbCorners(Vec *corners, s32 planeCount, Plane *planes) {
    s32 i;
    s32 allOutside = 0x3F;
    s32 anyOutside = 0;

    for (i = 0; i < 8; i++) {
        s32 code = ComputePointPlaneOutcode(&corners[i].x, planeCount, planes);
        allOutside &= code;
        anyOutside |= code;
    }
    if (anyOutside == 0) {
        return 1;
    }
    if (allOutside != 0) {
        return -1;
    }
    return 0;
}

/**
 * @note Address: 0x8012C780
 * @note Size: 0xF4
 * @note Match: 100% (fuzzy)
 *
 * Writes the 8 corners of the axis-aligned box spanned by minVec/maxVec
 * into dest (24 floats, 0x60 bytes = 8 * vec3), picking minVec or maxVec
 * per axis for each of the 8 combinations:
 *   dest[0] = (minVec.x, maxVec.y, maxVec.z)
 *   dest[1] = (maxVec.x, maxVec.y, maxVec.z)
 *   dest[2] = (maxVec.x, maxVec.y, minVec.z)
 *   dest[3] = (minVec.x, maxVec.y, minVec.z)
 *   dest[4] = (minVec.x, minVec.y, maxVec.z)
 *   dest[5] = (maxVec.x, minVec.y, maxVec.z)
 *   dest[6] = (maxVec.x, minVec.y, minVec.z)
 *   dest[7] = (minVec.x, minVec.y, minVec.z)
 * then tail-calls TransformPoints(mtx, dest, dest, 8), transforming the
 * corners in place by `mtx`.
 */
void BuildAabbCorners(void *dest, f32 *minVec, f32 *maxVec, void *mtx) {

    ((f32 *) dest)[0] = minVec[0];
    ((f32 *) dest)[1] = maxVec[1];
    ((f32 *) dest)[2] = maxVec[2];
    ((f32 *) dest)[3] = maxVec[0];
    ((f32 *) dest)[4] = maxVec[1];
    ((f32 *) dest)[5] = maxVec[2];
    ((f32 *) dest)[6] = maxVec[0];
    ((f32 *) dest)[7] = maxVec[1];
    ((f32 *) dest)[8] = minVec[2];
    ((f32 *) dest)[9] = minVec[0];
    ((f32 *) dest)[10] = maxVec[1];
    ((f32 *) dest)[11] = minVec[2];
    ((f32 *) dest)[12] = minVec[0];
    ((f32 *) dest)[13] = minVec[1];
    ((f32 *) dest)[14] = maxVec[2];
    ((f32 *) dest)[15] = maxVec[0];
    ((f32 *) dest)[16] = minVec[1];
    ((f32 *) dest)[17] = maxVec[2];
    ((f32 *) dest)[18] = maxVec[0];
    ((f32 *) dest)[19] = minVec[1];
    ((f32 *) dest)[20] = minVec[2];
    ((f32 *) dest)[21] = minVec[0];
    ((f32 *) dest)[22] = minVec[1];
    ((f32 *) dest)[23] = minVec[2];

    TransformPoints(mtx, dest, dest, 8);
}

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/**
 * @note Address: 0x8012C5C4
 * @note Size: 0x1BC
 * @note Match: 100% (fuzzy)
 *
 * Resolves a spatial-tree node's own local-space AABB
 * (`node+0x20/+0x24/+0x28` = max x/y/z, `node+0x2c/+0x30/+0x34` = min x/y/z -
 * same layout game/MergeAabbTreeRecursive.c's own comment documents) into
 * world space and folds it into a running min/max accumulator: builds a
 * rotation/transform matrix from `node` via the still-undecompiled
 * BuildNodeLocalToWorldMtx(mtx, node), builds the node AABB's own 8 corners
 * directly into a local scratch buffer (same combinatoric shape as
 * game/BuildAabbCorners.c, but written inline here rather than calling it),
 * transforms all 8 corners in place via game/TransformPoints.c, then reduces
 * all 8 transformed corners' min into `*outMin` and max into `*outMax` (each
 * pre-seeded with the caller's own running accumulator, so this can be called
 * repeatedly across a whole node chain - see game/MergeAabbTreeRecursive.c's
 * own caller loop) via the standard Gekko paired-single `ps_sub`+`ps_sel`
 * min/max idiom, processing the 24 corner floats as 12 overlapping paired
 * reads (odd 3-float-per-corner stride against a 2-wide SIMD width - harmless
 * since min/max reduction is idempotent on a value visited twice). Real Gekko
 * paired-single SIMD, hand-transcribed directly from disasm matching this
 * project's existing asm-block idiom.
 *
 * 3-arg (node, outMin, outMax) signature. Not independently called from any
 * already-landed file - its 3 real callers (game/FindNearestSteppableNodeY.c,
 * game/QueryCollisionTreeRange.c, its TestCollisionNodeAabbOverlap) and
 * its own sibling game/MergeAabbTreeRecursive.c all live in the
 * not-yet-decompiled 3D collision/octree cluster (0x800B2928-0x800B7B4C) this
 * pass doesn't touch - kept under its original `fn_` name here specifically
 * so none of those files need editing (they already declare/call it as
 * `fn_8012C5C4`). Real name/field names beyond the confirmed offsets are
 * unconfirmed.
 */
void fn_8012C5C4(void *node, void *outMin, void *outMax) {

    AlignedMtx44 mtx;
    f32 corners[24];
    u8 *n = (u8 *) node;
    register void *pMin = outMin;
    register void *pMax = outMax;
    register void *pCorners;
    register s32 loopCount;
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7;

    BuildNodeLocalToWorldMtx(mtx.m, node);

    corners[0] = *(f32 *) (n + 0x20);
    corners[1] = *(f32 *) (n + 0x30);
    corners[2] = *(f32 *) (n + 0x34);
    corners[3] = *(f32 *) (n + 0x2c);
    corners[4] = *(f32 *) (n + 0x30);
    corners[5] = *(f32 *) (n + 0x34);
    corners[6] = *(f32 *) (n + 0x2c);
    corners[7] = *(f32 *) (n + 0x30);
    corners[8] = *(f32 *) (n + 0x28);
    corners[9] = *(f32 *) (n + 0x20);
    corners[10] = *(f32 *) (n + 0x30);
    corners[11] = *(f32 *) (n + 0x28);
    corners[12] = *(f32 *) (n + 0x20);
    corners[13] = *(f32 *) (n + 0x24);
    corners[14] = *(f32 *) (n + 0x34);
    corners[15] = *(f32 *) (n + 0x2c);
    corners[16] = *(f32 *) (n + 0x24);
    corners[17] = *(f32 *) (n + 0x34);
    corners[18] = *(f32 *) (n + 0x2c);
    corners[19] = *(f32 *) (n + 0x24);
    corners[20] = *(f32 *) (n + 0x28);
    corners[21] = *(f32 *) (n + 0x20);
    corners[22] = *(f32 *) (n + 0x24);
    corners[23] = *(f32 *) (n + 0x28);

    TransformPoints(mtx.m, corners, corners, 8);

    pCorners = corners;
    loopCount = 2;

#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l     ps_0, 0(pMin), 0, 0
        psq_l     ps_1, 8(pMin), 1, 0
        psq_l     ps_2, 0(pMax), 0, 0
        psq_l     ps_3, 8(pMax), 1, 0
        mtctr     loopCount
    loop:
        psq_l     ps_4, 0(pCorners), 0, 0
        psq_l     ps_5, 8(pCorners), 1, 0
        ps_sub    ps_6, ps_0, ps_4
        ps_sub    ps_7, ps_1, ps_5
        ps_sel    ps_0, ps_6, ps_4, ps_0
        ps_sel    ps_1, ps_7, ps_5, ps_1
        ps_sub    ps_6, ps_2, ps_4
        ps_sub    ps_7, ps_3, ps_5
        ps_sel    ps_2, ps_6, ps_2, ps_4
        psq_l     ps_4, 0xc(pCorners), 0, 0
        ps_sel    ps_3, ps_7, ps_3, ps_5
        psq_l     ps_5, 0x14(pCorners), 1, 0
        ps_sub    ps_6, ps_0, ps_4
        ps_sub    ps_7, ps_1, ps_5
        ps_sel    ps_0, ps_6, ps_4, ps_0
        ps_sel    ps_1, ps_7, ps_5, ps_1
        ps_sub    ps_6, ps_2, ps_4
        ps_sub    ps_7, ps_3, ps_5
        ps_sel    ps_2, ps_6, ps_2, ps_4
        psq_l     ps_4, 0x18(pCorners), 0, 0
        ps_sel    ps_3, ps_7, ps_3, ps_5
        psq_l     ps_5, 0x20(pCorners), 1, 0
        ps_sub    ps_6, ps_0, ps_4
        ps_sub    ps_7, ps_1, ps_5
        ps_sel    ps_0, ps_6, ps_4, ps_0
        ps_sel    ps_1, ps_7, ps_5, ps_1
        ps_sub    ps_6, ps_2, ps_4
        ps_sub    ps_7, ps_3, ps_5
        ps_sel    ps_2, ps_6, ps_2, ps_4
        psq_l     ps_4, 0x24(pCorners), 0, 0
        ps_sel    ps_3, ps_7, ps_3, ps_5
        psq_l     ps_5, 0x2c(pCorners), 1, 0
        ps_sub    ps_6, ps_0, ps_4
        addi      pCorners, pCorners, 0x30
        ps_sub    ps_7, ps_1, ps_5
        ps_sel    ps_0, ps_6, ps_4, ps_0
        ps_sub    ps_6, ps_2, ps_4
        ps_sel    ps_1, ps_7, ps_5, ps_1
        ps_sub    ps_7, ps_3, ps_5
        ps_sel    ps_2, ps_6, ps_2, ps_4
        ps_sel    ps_3, ps_7, ps_3, ps_5
        bdnz      loop
        psq_st    ps_0, 0(pMin), 0, 0
        psq_st    ps_1, 8(pMin), 1, 0
        psq_st    ps_2, 0(pMax), 0, 0
        psq_st    ps_3, 8(pMax), 1, 0
    }
#endif // clang-format on
}

/**
 * @note Address: 0x8012C52C
 * @note Size: 0x98
 *
 * Classifies `node`'s world-space box (built with arg0's +0xD0 matrix)
 * against `planeCount` planes, as ClassifyAabbCorners (inlined here).
 */
s32 ClassifyNodeWorldAabbCorners(void *arg0, void *node, s32 planeCount, Plane *planes) {
    Vec corners[8];

    BuildNodeWorldAabbCorners(corners, node, (u8 *) arg0 + 0xD0);
    return ClassifyAabbCorners(corners, planeCount, planes);
}
