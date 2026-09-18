#include <dolphin/types.h>
#include <dolphin/vec.h>
#include "game/CollisionNode.h"
#include "game/ActorManager.h"
#include "game/QueryCollisionTreeRange.h"
#include "game/TestSegmentVsFaceNode.h"
#include "game/TestSegmentVsCapsuleNode.h"
#include "game/GetArrayElementField0xC.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/TransformPoints.h"
#include "game/fn_800B6FE0.h"

extern f32 lbl_8029ED5C; /* "no candidate yet"/init sentinel - same value AccumulateSweepAgainstFaceRecordList.c
                           * writes into its own record's +0xc field; unread by this function's own body but
                           * kept for parity with the shared "record" scratch layout this whole cluster reuses. */
extern f32 lbl_8029ED74; /* half-width scale factor multiplied against `threshold` to pad the octree range
                           * query box on every axis - unconfirmed real value. */

/**
 * @note Address: 0x800B6FE0
 * @note Size: 0x348
 * @note Match: 23.86%
 *
 * Collects every `CollisionNode` within `threshold` of the segment from
 * `actor`'s own cached position (`actor+0x38`, the same AABB-shaped
 * record layout as `CollisionNode` itself - `extentMin`@0x20/`extentMax`@0x2c/
 * `pos`@0x38) to `*pos`, returning them spliced into a singly-linked
 * result list via each node's own `resultNext` field (same convention as
 * every other search in this cluster).
 *
 * Builds an axis-aligned query box from `actor`'s own `pos +/- extentMin/
 * extentMax`, padded by `threshold * lbl_8029ED74` on every axis, and
 * range-queries the world octree (`g_actorManager->poolNodeListHead`) via
 * the already-landed `QueryCollisionTreeRange` (mask `0x104`). Walks the
 * returned candidate chain (NOT the octree's own sibling `next` - the
 * `resultNext` field QueryCollisionTreeRange already spliced), skipping
 * `actor`'s own node (pointer-identity self-exclusion) and any node with
 * `COLLISION_NODE_FLAG_TABLE_ENTRY` set.
 *
 * Populates a shared "record" scratch (same layout as the sibling
 * `TestSegmentVsFaceNode`/`TestSegmentVsCapsuleNode` callees expect: +0
 * self, +4 threshold, +8 winner-node out slot, +0x28/+0x34 the raw
 * world-space point pair `actor->pos`/`*pos`) once up front, then per
 * candidate:
 *   - `COLLISION_NODE_FLAG_FACE` nodes: `TestSegmentVsFaceNode(record,
 *     node, NULL)` (self-derives its own table entry from `node`'s
 *     `shapeIndex`).
 *   - otherwise, looks up `node`'s own array-table entry chain via
 *     `GetArrayElementField0xC(g_actorManager->shapeTable, node->
 *     shapeIndex)`; if one exists, walks it (`entry+0x2c` next pointer),
 *     testing each entry whose own `+0xc` flag byte has bit `0x20` set via
 *     `TestSegmentVsFaceNode(record, node, entry)`, stopping at the first
 *     hit.
 *   - otherwise dispatches on `node->flags & 3` (same box/quad(0-1),
 *     sphere(2), capsule(3) convention as `TestVerticalProbeVsCollisionNode`):
 *     types 0/1 build `node`'s world-to-local matrix and transform the
 *     stashed point pair into `record+0xb8`/`record+0xc4`, then test
 *     whether the local-space `*pos` point (posB, `record+0xc4`) falls
 *     within `node`'s own `extentMin/extentMax` padded by `threshold` on
 *     each axis (a simple point-vs-padded-AABB test, `posA`/`actor->pos`
 *     is transformed too but never read back); type 3 forwards straight
 *     to `TestSegmentVsCapsuleNode`; type 2 runs the same inline
 *     `radius*node->scale.x + threshold` XZ-distance sphere test as this
 *     cluster's other type-2 branches (`TestVerticalProbeVsCollisionNode`),
 *     using the node's own world `pos`/point B directly (no local-space
 *     transform needed for a sphere).
 *
 * On any hit, splices `node` onto the accumulating result list (via
 * `resultNext`) and continues to the next candidate (no early return -
 * every matching candidate in the queried box is collected).
 *
 * `node`/`actor` are now real `CollisionNode *`/offset-cast pointers per
 * this cluster's established conventions (see include/game/CollisionNode.h).
 * NonMatching first pass, written as scalar C rather than retail's real
 * paired-single instruction selection for the delta/box-overlap math (same
 * class of gap already documented on game/TestSegmentVsFaceNode.c/
 * game/TestSegmentVsCapsuleNode.c in this exact cluster) - every field
 * offset, flag bit, and helper call argument confirmed via full
 * instruction cross-check against ground-truth disasm
 * (build/GKREB2/asm/auto_01_800B6FE0_text.s).
 */
