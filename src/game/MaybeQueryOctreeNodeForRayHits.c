#include <dolphin/types.h>
#include "game/OctreeNode.h"

/* Sphere(-ish)-vs-AABB overlap test: `query`'s center (+0xc/+0x10/+0x14)
 * +/- its own +0x30 radius/half-extent against `node`'s extentMin/Max.
 * Real `query` struct is otherwise unconfirmed (fn_800C74C8, the leaf
 * ray-vs-mesh test this function calls, also reads its own +0x30 as a
 * max-distance bound - plausibly `query` is really a ray/segment with a
 * conservative bounding radius here, not a true sphere; not chased
 * further). Hand-derived from the 4 real `fcmpo`+`cror`-combined
 * (`>=`/`<=`) comparison pairs m2c can't decode - identical shape
 * repeated at every one of retail's own 4 manually-unrolled octree
 * levels (see this file's own doc comment). */
static s32 QueryOverlapsNode(void *query, OctreeNode *node) {
    u8 *q = (u8 *) query;
    f32 radius = *(f32 *) (q + 0x30);
    f32 qx = *(f32 *) (q + 0xc);
    f32 qy = *(f32 *) (q + 0x10);
    f32 qz = *(f32 *) (q + 0x14);

    if (!((qx + radius) >= node->extentMin[0])) return 0;
    if (!((qx - radius) <= node->extentMax[0])) return 0;
    if (!((qy + radius) >= node->extentMin[1])) return 0;
    if (!((qy - radius) <= node->extentMax[1])) return 0;
    if (!((qz + radius) >= node->extentMin[2])) return 0;
    if (!((qz - radius) <= node->extentMax[2])) return 0;
    return 1;
}

/**
 * @note Address: 0x800C711C
 * @note Size: 0x3AC
 * @note Match: 39.4% (fuzzy)
 *
 * Recursive fixed 8-ary octree walk: if `node` itself is a leaf
 * (`isLeaf != 0`), immediately defers to the real per-face ray-vs-mesh
 * test (fn_800C74C8, still undecompiled - a large Moller-Trumbore-style
 * barycentric triangle/quad intersection test, deferred as too complex
 * for this pass). Otherwise, for each of `node`'s 8 children: skips
 * NULL slots and any child whose AABB doesn't overlap `query`
 * (QueryOverlapsNode above), then either defers to fn_800C74C8 (if that
 * child is itself a leaf) or recurses into this same function - OR-
 * accumulating (a real `or`, not `add` - confirmed via disasm) every
 * child's result into the return value.
 *
 * Retail's own disasm manually unrolls this exact same test 4 levels
 * deep (node's children, grandchildren, great-grandchildren, and
 * great-great-grandchildren each get their own physically duplicated
 * copy of the AABB-test+leaf-check block) before finally using a real
 * recursive `bl` back into this same function for anything deeper -
 * the same class of retail hand-unrolling already documented for
 * game/QueryCollisionTreeRange.c's sibling-chain walk (a different,
 * unrelated cluster). Written here as plain single-level real recursion
 * instead of reproducing that 4-deep unrolling - behaviorally identical,
 * confirmed via full disasm cross-check of the leaf/AABB-test logic at
 * every one of those 4 levels (all 4 are byte-identical copies of each
 * other), but NOT an attempt at a byte-exact port.
 *
 * Called from game/fn_800C7A3C.c (still undecompiled, real 4th argument
 * ambiguous without decompiling ITS OWN caller - out of scope this
 * pass) and from still-undecompiled CullOctreeMeshFaces. Part of the same
 * previously fully-unclaimed 0x800C6F68-0x800C97C8 gap as
 * game/ClipPolygonAgainstPlane.c/game/MaybeAppendVisibleMeshFaces.c -
 * see the former's own doc comment for the cluster-wide "not
 * sound-test related" finding.
 *
 * NonMatching - control flow/fields confirmed correct via disasm (the
 * 4-level unrolling collapsed to real recursion, so this will never be
 * byte-identical to retail by construction); fn_800C74C8 left as an
 * opaque extern, not chased further.
 */
s32 MaybeQueryOctreeNodeForRayHits(void *node, void *query) {
    OctreeNode *n = (OctreeNode *) node;
    s32 result;
    s32 i;

    if (n->isLeaf != 0) {
        return fn_800C74C8(node, query);
    }

    result = 0;
    for (i = 0; i < 8; i++) {
        OctreeNode *child = n->children[i];

        if (child == NULL) {
            continue;
        }
        if (!QueryOverlapsNode(query, child)) {
            continue;
        }
        if (child->isLeaf != 0) {
            result |= fn_800C74C8((void *) child, query);
        } else {
            result |= MaybeQueryOctreeNodeForRayHits((void *) child, query);
        }
    }

    return result;
}
