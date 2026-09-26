#ifndef GAME_GROUNDPROBETREENODE_H
#define GAME_GROUNDPROBETREENODE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/**
 * A node in the fixed 8-ary spatial partition tree CollectGroundProbeLeavesInBox
 * (0x800C9F34) walks to collect ground/ledge-probe candidates - the
 * `actorNode`/`tree` root every one of this cluster's callers reads from
 * `g_actorManager->field0x1C` (see game/UpdateGroundLedgeProbeMovementState.c's
 * own `actorNode` and game/UpdateHoleCompletionMovementState.c's own
 * `tree`, both already-landed).
 *
 * Same 8-ary-children/AABB/`isLeaf` shape as game/OctreeNode.h's own
 * `OctreeNode` and game/CollisionNode.h's own `CollisionNode` - a THIRD,
 * separate struct/cluster (different address range, different real
 * usage), not a reuse of either. Unlike `OctreeNode` (which only ever
 * OR-accumulates a boolean ray-hit result), a matching LEAF here gets
 * pushed onto the caller's own result list via `next` - the exact same
 * "next pointer @0x40" field game/fn_800C98EC.c's own doc comment already
 * documents for that list's OWN walk (confirmed: fn_800CA24C's return
 * value - built by pushing onto this list - is passed directly as
 * fn_800C98EC's own `arg1` list-to-walk argument at every real call site).
 */
typedef struct GroundProbeTreeNode {
    /* +0x00 */ struct GroundProbeTreeNode *children[8]; /* only valid when !isLeaf */
    /* +0x20 */ Vec boxMin;
    /* +0x2C */ Vec boxMax;
    /* +0x38 */ u8 unk38[8]; /* unconfirmed - never read by CollectGroundProbeLeavesInBox */
    /* +0x40 */ struct GroundProbeTreeNode *next; /* result-list link, pushed front-first */
    /* +0x44 */ u16 unk44; /* unconfirmed - never read by CollectGroundProbeLeavesInBox */
    /* +0x46 */ u16 isLeaf;
} GroundProbeTreeNode;

#endif
