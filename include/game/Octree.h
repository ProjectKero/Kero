#ifndef GAME_OCTREE_H
#define GAME_OCTREE_H

#include <dolphin/types.h>
#include "game/OctreeNode.h"
#include "game/Actor.h"
#include "game/BuildOctree.h"
#include "game/Scene.h"

u64 CollectOctreeLeavesInFrustum(SceneView *view, OctreeNode *node, OctreeNode **listHead);
void DrawOctreeMesh(OctreeRoot *root, SceneView *view);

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

#endif
