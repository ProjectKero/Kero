#include <dolphin/types.h>
#include "game/TestCollisionNodeAabbOverlap.h"
#include "game/sweep_800B7B3C.h"

/* fn_8012C5C4's real, confirmed signature (game/fn_8012C5C4.c, TRUE 100%
 * 2026-09-10): 3-arg (void *node, void *outMin, void *outMax) - the prior
 * local extern's spurious 4th `radius` param has been dropped, same fix
 * as game/TestCollisionNodeAabbOverlap.c. */
extern void fn_8012C5C4(void *node, f32 *outMin, f32 *outMax);

 /* game/sweep/sweep_800B7B3C.c */
/* see game/TestCollisionNodeAabbOverlap.c's own comment - same unclear-signature extern. */

extern f32 lbl_8029ED58;
extern f32 lbl_8029ED5C;

/**
 * @note Address: 0x800B7810
 * @note Size: 0x32C
 *
 * Adjacent to the previously-unclaimed 33-function cluster (just past its
 * originally-scoped end at 0x800B7B3C). A recursive octree/spatial-tree
 * AABB range query: `root` is a tree node (u8 type @+0x16, 2 = "branch"
 * with a child-list head @+0x8; anything else = "leaf"), each node also
 * carrying a sibling-chain pointer @+0x4, a flags word @+0x10 (bit
 * 0x20000000 = disabled, tested via fn_800B7B3C's own inverted check;
 * bit 0x00400000 gets cleared on any node this collects, presumably a
 * "visited" mark), and an output-chain pointer @+0x1C this function
 * reuses both to splice sibling matches together and to link the final
 * result list.
 *
 * For every sibling node whose flags are active and match `mask` (0 = no
 * filter), resolves its AABB via fn_8012C5C4 (now TRUE 100%) and tests it
 * against [queryMin, queryMax]. On overlap: if the node is a
 * branch, recurses into its own child list one level via a nested copy of
 * this exact same 2-argument test (again a further nested copy for a 3rd
 * level), and at the deepest explicit level, uses fn_800B7B3C/
 * TestCollisionNodeAabbOverlap.c directly against each grandchild - any grandchild that is
 * itself a branch is queried via a genuine recursive call into this same
 * function, gathering its own returned list; any leaf grandchild is
 * spliced onto the accumulating list directly. Non-branch nodes at any
 * level are collected directly the same way.
 *
 * This exact "2 levels manually unrolled, 3rd level via real recursion"
 * shape is confirmed via full instruction cross-check against ground-
 * truth disasm (matches m2c's own raw structural output, not a
 * simplification) - same class of retail hand-unrolling already
 * documented for game/fn_800B21B4.c's recursive AABB-merge walk.
 *
 * UPDATED 2026-09-10 (now that fn_8012C5C4 is independently TRUE 100%):
 * fixed 2 real bugs found via a fresh diff. (1) Both fn_8012C5C4 calls
 * passed a spurious 4th `radius` argument - the real disasm never sets up
 * a 4th argument register for either call. (2) The node1/node2 AABB
 * overlap tests were plain `if (A && B && ... && F) { ...body... }`
 * short-circuit chains; retail's real shape instead materializes the
 * result into a scratch register FIRST (`s32 overlapN = 0;` immediately
 * after the fn_8012C5C4 call, `overlapN = 1;` only inside the 6-condition
 * if), then gates the branch/leaf body behind a separate `if (overlapN)`
 * - matching the exact same speculative-result-register restructuring
 * fix already landed in game/TestCollisionNodeAabbOverlap.c. Declaring
 * `overlapN` (uninitialized) up front and assigning `overlapN = 0;` at
 * its real first-use point (right after the fn_8012C5C4 call, not at the
 * top of the block) was needed too - matches retail's own transient `r0`
 * usage instead of promoting it to a persistent callee-saved register.
 * raw_bytes_match: 136/203 -> 113/203 instruction mismatches, 776 -> 808
 * bytes (retail is 812). NonMatching, 2 residuals remain: the same
 * `lfs f0`/`lfs f1` minSeed/maxSeed register-swap-plus-hoist-timing
 * tie-break as TestCollisionNodeAabbOverlap.c (not fixable there either),
 * and one real asymmetry in the 6th (last) condition's branch shape -
 * retail's conditions 1-5 each branch directly to a shared `li r0,1`
 * (fail-setter) instruction on individual failure, then condition 6 is
 * inverted (branches PAST the fail-setter on success instead); this
 * compile has all 6 conditions branch to the same shared post-fail-setter
 * point uniformly (the natural short-circuit-AND shape), landing on
 * `li r0,1` only via condition 6's own fallthrough - logically equivalent,
 * but not byte-identical. Tried on node1's block only, not chased further
 * given time budget. Control flow and every field offset confirmed
 * correct via full instruction cross-check against ground-truth disasm.
 */
