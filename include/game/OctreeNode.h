#ifndef GAME_OCTREENODE_H
#define GAME_OCTREENODE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/**
 * A node in the octree walked by game/MaybeQueryOctreeNodeForRayHits.c
 * (0x800C711C) - a DIFFERENT, unrelated struct/cluster from
 * game/CollisionNode.h's `CollisionNode` (that one is a sibling-linked
 * BSP/octree for the terrain/landing collision system at
 * 0x800B2000-0x800B7900; this one is a fixed 8-ary array octree for a
 * ray-vs-mesh query, part of the previously fully-unclaimed
 * 0x800C6F68-0x800C97C8 gap - see game/ClipPolygonAgainstPlane.c's own
 * doc comment for that cluster's identification).
 *
 * Dual role, confirmed via disasm: any non-leaf node's own low 0x20
 * bytes are read as `children[8]` (a fixed branch fan-out, walked by
 * simple pointer-array iteration - no sibling-chain link, unlike
 * CollisionNode); ANY node (branch or leaf) has an AABB (`extentMin`/
 * `extentMax`, same 0x20/0x2c offsets as CollisionNode's own fields,
 * though this is a distinct struct) and an `isLeaf` flag at +0x46 that
 * decides which role applies here. Fields between +0x34 and +0x46 are
 * unconfirmed.
 */
typedef struct OctreeNode {
    /* +0x00 */ struct OctreeNode *children[8]; /* only valid when !isLeaf */
    /* +0x20 */ f32 extentMin[3];
    /* +0x2c */ f32 extentMax[3];
    /* +0x38 */ u8 unk38[0xe]; /* unconfirmed */
    /* +0x46 */ u16 isLeaf;
} OctreeNode;

/* Leaf test used by the octree walks (for OctreeNode and RenderOctreeNode).
 * Retail materializes the flag as 0/1 and tests that value > 0, which is
 * the shape of a macro like this one. */
#define OCTREE_IS_LEAF(node) (((node)->isLeaf != 0) > 0)

/* A query against the octree's mesh: a point (or segment) with a bounding
 * radius. fn_800C74C8 also bounds its hit distance with `radius`. */
typedef struct RayQuery {
    u8 unk00[0xC];
    Vec center;   /* +0x0C */
    u8 unk18[0x30 - 0x18];
    f32 radius;   /* +0x30 */
} RayQuery;

s32 fn_800C74C8(OctreeNode *node, RayQuery *query);
s32 MaybeQueryOctreeNodeForRayHits(OctreeNode *node, RayQuery *query);

#endif
