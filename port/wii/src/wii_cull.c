/* Cheaper visibility tests for the Wii's CPU, each giving the game's own
 * answers.
 *
 * A cheaper search for the course faces under a blob shadow, a decal or a
 * trail:
 * SetGqr6AndCullCourseMesh walks the course mesh's octree, testing each
 * child's box against the clip planes by all eight of its corners, and
 * skips a child only when every corner is outside one of the first four
 * planes. Every shadow does this every frame, which costs the Wii's CPU a
 * lot. But for a box only one corner decides it: the one furthest along
 * the plane's normal. So this walks the tree in the same order with that
 * one corner, and hands each leaf to the game's own AppendVisibleMeshFaces:
 * the same faces, in the same order. */
#include "game/CourseMeshCollision.h"
#include "game/CourseMeshNode.h"
#include "game/ActorPool.h"
#include "game/SceneCamera.h"

/* Whether the box is wholly outside one of the first four planes (each
 * plane's inside is where its dot product is 0 or more). */
static BOOL BoxOutside(const CourseMeshNode *node, s32 planeCount, const Plane *planes) {
    s32 p;

    if (planeCount > 4) {
        planeCount = 4;
    }
    for (p = 0; p < planeCount; p++) {
        const Plane *pl = &planes[p];
        f32 x = pl->normal.x >= 0.0f ? node->max.x : node->min.x;
        f32 y = pl->normal.y >= 0.0f ? node->max.y : node->min.y;
        f32 z = pl->normal.z >= 0.0f ? node->max.z : node->min.z;

        /* The same sum, in the same order, as ComputePointPlaneOutcode. */
        if ((pl->normal.z * z + pl->normal.x * x) + (pl->d + pl->normal.y * y) < 0.0f) {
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

s32 __wrap_ComputePointPlaneOutcode(f32 *point, s32 planeCount, Plane *planes) {
    if (planeCount == 6) {
        return Outcode6(point, planes);
    }
    return __real_ComputePointPlaneOutcode(point, planeCount, planes);
}

/* ClassifyAabbCorners (1 when every corner is inside every plane, -1 when
 * all are behind one plane, else 0), stopping as soon as the answer can
 * only be 0: some corner is outside, and no plane has every corner behind
 * it. */
s32 __wrap_ClassifyAabbCorners(Vec *corners, s32 planeCount, Plane *planes) {
    s32 allOutside = 0x3F;
    s32 anyOutside = 0;
    s32 i;

    for (i = 0; i < 8; i++) {
        s32 code = planeCount == 6 ? Outcode6(&corners[i].x, planes)
                                   : __real_ComputePointPlaneOutcode(&corners[i].x, planeCount, planes);

        allOutside &= code;
        anyOutside |= code;
        if (anyOutside != 0 && allOutside == 0) {
            return 0;
        }
    }
    if (anyOutside == 0) {
        return 1;
    }
    return allOutside != 0 ? -1 : 0;
}
