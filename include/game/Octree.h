#ifndef GAME_OCTREE_H
#define GAME_OCTREE_H

#include <dolphin/types.h>
#include "game/OctreeNode.h"
#include "game/Actor.h"
#include "game/Scene.h"

u64 CollectOctreeLeavesInFrustum(SceneView *view, OctreeNode *node, OctreeNode **listHead);
void DrawCourseMesh(OctreeRoot *root, SceneView *view);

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
BOOL AddShapeToOctreeMesh(OctreeRoot *root, Actor *node);
void *DecodeOctreeVertexColorUv3(void *dest, void *src);
void *DecodeOctreeVertexColorUv2(void *dest, void *src);
void *DecodeOctreeVertexColorUv1(void *dest, void *src);
void *DecodeOctreeVertexColorUv0(void *dest, void *src);
void *DecodeOctreeVertexUv3(void *dest, void *src);
void *DecodeOctreeVertexUv2(void *dest, void *src);
void *DecodeOctreeVertexUv1(void *dest, void *src);
void *DecodeOctreeVertexUv0(void *dest, void *src);
void FreeOctreeRoot(OctreeRoot *root);
OctreeRoot *AllocOctreeRoot(void);

/* Decodes one shape primitive vertex from `src` into the OctreeVertex at
 * `dst` and returns `src` advanced past it. */
typedef void *(*OctreeVertexDecoder)(void *dst, void *src);

/* Indexed by a primitive's uvSetCount, plus 4 when it has vertex colors. */
extern OctreeVertexDecoder g_octreeVertexDecoders[8];

/* a + (b - a) * t */
static inline f32 LerpF32(f32 a, f32 b, f32 t) {
    f32 d = b - a;

    return d * t + a;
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

#endif