void *QueryCollisionTreeRange(void *root, void *queryMin, void *queryMax, s32 mask) {
    u8 *node1 = (u8 *) root;
    void *result = NULL;

    while (node1 != NULL) {
        s32 flags1 = *(s32 *) (node1 + 0x10);

        if (!(flags1 & 0x20000000) && (mask == 0 || (flags1 & mask))) {
            f32 min1[3], max1[3];
            s32 overlap1;

            min1[0] = lbl_8029ED5C;
            min1[1] = lbl_8029ED5C;
            min1[2] = lbl_8029ED5C;
            max1[0] = lbl_8029ED58;
            max1[1] = lbl_8029ED58;
            max1[2] = lbl_8029ED58;
            fn_8012C5C4(node1, min1, max1);

            overlap1 = 0;
            if (!(*(f32 *) ((u8 *) queryMax + 0) < min1[0]) &&
                !(*(f32 *) ((u8 *) queryMin + 0) > max1[0]) &&
                !(*(f32 *) ((u8 *) queryMax + 4) < min1[1]) &&
                !(*(f32 *) ((u8 *) queryMin + 4) > max1[1]) &&
                !(*(f32 *) ((u8 *) queryMax + 8) < min1[2]) &&
                !(*(f32 *) ((u8 *) queryMin + 8) > max1[2])) {
                overlap1 = 1;
            }

            if (overlap1) {
                if (node1[0x16] == 2) {
                    u8 *node2 = *(u8 **) (node1 + 8);
                    void *result2 = NULL;

                    while (node2 != NULL) {
                        s32 flags2 = *(s32 *) (node2 + 0x10);

                        if (!(flags2 & 0x20000000) && (mask == 0 || (flags2 & mask))) {
                            f32 min2[3], max2[3];
                            s32 overlap2;

                            min2[0] = lbl_8029ED5C;
                            min2[1] = lbl_8029ED5C;
                            min2[2] = lbl_8029ED5C;
                            max2[0] = lbl_8029ED58;
                            max2[1] = lbl_8029ED58;
                            max2[2] = lbl_8029ED58;
                            fn_8012C5C4(node2, min2, max2);

                            overlap2 = 0;
                            if (!(*(f32 *) ((u8 *) queryMax + 0) < min2[0]) &&
                                !(*(f32 *) ((u8 *) queryMin + 0) > max2[0]) &&
                                !(*(f32 *) ((u8 *) queryMax + 4) < min2[1]) &&
                                !(*(f32 *) ((u8 *) queryMin + 4) > max2[1]) &&
                                !(*(f32 *) ((u8 *) queryMax + 8) < min2[2]) &&
                                !(*(f32 *) ((u8 *) queryMin + 8) > max2[2])) {
                                overlap2 = 1;
                            }

                            if (overlap2) {
                                if (node2[0x16] == 2) {
                                    u8 *node3 = *(u8 **) (node2 + 8);
                                    void *result3 = NULL;

                                    while (node3 != NULL) {
                                        if (fn_800B7B3C((u32 *) node3) &&
                                            (mask == 0 || (*(s32 *) (node3 + 0x10) & mask)) &&
                                            TestCollisionNodeAabbOverlap(node3, queryMin, queryMax)) {
                                            if (node3[0x16] == 2) {
                                                void *sub = QueryCollisionTreeRange(*(void **) (node3 + 8), queryMin, queryMax, mask);

                                                if (sub != NULL) {
                                                    void *last = sub;
                                                    while (*(void **) ((u8 *) last + 0x1C) != NULL) {
                                                        last = *(void **) ((u8 *) last + 0x1C);
                                                    }
                                                    *(void **) ((u8 *) last + 0x1C) = result3;
                                                    result3 = sub;
                                                }
                                            } else {
                                                *(void **) (node3 + 0x1C) = result3;
                                                result3 = node3;
                                                *(s32 *) (node3 + 0x10) &= ~0x00400000;
                                            }
                                        }
                                        node3 = *(u8 **) (node3 + 4);
                                    }

                                    if (result3 != NULL) {
                                        void *last = result3;
                                        while (*(void **) ((u8 *) last + 0x1C) != NULL) {
                                            last = *(void **) ((u8 *) last + 0x1C);
                                        }
                                        *(void **) ((u8 *) last + 0x1C) = result2;
                                        result2 = result3;
                                    }
                                } else {
                                    *(void **) (node2 + 0x1C) = result2;
                                    result2 = node2;
                                    *(s32 *) (node2 + 0x10) &= ~0x00400000;
                                }
                            }
                        }
                        node2 = *(u8 **) (node2 + 4);
                    }

                    if (result2 != NULL) {
                        void *last = result2;
                        while (*(void **) ((u8 *) last + 0x1C) != NULL) {
                            last = *(void **) ((u8 *) last + 0x1C);
                        }
                        *(void **) ((u8 *) last + 0x1C) = result;
                        result = result2;
                    }
                } else {
                    *(void **) (node1 + 0x1C) = result;
                    result = node1;
                    *(s32 *) (node1 + 0x10) &= ~0x00400000;
                }
            }
        }
        node1 = *(u8 **) (node1 + 4);
    }

    return result;
}
