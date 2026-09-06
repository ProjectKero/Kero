#include <dolphin/types.h>
#include "game/CollisionNode.h"
#include "game/GetArrayElementField0xC.h"
#include "game/TransformPoints.h"
#include "game/TestSegmentVsCapsuleNode.h"
#include "game/TestSegmentVsFaceNode.h"
#include "game/BuildNodeWorldToLocalMtx.h"

extern void *g_actorManager;
extern f32 lbl_8029ED5C; /* large "no hit yet" sentinel - see game/FindNearestSteppableNodeY.c */
extern const f32 kSegmentIntersectZero; /* 0.0f */


/* not independently landed - shape test dispatched for face/polygon
 * candidates (flag bit 0x80, and each 0x20-flagged array-table entry),
 * matching this cluster's usual (record, node, entry) shape-test call
 * shape (entry may be NULL for the "whole node is one face" case). */
/* not independently landed - shape test for type-3 (capsule) nodes. */

/**
 * @note Address: 0x800B6D94
 * @note Size: 0x24C
 *
 * A point-vs-node shape test, same family as game/TestVerticalProbeVsCollisionNode.c/
 * game/ResolveActorSweepCollision.c (`node`'s own flags @0x10, shapeIndex @0x14,
 * extents min @0x20/0x24/0x28 and max @0x2c/0x30/0x34, position
 * @0x38/0x3c/0x40). `self` carries a Vec3 at @0x38/0x3c/0x40 (copied
 * into a small local "record" together with `pos` and `threshold`,
 * then passed by address to `TestSegmentVsFaceNode`/`TestSegmentVsCapsuleNode` - same
 * (record, node[, entry]) call shape used throughout this cluster).
 *
 * - If `node` has flag bit 0x80 (face/polygon), dispatches straight to
 *   `TestSegmentVsFaceNode(record, node, NULL)`.
 * - Otherwise walks `node`'s array-table entries
 *   (`g_actorManager->0x4c[node->shapeIndex]`, each via its own `+0x2c`
 *   "next" field), dispatching every entry with flag bit 0x20 to
 *   `TestSegmentVsFaceNode(record, node, entry)` - returning 1 immediately on the
 *   first hit. If the table exists but no entry hits, returns 0
 *   outright (unlike game/fn_800B32D0.c's sibling dispatcher, which
 *   falls through to the type-based tests below even after an
 *   unsuccessful table walk).
 * - Only when `node` has no array table at all does it fall through to
 *   `node`'s own 2-bit type field: type 2 is a sphere test (`|node's
 *   position - pos|^2 < (shapeData->0x1c * node->0x68 + threshold)^2`,
 *   the same `shapeData->0x1c` radius lookup as game/ResolveSweepVsCapsuleNode.c,
 *   scaled by a node-local factor `node->0x68`); type 3 dispatches to
 *   `TestSegmentVsCapsuleNode(record, node)`; types 0/1 build `node`'s local matrix
 *   (`BuildNodeWorldToLocalMtx`) and transform `pos` into it, testing the threshold-
 *   padded local point against `node`'s own local min/max extents
 *   directly (no polygon/footprint test, unlike game/TestVerticalProbeVsCollisionNode.c's
 *   own types 0/1 - this is a plain padded-AABB containment check).
 *
 * `node` is now a real `CollisionNode *` (see include/game/CollisionNode.h);
 * `node->scale.x`'s exact meaning is best-effort ("scale factor" per its
 * multiplicative use against the shape radius). NonMatching: every
 * branch's real math and control flow (including the array-table
 * early-return asymmetry vs game/fn_800B32D0.c) confirmed via full
 * instruction cross-check against ground-truth disasm. Rewritten as
 * plain scalar C (retail's paired-single sphere-distance math folded
 * into named scalars) - no byte-match attempted given the unlanded
 * TestSegmentVsFaceNode/TestSegmentVsCapsuleNode dependencies.
 */
s32 TestPointVsCollisionNode(void *self, void *node, f32 *pos, f32 threshold) {
    CollisionNode *n = (CollisionNode *) node;
    /* 0xd0 bytes, NOT 0x1c: TestSegmentVsFaceNode/TestSegmentVsCapsuleNode both write their own
     * scratch posA/posB (world-to-local-transformed segment endpoints)
     * into this same record buffer at +0xb8..+0xcf - a genuine stack-
     * buffer-overrun bug found while landing those 2 dependencies (the
     * buffer only needs to be this big, not the full 0x160-byte `sweep`
     * struct game/ResolveActorSweepCollision.c uses for the same field
     * layout, since nothing here reads the sweep-only fields beyond +0x18). */
    u8 record[0xd0] __attribute__((aligned(4)));
    void *entry;

    *(void **) (record + 0x00) = self;
    *(f32 *) (record + 0x04) = threshold;
    *(s32 *) (record + 0x08) = 0;
    *(f32 *) (record + 0x0c) = lbl_8029ED5C;
    *(f32 *) (record + 0x10) = kSegmentIntersectZero;
    *(f32 *) (record + 0x14) = kSegmentIntersectZero;
    *(f32 *) (record + 0x18) = kSegmentIntersectZero;

    if (n->flags & 0x80) {
        return TestSegmentVsFaceNode(record, node, NULL);
    }

    entry = (void *) (s32) MaybeGetArrayElementField0xC(
        *(void **) ((u8 *) g_actorManager + 0x4c), n->shapeIndex);
    if (entry != NULL) {
        for (; entry != NULL; entry = *(void **) ((u8 *) entry + 0x2c)) {
            if ((*(u8 *) ((u8 *) entry + 0xc) & 0x20) &&
                TestSegmentVsFaceNode(record, node, entry) != 0) {
                return 1;
            }
        }
        return 0;
    }

    switch (n->flags & 3) {
    case 2: {
        u8 *shapeEntry = (u8 *) (*(u8 **) ((u8 *) g_actorManager + 0x4c)) +
                          (n->shapeIndex * 8);
        void *shapeData = *(void **) (shapeEntry + 8);
        f32 radius = *(f32 *) ((u8 *) shapeData + 0x1c) * n->scale.x + threshold;
        f32 dx = n->pos.x - pos[0];
        f32 dy = n->pos.y - pos[1];
        f32 dz = n->pos.z - pos[2];

        return (dx * dx + dy * dy + dz * dz) < (radius * radius);
    }
    case 3:
        return TestSegmentVsCapsuleNode(record, node);
    default: {
        u8 mtx[0x40] __attribute__((aligned(16)));
        f32 local[3];

        BuildNodeWorldToLocalMtx(mtx, node);
        TransformPoints(mtx, local, pos, 1);

        if ((local[0] + threshold) < n->extentMin.x ||
            (local[0] - threshold) > n->extentMax.x ||
            (local[1] + threshold) < n->extentMin.y ||
            (local[1] - threshold) > n->extentMax.y ||
            (local[2] + threshold) < n->extentMin.z ||
            (local[2] - threshold) > n->extentMax.z) {
            return 0;
        }
        return 1;
    }
    }
}
