#include <dolphin/types.h>
#include "game/CollisionNode.h"
#include "game/GetArrayElementField0xC.h"
#include "game/TransformPoints.h"
#include "game/TestSegmentVsCapsuleNode.h"
#include "game/TestSegmentVsFaceNode.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/ActorManager.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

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
 * @note Match: 82.29%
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
 * multiplicative use against the shape radius). NonMatching, improved
 * 39.3% -> 82.3% fuzzy this pass: every branch's real math and control
 * flow (including the array-table early-return asymmetry vs
 * game/fn_800B32D0.c) confirmed via full instruction cross-check against
 * ground-truth disasm and m2c.
 *
 * TWO real bugs found and fixed this pass (see inline comments at their
 * exact sites below): (1) `record`'s own +0x28/+0x34 "posA/posB" segment-
 * endpoint fields (self's world position, then `pos`) were never
 * populated - every callee reading them (TestSegmentVsFaceNode/
 * TestSegmentVsCapsuleNode, and this function's own default-case
 * TransformPoints call) was reading uninitialized stack garbage; (2)
 * `record` itself was undersized (0xd0 bytes, from an earlier pass) -
 * ground-truth disasm's real 0x1c0-byte stack frame only makes sense as
 * the FULL 0x160-byte `sweep`-shaped struct game/ResolveActorSweepCollision.c
 * uses for this identical shared record layout, so widened accordingly.
 * The type-2 (sphere) case's squared-distance math is real Gekko paired-
 * single SIMD (`ps_sub`/`ps_mul`/`ps_madd`/`ps_sum0`, same idiom as
 * game/ComputeDistanceHelpers.c/game/ResolveCircleOverlapXZ.c) - m2c can't decode
 * it, hand-transcribed from ground-truth disasm as an inline asm block.
 * Still NonMatching: TestSegmentVsFaceNode is unlanded, so full byte-
 * match isn't attempted; the remaining ~115 real diffs are register/
 * instruction-scheduling residuals (a load-both-then-store-both ordering
 * on the self/pos word copies, a couple of register-numbering swaps in
 * the paired-single math) not yet chased further.
 */
s32 TestPointVsCollisionNode(void *self, void *node, f32 *pos, f32 threshold) {
    CollisionNode *n = (CollisionNode *) node;
    /* REVISED this pass: the earlier "0xd0 bytes, not the full 0x160"
     * sizing was itself wrong - ground-truth disasm's real stack frame
     * (0x1c0 vs the 0xd0-sized version's 0x130) is only explained by the
     * FULL 0x160-byte `sweep`-shaped struct game/ResolveActorSweepCollision.c
     * uses for this exact same shared (self, threshold, ..., posA, posB)
     * record layout - even though this function itself only ever reads/
     * writes up to +0xcf, retail declares the real struct TYPE as its
     * local (not a byte-count-trimmed array), so its full `sizeof`
     * still reserves the stack space regardless of which fields this
     * particular caller touches. */
    u8 record[0x160] __attribute__((aligned(4)));
    void *entry;

    *(void **) (record + 0x00) = self;
    *(f32 *) (record + 0x04) = threshold;
    /* Real stack-buffer-overrun-fix bug found this pass: record's own
     * +0x28/+0x34 segment-endpoint fields (self's own world position,
     * then `pos`) were never populated here - TestSegmentVsFaceNode/
     * TestSegmentVsCapsuleNode (and this function's own default-case
     * TransformPoints call, +0x28..+0x3f as its 2-point source) all read
     * these fields as their real world-space input, so every one of
     * their calls was reading uninitialized stack garbage. Confirmed via
     * m2c against ground-truth disasm (`self->unk38/3c/40`, `pos->unk0/
     * 4/8` written to these exact offsets before any branch). Also raw
     * u32 word copies (not f32) - retail's real disasm uses plain lwz/
     * stw here, not lfs/stfs, confirming these are treated as bare
     * relocated bytes, not floating-point loads. Statement order matters
     * too: retail populates this segment BEFORE the +0x08..+0x18
     * zero/sentinel fields below, not after. */
    *(u32 *) (record + 0x28) = *(u32 *) ((u8 *) self + 0x38);
    *(u32 *) (record + 0x2c) = *(u32 *) ((u8 *) self + 0x3c);
    *(u32 *) (record + 0x30) = *(u32 *) ((u8 *) self + 0x40);
    *(u32 *) (record + 0x34) = *(u32 *) (pos + 0);
    *(u32 *) (record + 0x38) = *(u32 *) (pos + 1);
    *(u32 *) (record + 0x3c) = *(u32 *) (pos + 2);
    *(s32 *) (record + 0x08) = 0;
    *(f32 *) (record + 0x0c) = lbl_8029ED5C;
    *(f32 *) (record + 0x10) = kSegmentIntersectZero;
    *(f32 *) (record + 0x14) = kSegmentIntersectZero;
    *(f32 *) (record + 0x18) = kSegmentIntersectZero;

    if (n->flags & 0x80) {
        return TestSegmentVsFaceNode(record, node, NULL);
    }

    entry = (void *) (s32) MaybeGetArrayElementField0xC(
        g_actorManager->shapeTable, n->shapeIndex);
    if (entry != NULL) {
        for (; entry != NULL; entry = *(void **) ((u8 *) entry + 0x2c)) {
            if ((*(u8 *) ((u8 *) entry + 0xc) & 0x20) &&
                TestSegmentVsFaceNode(record, node, entry) != 0) {
                return 1;
            }
        }
        return 0;
    }

    /* Case bodies written in this specific order (default, 3, 2) because
     * MWCC lays out a switch's case bodies in SOURCE TEXTUAL order after
     * the dispatch chain, not numeric order - ground-truth disasm shows
     * retail's default-case code immediately after the dispatch, with
     * case 2's body last (near the function's very end); the dispatch
     * comparisons themselves are unaffected (still value-based, not
     * position-based) so this is purely a code-layout/register-pressure
     * fix, not a logic change. */
    switch (n->flags & 3) {
    default: {
        u8 mtx[0x40];
        /* Retail transforms BOTH `record`'s own posA (self's position,
         * +0x28) AND posB (`pos`, +0x34) through `mtx` in one 2-point
         * TransformPoints call - the exact same (record, mtx, count=2)
         * shape TestSegmentVsFaceNode/TestSegmentVsCapsuleNode use for
         * their own segment endpoints - writing the results back into
         * this same shared buffer at +0xb8 (posA', discarded - only
         * `pos`'s own transform is actually tested below) and +0xc4
         * (posB', the local-space point this switch case really wants).
         * Confirmed via m2c against ground-truth disasm: a plain
         * `TransformPoints(mtx, local, pos, 1)` into a separate small
         * local (this cluster's earlier guess) is numerically equivalent
         * but not the real call shape - it also explained an entire
         * unexplained ~0x70-byte stack-frame-size gap once fixed. */
        Vec *localPos = (Vec *) (record + 0xc4);

        BuildNodeWorldToLocalMtx(mtx, node);
        TransformPoints(mtx, record + 0xb8, record + 0x28, 2);

        if ((localPos->x + *(f32 *) (record + 0x04)) < n->extentMin.x ||
            (localPos->x - *(f32 *) (record + 0x04)) > n->extentMax.x ||
            (localPos->y + *(f32 *) (record + 0x04)) < n->extentMin.y ||
            (localPos->y - *(f32 *) (record + 0x04)) > n->extentMax.y ||
            (localPos->z + *(f32 *) (record + 0x04)) < n->extentMin.z ||
            (localPos->z - *(f32 *) (record + 0x04)) > n->extentMax.z) {
            return 0;
        }
        return 1;
    }
    case 3:
        return TestSegmentVsCapsuleNode(record, node);
    case 2: {
        u8 *shapeEntry = (u8 *) ((u8 *) g_actorManager->shapeTable) +
                          (n->shapeIndex * 8);
        void *shapeData = *(void **) (shapeEntry + 8);
        /* Real Gekko paired-single squared-distance idiom (same ps_sub/
         * ps_mul/ps_madd/ps_sum0 shape as game/ComputeDistanceHelpers.c/
         * game/ResolveCircleOverlapXZ.c) - `n->pos` vs `record`'s own copy of `pos`
         * at +0x34 (not `pos` directly - matches this cluster's usual
         * "read through the shared record buffer" convention). m2c can't
         * decode paired-single, hand-transcribed from ground-truth disasm. */
        register f32 *a = &n->pos.x;
        register f32 *b = (f32 *) (record + 0x34);
        register f32 xy, z1;
        register f32 distSq;
#ifdef __MWERKS__ // clang-format off
        ASM {
            psq_l    xy, 0(a), 0, 0
            psq_l    z1, 0(b), 0, 0
            ps_sub   xy, xy, z1
            psq_l    z1, 8(a), 1, 0
            psq_l    distSq, 8(b), 1, 0
            ps_sub   z1, z1, distSq
            ps_mul   xy, xy, xy
            ps_madd  z1, z1, z1, xy
            ps_sum0  distSq, z1, xy, xy
        }
#endif // clang-format on
        {
            f32 radius = *(f32 *) ((u8 *) shapeData + 0x1c) * n->scale.x + *(f32 *) (record + 0x04);
            if (distSq < (radius * radius)) {
                return 1;
            }
            return 0;
        }
    }
    }
}
