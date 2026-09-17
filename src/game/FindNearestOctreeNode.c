#include <dolphin/types.h>
#include "game/FindNearestOctreeNode.h"
#include "game/OctreeNode.h"

/* Real out-of-line `fabsf` (game/fabsf.c) - that file's own comment
 * already identifies THIS function as its sole real caller (a `bl`, not
 * the `__fabsf` intrinsic MWCC would otherwise inline as a bare
 * `ps_abs`). No shared header exists for it yet; declared locally like
 * this project's other ad-hoc real-function externs. */
extern f32 fabsf(f32 x);

/* Real leaf point-vs-node test, still undecompiled (0x800CB3FC, size
 * 0x354). Real 3-arg signature confirmed via ground-truth disasm at
 * every one of its 5 real call sites: the 4 inside this function (one
 * per manually-unrolled octree level retail duplicates - see this
 * function's own comment) plus one more inside still-undecompiled
 * game/fn_800CB750.c - m2c's own per-call-site arg-count guess drops the
 * leading `node` argument at every one of these sites (the same known
 * class of bug already documented elsewhere in this project: the
 * register holding it was last written by unrelated code, not this call
 * site's own setup). */
extern s32 fn_800CB3FC(void *node, void *point, FoundNodeResult *out);

/* Point-vs-node XZ containment test (Y is deliberately NOT tested here -
 * this octree's own leaf/node distinction is purely horizontal; the
 * caller-side FoundNodeResult.dist comparison is what actually picks the
 * closest node in Y). Real 4 fcmpo+cror-combined (`>=`/`<=`) comparison
 * pairs m2c can't decode, hand-derived from disasm - same idiom as
 * game/MaybeQueryOctreeNodeForRayHits.c's own QueryOverlapsNode, minus
 * the radius/Y terms that function's different caller needs. */
static s32 PointWithinNodeXZ(void *point, OctreeNode *node) {
    f32 *pt = (f32 *) point;

    if (!(pt[0] >= node->extentMin[0])) return 0;
    if (!(pt[0] <= node->extentMax[0])) return 0;
    if (!(pt[2] >= node->extentMin[2])) return 0;
    if (!(pt[2] <= node->extentMax[2])) return 0;
    return 1;
}

/**
 * @note Address: 0x800CAFAC
 * @note Size: 0x448
 * @note Match: 49.58%
 *
 * Recursive fixed 8-ary octree nearest-node search, reusing the SAME
 * `OctreeNode` layout (see game/OctreeNode.h) as the unrelated
 * game/MaybeQueryOctreeNodeForRayHits.c cluster - identical
 * children[8]/extentMin/extentMax/isLeaf field offsets confirmed via
 * direct disasm cross-check, though this is a separate octree instance
 * serving the ground/ledge-probe node-search cluster this file lives in
 * (game/FindNearestNodeAndCacheResult.c/game/FindNearestNodeAndStoreResult.c,
 * both already-landed callers of this function).
 *
 * If `self` itself is a leaf, immediately tail-defers to fn_800CB3FC (the
 * real per-leaf point-vs-node distance/threshold test) with `out`
 * untouched, returning its result directly. Otherwise, walks `self`'s 8
 * children: skips NULL slots and any child whose XZ extent doesn't
 * contain `point` (PointWithinNodeXZ above), then either defers to
 * fn_800CB3FC (leaf child) or recurses into this same function
 * (non-leaf child) with a local scratch `FoundNodeResult`, seeded once
 * with `out->dist` before the whole loop starts (NOT re-seeded per
 * child - confirmed via disasm; a later child's search is compared
 * against whatever the previous LEAF/recursive call last left in that
 * same scratch record, not freshly reset each iteration). Whichever
 * child search wins - `fabsf(candidate.dist - point.y) <
 * fabsf(out->dist - point.y)`, i.e. closest in Y, real out-of-line
 * `fabsf` (see this file's own top comment), not the `__fabsf`
 * intrinsic - gets copied wholesale into `*out`, and the running
 * boolean `found` is set.
 *
 * Retail manually unrolls this exact same AABB-test+leaf-check block 4
 * levels deep (self's children, grandchildren, great-grandchildren, and
 * great-great-grandchildren each get their own physically duplicated
 * copy) before finally using a real recursive `bl` back into this same
 * function for anything deeper - the same class of retail hand-unrolling
 * already documented for game/MaybeQueryOctreeNodeForRayHits.c's own
 * sibling walk (confirmed here via full disasm cross-check: all 4 levels
 * are byte-identical copies of each other, down to the exact stack-slot
 * choice used to carry each level's own scratch `FoundNodeResult`).
 * Written here as plain single-level real recursion instead of
 * reproducing that 4-deep unrolling - behaviorally identical, but NOT an
 * attempt at a byte-exact port (this will never be byte-identical to
 * retail by construction, same as that sibling file).
 *
 * NonMatching - control flow/fields/callees confirmed correct via disasm
 * (build/GKREB2/asm/auto_01_800CA310_text.s); fn_800CB3FC left as an
 * opaque extern, not chased further this pass.
 */
s32 FindNearestOctreeNode(void *self, void *point, FoundNodeResult *out) {
    OctreeNode *n = (OctreeNode *) self;
    FoundNodeResult tmp;
    s32 found;
    s32 i;

    if (n->isLeaf != 0) {
        return fn_800CB3FC(self, point, out);
    }

    found = 0;
    tmp.dist = out->dist;

    for (i = 0; i < 8; i++) {
        OctreeNode *child = n->children[i];
        s32 childFound;

        if (child == NULL) {
            continue;
        }
        if (!PointWithinNodeXZ(point, child)) {
            continue;
        }

        if (child->isLeaf != 0) {
            childFound = fn_800CB3FC((void *) child, point, &tmp);
        } else {
            childFound = FindNearestOctreeNode((void *) child, point, &tmp);
        }

        if (childFound &&
            fabsf(tmp.dist - ((f32 *) point)[1]) < fabsf(out->dist - ((f32 *) point)[1])) {
            found = 1;
            *out = tmp;
        }
    }

    return found;
}
