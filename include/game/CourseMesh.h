#ifndef GAME_COURSEMESH_H
#define GAME_COURSEMESH_H

#include <dolphin/types.h>
#include "game/CourseMeshNode.h"
#include "game/Actor.h"
#include "game/Scene.h"
#include "dolphin/mtx.h"

u64 CollectCourseMeshLeavesInFrustum(SceneView *view, CourseMeshNode *node, CourseMeshNode **listHead);
void DrawCourseMesh(CourseMesh *root, SceneView *view);

BOOL BuildCourseMeshNode(CourseMesh *root, CourseMeshNode *node, s32 triCount, CourseMeshBuildTri *tris, s32 quadCount,
                     CourseMeshBuildQuad *quads);

BOOL BuildCourseMeshRenderNode(CourseMesh *root, CourseMeshNode *node, s32 triCount, CourseMeshBuildTri *tris, s32 quadCount,
                                CourseMeshBuildQuad *quads);

BOOL BuildCourseMeshCollisionNode(CourseMesh *root, CourseMeshNode *node, s32 triCount, CourseMeshBuildTri *tris, s32 quadCount,
                              CourseMeshBuildQuad *quads, CourseMeshVertex *vertices);

void BuildCourseMeshCollisionLeaf(CourseMesh *root, CourseMeshNode *node, s32 triCount, CourseMeshBuildTri *tris, s32 quadCount,
                              CourseMeshBuildQuad *quads, CourseMeshVertex *vertices);

BOOL BuildCourseMesh(CourseMesh *root);
void LinkCourseMeshNode(CourseMesh *root, CourseMeshNode *node, CourseMeshVertex *vertices);
BOOL AddShapeToCourseMesh(CourseMesh *root, Actor *node);
void *DecodeCourseMeshVertexColorUv3(void *dest, void *src);
void *DecodeCourseMeshVertexColorUv2(void *dest, void *src);
void *DecodeCourseMeshVertexColorUv1(void *dest, void *src);
void *DecodeCourseMeshVertexColorUv0(void *dest, void *src);
void *DecodeCourseMeshVertexUv3(void *dest, void *src);
void *DecodeCourseMeshVertexUv2(void *dest, void *src);
void *DecodeCourseMeshVertexUv1(void *dest, void *src);
void *DecodeCourseMeshVertexUv0(void *dest, void *src);
void FreeCourseMesh(CourseMesh *root);
CourseMesh *AllocCourseMesh(void);

/* Decodes one shape primitive vertex from `src` into the CourseMeshVertex at
 * `dst` and returns `src` advanced past it. */
typedef void *(*CourseMeshVertexDecoder)(void *dst, void *src);

/* Indexed by a primitive's uvSetCount, plus 4 when it has vertex colors. */
extern CourseMeshVertexDecoder g_courseMeshVertexDecoders[8];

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
