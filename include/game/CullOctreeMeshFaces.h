#ifndef _GAME_CULLOCTREEMESHFACES
#define _GAME_CULLOCTREEMESHFACES

#include <dolphin/types.h>
#include "game/OctreeNode.h"
#include "game/PlaneOutcode.h"

void CullOctreeMeshFaces(OctreeNode *node, s32 planeCount, Plane *planes, void *out);
void MaybeAppendVisibleMeshFaces(void *node, s32 planeCount, Plane *planes, void *outCtx);

#endif
