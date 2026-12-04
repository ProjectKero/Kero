/* Cheaper visibility tests for the Wii's CPU, each giving the game's own
 * answers.
 *
 * The game tests a box against the view (or a shadow's clip planes) by
 * all eight of its corners against every plane. But against one plane
 * only two corners matter: the one furthest in front of it and the one
 * furthest behind. If the front one is behind the plane, so is the whole
 * box; if the back one is in front, so is the whole box. These tests pick
 * those two corners and do the game's own sum on them.
 *
 * - SetGqr6AndCullCourseMesh (blob shadows, decals, trails) walks the
 *   course mesh's octree in the same order and hands each leaf to the
 *   game's own AppendVisibleMeshFaces: the same faces, in the same order.
 * - CollectCourseMeshLeavesInFrustum does the same for the course's view
 *   test each frame.
 * - ClassifyAabbCorners and ClassifyNodeWorldAabbCorners, for the boxes
 *   of models, items and effects. */
#include <math.h>

#include "game/CourseMeshCollision.h"
#include "game/CourseMeshNode.h"
#include "game/ActorPool.h"
#include "game/CollectLeafNodesRecursive.h"
#include "game/CourseMesh.h"
#include "game/Scene.h"
#include "game/SceneCamera.h"

/* A course mesh node's corners furthest in front of a plane and furthest
 * behind it. The box is square to the axes, so the front corner takes the
 * max side on each axis the plane's normal points along and the back
 * corner the min side; with the game's own sum (PlaneDot) these give the
 * same answers as testing all eight corners. */
static inline void FrontAndBackCorners(const CourseMeshNode *node, const Plane *pl, Vec *front, Vec *back) {
    BOOL px = pl->normal.x >= 0.0f, py = pl->normal.y >= 0.0f, pz = pl->normal.z >= 0.0f;

    front->x = px ? node->max.x : node->min.x;
    front->y = py ? node->max.y : node->min.y;
    front->z = pz ? node->max.z : node->min.z;
    back->x = px ? node->min.x : node->max.x;
    back->y = py ? node->min.y : node->max.y;
    back->z = pz ? node->min.z : node->max.z;
}

static inline f32 PlaneDot(const Plane *pl, const Vec *point) {
    /* The same sum, in the same order, as ComputePointPlaneOutcode. */
    return (pl->normal.z * point->z + pl->normal.x * point->x) + (pl->d + pl->normal.y * point->y);
}

/* Whether the box is wholly outside one of the first four planes (each
 * plane's inside is where its dot product is 0 or more). */
static BOOL BoxOutside(const CourseMeshNode *node, s32 planeCount, const Plane *planes) {
    s32 p;

    if (planeCount > 4) {
        planeCount = 4;
    }
    for (p = 0; p < planeCount; p++) {
        Vec front, back;

        FrontAndBackCorners(node, &planes[p], &front, &back);
        if (PlaneDot(&planes[p], &front) < 0.0f) {
            return TRUE;
        }
    }
    return FALSE;
}

static void CullNode(CourseMeshNode *node, s32 planeCount, Plane *planes, IndexedElementArray *out) {
    s32 i;

    if (COURSE_MESH_IS_LEAF(node)) {
        AppendVisibleMeshFaces(node, planeCount, planes, out);
        return;
    }
    for (i = 0; i < 8; i++) {
        CourseMeshNode *child = node->children[i].node;

        if (child != NULL && !BoxOutside(child, planeCount, planes)) {
            CullNode(child, planeCount, planes, out);
        }
    }
}

void __wrap_SetGqr6AndCullCourseMesh(CourseMesh *root, s32 planeCount, Plane *planes, IndexedElementArray *out) {
    CullNode(&root->node, planeCount, planes, out);
}

/* The point's outcode against six planes, as ComputePointPlaneOutcode
 * works it out (bit i set when the point is behind plane i), but with the
 * six sums written out, so the CPU works on them side by side instead of
 * one after another. */
static inline s32 Outcode6(const f32 *point, const Plane *planes) {
    f32 x = point[0], y = point[1], z = point[2];
    s32 code = 0;

#define PLANE_BIT(i)                                                                                           \
    f32 dot##i = (planes[i].normal.z * z + planes[i].normal.x * x) + (planes[i].d + planes[i].normal.y * y);
    PLANE_BIT(0)
    PLANE_BIT(1)
    PLANE_BIT(2)
    PLANE_BIT(3)
    PLANE_BIT(4)
    PLANE_BIT(5)
#undef PLANE_BIT
    code |= dot0 < 0.0f ? 0x01 : 0;
    code |= dot1 < 0.0f ? 0x02 : 0;
    code |= dot2 < 0.0f ? 0x04 : 0;
    code |= dot3 < 0.0f ? 0x08 : 0;
    code |= dot4 < 0.0f ? 0x10 : 0;
    code |= dot5 < 0.0f ? 0x20 : 0;
    return code;
}

