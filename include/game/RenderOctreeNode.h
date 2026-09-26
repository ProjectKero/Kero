#ifndef _GAME_RENDEROCTREENODE
#define _GAME_RENDEROCTREENODE

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/OctreeNode.h"

/* A node of the octree that fn_800A7CF8 builds over a mesh and fn_800A7970
 * frustum-culls (via CollectOctreeLeavesInFrustum) before drawing. Each
 * child's bounds are a subdivision of its parent's. Visible leaves are
 * collected into a list through `next`. Not game/OctreeNode.h's collision
 * ray-query octree. */
typedef struct RenderOctreeNode {
    struct RenderOctreeNode *children[8]; /* 0x00 */
    Vec min;                              /* 0x20 */
    Vec max;                              /* 0x2C */
    u64 mask;                             /* 0x38: OR of the leaves' masks below this node */
    struct RenderOctreeNode *next;        /* 0x40: collected-leaf list link */
    u16 isLeaf;                           /* 0x44 */
} RenderOctreeNode;

#endif
