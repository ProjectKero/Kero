#ifndef GAME_BUILDOCTREE_H
#define GAME_BUILDOCTREE_H

#include <dolphin/types.h>
#include "game/CollisionNode.h"
#include "game/OctreeNode.h"

/* Decodes one shape primitive vertex from `src` into the OctreeVertex at
 * `dst` and returns `src` advanced past it. */
typedef void *(*OctreeVertexDecoder)(void *dst, void *src);

/* Indexed by a primitive's uvSetCount, plus 4 when it has vertex colors. */
extern OctreeVertexDecoder g_octreeVertexDecoders[8];

/* a + (b - a) * t */
static inline f32 LerpF32(f32 a, f32 b, f32 t) {
    return (b - a) * t + a;
}

/* Grows the box `min`..`max` to take in `p`. */
static inline void GrowBoxToPoint(Vec *min, Vec *max, Vec *p) {
    if (min->x > p->x) {
        min->x = p->x;
    }
    if (min->y > p->y) {
        min->y = p->y;
    }
    if (min->z > p->z) {
        min->z = p->z;
    }
    if (max->x < p->x) {
        max->x = p->x;
    }
    if (max->y < p->y) {
        max->y = p->y;
    }
    if (max->z < p->z) {
        max->z = p->z;
    }
}

BOOL BuildOctreeNode(OctreeRoot *root, OctreeNode *node, s32 triCount, OctreeBuildTri *tris, s32 quadCount,
                     OctreeBuildQuad *quads);
BOOL BuildOctreeRenderNode(OctreeRoot *root, OctreeNode *node, s32 triCount, OctreeBuildTri *tris, s32 quadCount,
                                OctreeBuildQuad *quads);
BOOL BuildOctreeCollisionNode(OctreeRoot *root, OctreeNode *node, s32 triCount, OctreeBuildTri *tris, s32 quadCount,
                              OctreeBuildQuad *quads, OctreeVertex *vertices);
void BuildOctreeCollisionLeaf(OctreeRoot *root, OctreeNode *node, s32 triCount, OctreeBuildTri *tris, s32 quadCount,
                              OctreeBuildQuad *quads, OctreeVertex *vertices);
BOOL BuildOctree(OctreeRoot *root);
void LinkOctreeNode(OctreeRoot *root, OctreeNode *node, OctreeVertex *vertices);
BOOL AddShapeToOctreeMesh(OctreeRoot *root, CollisionNode *node);

#endif
