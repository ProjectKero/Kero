#ifndef _GAME_COLLISION_NODE
#define _GAME_COLLISION_NODE

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/**
 * A node in the level's spatial collision tree (BSP/octree-style),
 * shared by every point-vs-node / sweep-vs-node collision test in the
 * cluster around 0x800B2000-0x800B7900 - the terrain/landing collision
 * system for the game's core bottle-cap-throw mechanic. One struct
 * services two roles this cluster's own functions exercise:
 *
 *  (a) tree-traversal node - walked by the octree range query
 *      (QueryCollisionTreeRange) and the AABB-merge walk (MergeAabbTreeRecursive, just outside
 *      this cluster's own scope) via `next`/`child`/`treeState`.
 *  (b) leaf "shape" descriptor - tested by every point/sweep-vs-node
 *      function in this cluster via `flags`/`shapeIndex`/the AABB
 *      extents/`pos`/the orientation basis/`scale`.
 *
 * Field offsets are confirmed via full instruction cross-check against
 * ground-truth disasm across many call sites (see each field's own
 * comment for the confirming function(s)); real field NAMES beyond
 * these offsets are unconfirmed (no source leak available for this
 * game-specific struct), matching this project's "Maybe"-naming
 * standard for descriptive-but-unproven names.
 *
 * NOTE on a real apparent conflict: MergeAabbTreeRecursive.c/fn_8012C5C4.c (just
 * outside this cluster's own assigned scope) label the extentMin/
 * extentMax pair the OPPOSITE way (calling +0x20 "max" and +0x2c "min")
 * from the convention used below. The convention below (min=+0x20...,
 * max=+0x2c...) is the one actually exercised by the majority of this
 * cluster's own math - e.g. ResolveSweepVsCapsuleNode's heightBot/heightTop directly
 * alias +0x24/+0x30 as the node's own vertical min/max band, and
 * CollectAabbNodesAlongClippedSegment/TestPointVsCollisionNode/TestVerticalProbeVsCollisionNode all build "top face"/AABB corners
 * the same way. Most likely just a doc-comment mixup in that earlier,
 * out-of-scope pass - not independently re-verified/fixed there.
 */
typedef struct CollisionNode {
    /* +0x00 */ struct CollisionNode *parent; /* owning node, NULL at the root (LoadPoolNodeTree); a child's position is offset by it (QueueCallbackNodeDraw) */
    /* +0x04 */ struct CollisionNode *next; /* sibling/walk-next link - CollectAabbNodesAlongClippedSegment (walks arg1 via +4),
                                              * QueryCollisionTreeRange (octree sibling chain) */
    /* +0x08 */ struct CollisionNode *child; /* first-child link for a "branch" tree node -
                                               * QueryCollisionTreeRange (node[0x16]==2 case) */
    /* +0x0c */ u8 unk0c[4]; /* unconfirmed */
    /* +0x10 */ u32 flags; /* bit flags, see below; low 2 bits ALSO double as a per-node
                             * shape-kind selector (0/1 = box/quad-footprint, 2 = sphere,
                             * 3 = capsule) wherever a function masks flags&3 */
    /* +0x14 */ u16 shapeIndex; /* index into g_scene->0x4c's 8-byte-stride shape table -
                                  * TestVerticalProbeVsCollisionNode/ResolveSweepVsCapsuleNode/TestPointWithinScaledRadiusOfAabb/TestSphereVsOrientedBoxNode/TestPointVsCollisionNode/
                                  * TestPointInsideConvexFaceRegion all confirm this same table/index convention */
    /* +0x16 */ u8 treeState; /* octree/BSP traversal state byte - QueryCollisionTreeRange tests
                                * `== 2` for "branch" (child list is valid); MergeAabbTreeRecursive
                                * dispatches the fuller {2,3,8} set */
    /* +0x17 */ u8 unk17; /* unconfirmed pad */
    /* +0x18 */ s16 eventIndex; /* actor-event script index, negative for none (COLLISION_NODE_FLAG_HAS_EVENT) */
    /* +0x1a */ u16 renderSlot : 10; /* 1-based g_renderSlotHandleTable slot (LoadPoolNodeTree) */
    /* +0x1a */ u16 drawKind : 6; /* selects the node's draw callbacks (DrawModelNodes, DrawDepthSortedDraws) */
    /* +0x1c */ struct CollisionNode *resultNext; /* result-list splice link, DISTINCT from `next` above -
                                                    * FindNearestSteppableNodeY/ResolveActorSweepCollision/CollectAabbNodesAlongClippedSegment/QueryCollisionTreeRange all
                                                    * walk/write a query RESULT list through this field
                                                    * while `next` (+0x4) stays the tree's own sibling link */
    /* +0x20 */ Vec extentMin; /* local-space AABB min - TestVerticalProbeVsCollisionNode/ResolveSweepVsCapsuleNode/CollectAabbNodesAlongClippedSegment/
                                 * TestPointVsCollisionNode */
    /* +0x2c */ Vec extentMax; /* local-space AABB max */
    /* +0x38 */ Vec pos; /* world-space position */
    /* +0x44 */ Vec basisRow0; /* orientation basis, row 0 of the node's own rotation matrix -
                                 * confirmed via BuildNodeWorldToLocalMtx's disasm (builds a world-to-local
                                 * matrix as this basis's TRANSPOSE, gated by flags&0x08000000) */
    /* +0x50 */ Vec basisRow1; /* orientation basis, row 1 */
    /* +0x5c */ Vec basisRow2; /* orientation basis, row 2 */
    union {
        struct {
            /* +0x68 */ Vec scale; /* per-axis scale, only applied by BuildNodeWorldToLocalMtx when flags&0x10000000 -
                                     * TestPointVsCollisionNode reads just the X component as a uniform "scale factor"
                                     * multiplied against a shape radius */
            /* +0x74 */ void *extraData; /* Actor.extraData */
        };
        /* +0x68 */ struct ParticleItem *particleItems[4]; /* a particle node's (treeState 5) items,
                                                             * in place of scale and extraData */
    };
} CollisionNode;

