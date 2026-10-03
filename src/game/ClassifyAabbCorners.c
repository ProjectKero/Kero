#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/TransformPoints.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/AlignedMtx44.h"
#include "game/BuildAabbCorners.h"
#include "game/ResolveNodeAabb.h"
#include "game/BuildNodeWorldAabbCorners.h"
#include "game/PlaneOutcode.h"
#include "game/ClassifyAabbCorners.h"
#include "game/AccumulateCornerExtents.h"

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
 * Grows the running bounds (*outMin, *outMax) by `node`'s local box in
 * world space: builds the node's local-to-world matrix
 * (BuildNodeLocalToWorldMtx), lists the box's eight corners from
 * extentMin/extentMax, transforms them (TransformPoints) and folds them in
 * with the paired-single min/max idiom (AccumulateCornerExtents).
 * MergeAabbTreeRecursive calls it across a node chain, so the bounds
 * arrive pre-seeded.
 */
void ResolveNodeAabb(Actor *node, Vec *outMin, Vec *outMax) {

    AlignedMtx44 mtx;
    f32 corners[24];

    BuildNodeLocalToWorldMtx(mtx.m, node);

    corners[0] = node->extentMin.x;
    corners[1] = node->extentMax.y;
    corners[2] = node->extentMax.z;
    corners[3] = node->extentMax.x;
    corners[4] = node->extentMax.y;
    corners[5] = node->extentMax.z;
    corners[6] = node->extentMax.x;
    corners[7] = node->extentMax.y;
    corners[8] = node->extentMin.z;
    corners[9] = node->extentMin.x;
    corners[10] = node->extentMax.y;
    corners[11] = node->extentMin.z;
    corners[12] = node->extentMin.x;
    corners[13] = node->extentMin.y;
    corners[14] = node->extentMax.z;
    corners[15] = node->extentMax.x;
    corners[16] = node->extentMin.y;
    corners[17] = node->extentMax.z;
    corners[18] = node->extentMax.x;
    corners[19] = node->extentMin.y;
    corners[20] = node->extentMin.z;
    corners[21] = node->extentMin.x;
    corners[22] = node->extentMin.y;
    corners[23] = node->extentMin.z;

    TransformPoints(mtx.m, corners, corners, 8);

    AccumulateCornerExtents(corners, (f32 *) outMin, (f32 *) outMax);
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
