#ifndef GAME_COURSEMESHCOLLISION_H
#define GAME_COURSEMESHCOLLISION_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/CourseMeshNode.h"
#include "game/PlaneOutcode.h"
#include "game/IndexedElementArray.h"
#include "game/Actor.h"
#include "game/Scene.h"

/* A sphere of `radius` moving from `start` by `move` to `end`. The push
 * out of every face the sphere ends up penetrating accumulates in `push`. */
typedef struct SphereSweep {
    Vec start;  /* +0x00 */
    Vec end;    /* +0x0C */
    Vec move;   /* +0x18 */
    Vec push;   /* +0x24 */
    f32 radius; /* +0x30 */
} SphereSweep;

/* A ground-height probe's result: the face's plane, the height of that
 * plane at the probe point, and the face's kind. */
typedef struct FoundNodeResult {
    Plane *found;
    f32 dist;
    u16 kind;
} FoundNodeResult;

s32 PushSphereOutOfCourseMeshNode(CourseMeshNode *node, SphereSweep *query);

s32 PushSphereOutOfLeafFaces(CourseMeshNode *node, SphereSweep *query);

BOOL PushSphereOutOfCourseMesh(CourseMesh *root, Vec *pos, Vec *move, Vec *push, f32 radius);

void CullCourseMeshFaces(CourseMeshNode *node, s32 planeCount, Plane *planes, IndexedElementArray *out);

void AppendVisibleMeshFaces(CourseMeshNode *node, s32 planeCount, Plane *planes, IndexedElementArray *out);

s32 ClipPolygonAgainstPlane(s32 count, ClipVertex *in, Plane *plane, ClipVertex *out);

void SetGqr6AndCullCourseMesh(CourseMesh *root, s32 planeCount, Plane *planes, IndexedElementArray *out);

Plane *FindNearestFaceInLeaves(CourseMesh *root, CourseMeshNode *leaves, void *point, f32 *outDist);

CourseMeshFace *FindNearestFaceInLeaf(CourseMeshNode *leaf, Vec *point, f32 *outDist);

void CollectGroundProbeLeavesInBox(CourseMeshNode *node, Vec *box, CourseMeshNode **listHead);

CourseMeshNode *CollectLeavesInBox(CourseMesh *root, Vec *ptA, Vec *ptB);

CourseMeshFace *FindSegmentFaceHitInLeaf(CourseMeshNode *leaf, Vec *ptA, Vec *delta, Vec *outHit);

s32 SegmentHitsLeafFaces(CourseMesh *root, CourseMeshNode *leaves, Vec *ptA, Vec *ptB, Vec *outHit);

s32 FindNearestCourseMeshNode(CourseMeshNode *node, Vec *point, FoundNodeResult *out);

s32 FindLeafGroundHeight(CourseMeshNode *leaf, Vec *point, FoundNodeResult *out);

s32 FindClosestGroundPlane(CourseMesh *root, CourseMeshNode *leaves, Vec *ptA, f32 *outVal);

Plane *FindNearestNodeAndCacheResult(CourseMesh *root, void *point);

s32 FindNearestNodeAndStoreResult(CourseMesh *root, void *point, f32 *outDist);

s32 ClassifyBoxVsPlanes(CourseMeshNode *node, s32 planeCount, Plane *planes);
BOOL CheckAabbOverlap(Vec *box, Vec *otherMin, Vec *otherMax);

/* The ground plane FindNearestNodeAndCacheResult last found. */
extern Plane g_courseMeshHitPlane;

struct CourseMesh;
struct Actor;
s32 ProjectActorDecal(struct CourseMesh *mesh, struct Actor *actor, f32 radius);

#endif
