#ifndef GAME_OCTREECOLLISION_H
#define GAME_OCTREECOLLISION_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/OctreeNode.h"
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

s32 PushSphereOutOfOctreeNode(OctreeNode *node, SphereSweep *query);

s32 PushSphereOutOfLeafFaces(OctreeNode *node, SphereSweep *query);

BOOL PushSphereOutOfOctree(OctreeRoot *root, Vec *pos, Vec *move, Vec *push, f32 radius);

void CullOctreeMeshFaces(OctreeNode *node, s32 planeCount, Plane *planes, IndexedElementArray *out);

void AppendVisibleMeshFaces(OctreeNode *node, s32 planeCount, Plane *planes, IndexedElementArray *out);

s32 ClipPolygonAgainstPlane(s32 count, ClipVertex *in, Plane *plane, ClipVertex *out);

void SetGqr6AndCullOctree(OctreeRoot *root, s32 planeCount, Plane *planes, IndexedElementArray *out);

Plane *FindNearestFaceInLeaves(OctreeRoot *root, OctreeNode *leaves, void *point, f32 *outDist);

OctreeFace *FindNearestFaceInLeaf(OctreeNode *leaf, Vec *point, f32 *outDist);

void CollectGroundProbeLeavesInBox(OctreeNode *node, Vec *box, OctreeNode **listHead);

OctreeNode *CollectLeavesInBox(OctreeRoot *root, Vec *ptA, Vec *ptB);

OctreeFace *FindSegmentFaceHitInLeaf(OctreeNode *leaf, Vec *ptA, Vec *delta, Vec *outHit);

s32 SegmentHitsLeafFaces(OctreeRoot *root, OctreeNode *leaves, Vec *ptA, Vec *ptB, Vec *outHit);

s32 FindNearestOctreeNode(OctreeNode *node, Vec *point, FoundNodeResult *out);

s32 FindLeafGroundHeight(OctreeNode *leaf, Vec *point, FoundNodeResult *out);

s32 FindClosestGroundPlane(OctreeRoot *root, OctreeNode *leaves, Vec *ptA, f32 *outVal);

Plane *FindNearestNodeAndCacheResult(OctreeRoot *root, void *point);

s32 FindNearestNodeAndStoreResult(OctreeRoot *root, void *point, f32 *outDist);

s32 ClassifyBoxVsPlanes(OctreeNode *node, s32 planeCount, Plane *planes);
BOOL CheckAabbOverlap(Vec *box, Vec *otherMin, Vec *otherMax);

/* The ground plane FindNearestNodeAndCacheResult last found. */
extern Plane g_octreeHitPlane;

struct OctreeRoot;
struct Actor;
s32 ProjectActorDecal(struct OctreeRoot *octree, struct Actor *actor, f32 radius);

#endif