CollisionNode *fn_800B6FE0(void *actor, Vec *pos, f32 threshold) {
    u8 *a = (u8 *) actor;
    f32 pad = lbl_8029ED74 * threshold;
    f32 boxMin[3];
    f32 boxMax[3];
    CollisionNode *node;
    CollisionNode *result = NULL;
    u8 mtx[0x40] __attribute__((aligned(16)));
    u8 record[0xd0];

    boxMin[0] = *(f32 *) (a + 0x38) + *(f32 *) (a + 0x20) - pad;
    boxMin[1] = *(f32 *) (a + 0x3c) + *(f32 *) (a + 0x24) - pad;
    boxMin[2] = *(f32 *) (a + 0x40) + *(f32 *) (a + 0x28) - pad;
    boxMax[0] = *(f32 *) (a + 0x38) + *(f32 *) (a + 0x2c) + pad;
    boxMax[1] = *(f32 *) (a + 0x3c) + *(f32 *) (a + 0x30) + pad;
    boxMax[2] = *(f32 *) (a + 0x40) + *(f32 *) (a + 0x34) + pad;

    node = (CollisionNode *) QueryCollisionTreeRange(
        g_actorManager->poolNodeListHead, boxMin, boxMax, 0x104);
    if (node == NULL) {
        return NULL;
    }

    *(void **) (record + 0x00) = actor;
    *(f32 *) (record + 0x04) = threshold;
    *(void **) (record + 0x08) = NULL;
    *(f32 *) (record + 0x0c) = lbl_8029ED5C;
    *(f32 *) (record + 0x28) = *(f32 *) (a + 0x38);
    *(f32 *) (record + 0x2c) = *(f32 *) (a + 0x3c);
    *(f32 *) (record + 0x30) = *(f32 *) (a + 0x40);
    *(f32 *) (record + 0x34) = pos->x;
    *(f32 *) (record + 0x38) = pos->y;
    *(f32 *) (record + 0x3c) = pos->z;

    while (node != NULL) {
        CollisionNode *next = node->resultNext;
        s32 hit = 0;

        if ((void *) node != actor) {
            u32 flags = node->flags;

            if (flags & COLLISION_NODE_FLAG_TABLE_ENTRY) {
                /* excluded entirely */
            } else if (flags & COLLISION_NODE_FLAG_FACE) {
                hit = TestSegmentVsFaceNode(record, node, NULL);
            } else {
                u8 *entry = (u8 *) (void *) (s32) GetArrayElementField0xC(
                    (u8 *) g_actorManager->shapeTable, node->shapeIndex);

                if (entry != NULL) {
                    while (entry != NULL) {
                        if (entry[0xc] & 0x20) {
                            hit = TestSegmentVsFaceNode(record, node, entry);
                        }
                        if (hit != 0) {
                            break;
                        }
                        entry = *(u8 **) (entry + 0x2c);
                    }
                } else {
                    s32 shapeType = flags & COLLISION_NODE_FLAG_SHAPE_KIND_MASK;

                    if (shapeType == 2) {
                        u8 *shapeEntry = (u8 *) g_actorManager->shapeTable + node->shapeIndex * 8;
                        u8 *shapeData = *(u8 **) (shapeEntry + 8);
                        f32 radius = *(f32 *) (shapeData + 0x1c);
                        f32 paddedRadius = radius * node->scale.x + threshold;
                        f32 dx = node->pos.x - pos->x;
                        f32 dz = node->pos.z - pos->z;

                        hit = ((dx * dx + dz * dz) < (paddedRadius * paddedRadius)) ? 1 : 0;
                    } else if (shapeType == 3) {
                        hit = TestSegmentVsCapsuleNode(record, node);
                    } else {
                        BuildNodeWorldToLocalMtx(mtx, node);
                        TransformPoints(mtx, record + 0xb8, record + 0x28, 2);

                        hit = 1;
                        if (*(f32 *) (record + 0xc4) + threshold < node->extentMin.x) {
                            hit = 0;
                        } else if (*(f32 *) (record + 0xc4) - threshold > node->extentMax.x) {
                            hit = 0;
                        } else if (*(f32 *) (record + 0xc8) + threshold < node->extentMin.y) {
                            hit = 0;
                        } else if (*(f32 *) (record + 0xc8) - threshold > node->extentMax.y) {
                            hit = 0;
                        } else if (*(f32 *) (record + 0xcc) + threshold < node->extentMin.z) {
                            hit = 0;
                        } else if (*(f32 *) (record + 0xcc) - threshold > node->extentMax.z) {
                            hit = 0;
                        }
                    }
                }
            }
        }

        if (hit) {
            node->resultNext = result;
            result = node;
        }
        node = next;
    }

    return result;
}