/* Confirmed CollisionNode::flags bits (grep-confirmed across this cluster's own files -
 * see each bearer function's own doc comment for the exact confirming disasm): */
#define COLLISION_NODE_FLAG_SHAPE_KIND_MASK 0x00000003 /* 0/1=box, 2=sphere, 3=capsule (TestVerticalProbeVsCollisionNode etc.) */
#define COLLISION_NODE_FLAG_TABLE_ENTRY 0x00000008 /* has an array-table entry chain (ResolveActorSweepCollision) */
#define COLLISION_NODE_FLAG_ARRAY_TABLE 0x00000020 /* per-entry: participates in the array-table walk (TestPointVsCollisionNode) */
#define COLLISION_NODE_FLAG_FACE 0x00000080 /* face/polygon candidate, not a primitive shape (ResolveActorSweepCollision/TestPointVsCollisionNode) */
#define COLLISION_NODE_FLAG_STEPPABLE 0x00000100 /* "step up onto this instead of colliding" (ResolveSweepVsCapsuleNode/ResolveActorSweepCollision) */
#define COLLISION_NODE_FLAG_ROTATED 0x08000000 /* has a non-identity orientation basis - BuildNodeWorldToLocalMtx/CollectAabbNodesAlongClippedSegment */
#define COLLISION_NODE_FLAG_SCALED 0x10000000 /* has a non-uniform-identity `scale` - game/BuildNodeWorldToLocalMtx.c (applies 1/scale)/game/BuildNodeLocalToWorldMtx.c (applies scale directly)/game/BuildNodeWorldAabbCorners.c */
#define COLLISION_NODE_FLAG_HIT_MARK 0x00400000 /* set on the winning node after a sweep resolve (ResolveActorSweepCollision);
                                                  * cleared as a "visited" mark during an octree collect (QueryCollisionTreeRange) */
#define COLLISION_NODE_FLAG_HAS_EVENT 0x00800000 /* eventIndex is valid (LoadPoolNodeTree); gates the event dispatch in FinishHitReaction */
#define COLLISION_NODE_FLAG_DISABLED 0x20000000 /* skip during octree traversal (QueryCollisionTreeRange) */

#endif