s32 __real_ComputePointPlaneOutcode(f32 *point, s32 planeCount, Plane *planes);
s32 __real_ClassifyAabbCorners(Vec *corners, s32 planeCount, Plane *planes);

s32 __wrap_ComputePointPlaneOutcode(f32 *point, s32 planeCount, Plane *planes) {
    if (planeCount == 6) {
        return Outcode6(point, planes);
    }
    return __real_ComputePointPlaneOutcode(point, planeCount, planes);
}

/* The corner of a box furthest along each axis's positive side, by which
 * sides it takes: bit 2 for x, bit 1 for y, bit 0 for z. The corners are
 * in BuildAabbCorners' order. */
static const u8 sCornerBySide[8] = {7, 4, 3, 0, 6, 5, 2, 1};

/* ClassifyAabbCorners: 1 when every corner is inside every plane, -1 when
 * all are behind one plane, else 0.
 *
 * Every caller hands it the eight corners of a box (BuildAabbCorners'
 * order) moved by a matrix or an offset, so its edges are three
 * directions. Against each plane, the corner furthest in front of it and
 * the one furthest behind it settle the answer, and the edges' directions
 * say which corners those are. So this tests two corners per plane
 * instead of all eight. */
s32 __wrap_ClassifyAabbCorners(Vec *corners, s32 planeCount, Plane *planes) {
    f32 ax = corners[1].x - corners[0].x, ay = corners[1].y - corners[0].y, az = corners[1].z - corners[0].z;
    f32 bx = corners[0].x - corners[4].x, by = corners[0].y - corners[4].y, bz = corners[0].z - corners[4].z;
    f32 cx = corners[1].x - corners[2].x, cy = corners[1].y - corners[2].y, cz = corners[1].z - corners[2].z;
    s32 result = 1;
    s32 p;
    /* An empty box (min above max at the float limits) has edges too long
     * to work with; the game's test handles those. */
    f32 span = fabsf(ax) + fabsf(ay) + fabsf(az) + fabsf(bx) + fabsf(by) + fabsf(bz) + fabsf(cx) + fabsf(cy) + fabsf(cz);

    if (planeCount != 6 || !(span < 1e30f)) {
        return __real_ClassifyAabbCorners(corners, planeCount, planes);
    }
    for (p = 0; p < 6; p++) {
        const Plane *pl = &planes[p];
        u32 side = (pl->normal.x * ax + pl->normal.y * ay + pl->normal.z * az >= 0.0f ? 4 : 0) |
                   (pl->normal.x * bx + pl->normal.y * by + pl->normal.z * bz >= 0.0f ? 2 : 0) |
                   (pl->normal.x * cx + pl->normal.y * cy + pl->normal.z * cz >= 0.0f ? 1 : 0);

        if (PlaneDot(pl, &corners[sCornerBySide[side]]) < 0.0f) {
            return -1;
        }
        if (result == 1 && PlaneDot(pl, &corners[sCornerBySide[side ^ 7]]) < 0.0f) {
            result = 0;
        }
    }
    return result;
}

/* ClassifyNodeWorldAabbCorners, with the box test above. */
s32 __wrap_ClassifyNodeWorldAabbCorners(SceneView *view, Actor *node, s32 planeCount, Plane *planes) {
    Vec corners[8];

    BuildNodeWorldAabbCorners(corners, node, view->modelMtx.m);
    return __wrap_ClassifyAabbCorners(corners, planeCount, planes);
}

/* A course mesh node's box against the view's six planes, as the game's
 * corner test answers it: 1 when inside them all, -1 when wholly behind
 * one, else 0. */
static s32 ClassifyNodeBox(const CourseMeshNode *node, const Plane *planes) {
    s32 result = 1;
    s32 p;

    for (p = 0; p < 6; p++) {
        Vec front, back;

        FrontAndBackCorners(node, &planes[p], &front, &back);
        if (PlaneDot(&planes[p], &front) < 0.0f) {
            return -1;
        }
        if (PlaneDot(&planes[p], &back) < 0.0f) {
            result = 0;
        }
    }
    return result;
}

/* The game's CollectCourseMeshLeavesInFrustum (made weak in the game's
 * build, see the Makefile), with the test above in place of its eight
 * corners: the same leaves, in the same order. */
u64 CollectCourseMeshLeavesInFrustum(SceneView *view, CourseMeshNode *node, CourseMeshNode **listHead) {
    u64 mask = 0;
    s32 i;

    switch (ClassifyNodeBox(node, view->planes)) {
    case 1:
        return CollectLeafNodesRecursive(node, listHead);
    case 0:
        if (COURSE_MESH_IS_RENDER_LEAF(node)) {
            node->next = *listHead;
            *listHead = node;
            return node->slotMask;
        }
        for (i = 0; i < 8; i++) {
            if (node->children[i].node != NULL) {
                mask |= CollectCourseMeshLeavesInFrustum(view, node->children[i].node, listHead);
            }
        }
        return mask;
    default:
        return 0;
    }
}
