#include <dolphin/types.h>

extern void fn_8012C5C4(void *node, void *outMin, void *outMax); /* still undecompiled */

/**
 * @note Address: 0x800B21B4
 * @note Size: 0x618
 *
 * Biggest function in this cluster. Walks the sibling chain starting at
 * `b` (each node's own `+4` is "next sibling", `+8` is "first child",
 * `+0x16` a state byte); for every node whose state isn't 8, if the
 * node's own AABB-merge flags (+0x10, bits 0x20100040) aren't already
 * set AND `a`'s own AABB (max at +0x20/+0x24/+0x28, min at
 * +0x2c/+0x30/+0x34 - same layout as fn_800B5FF0.c/fn_800B76C8.c) is
 * still "empty" (min==max on every axis - the same "not yet
 * initialized" convention as BuildAabbCorners-style callers elsewhere),
 * calls fn_8012C5C4(node, &a->max, &a->min) to seed/merge `a`'s AABB
 * from `node`. If the node has its own state==2, or if its own `+8`
 * child chain is non-NULL at all, recurses into
 * fn_800B21B4(node, node->8) - once conditionally before the AABB-merge
 * check (state==2 only) and unconditionally again afterward (any state
 * with a child) - a real, deliberate double-visit of state==2 nodes'
 * children, not a bug introduced by this rewrite (confirmed by
 * instruction-for-instruction cross-check against the raw disasm's own
 * literal double `bl fn_800B21B4`). Finally propagates the node's own
 * "already merged" flags (+0x10, bits 0x800100) up into `a`'s own +0x10
 * before advancing to the next sibling. Real struct/field names beyond
 * the confirmed offsets, and fn_8012C5C4's exact role (AABB
 * expand/merge, 3-pointer signature confirmed via all call sites here),
 * are unconfirmed.
 *
 * NonMatching, large residual (604/1560 bytes - retail is ~3x bigger):
 * tried relying on MWCC's own -O4 recursive-call inliner to reproduce
 * retail's shape (this project's documented "trust the optimizer, don't
 * hand-unroll" lesson worked for auto-unrolled for-loops - see
 * kero_unrolled_loop_ctr_plateau memory), but it does not apply here -
 * MWCC compiles this plain recursive function as a genuinely small loop
 * with 2 real `bl fn_800B21B4` call sites, while retail's disasm shows
 * the same per-node body manually unrolled 2 levels deep (the first
 * `fn_800B21B4(node, node->8)` call inlined into a full copy of this
 * function's own loop, and that copy's own first-pass call inlined
 * again one more level, before finally falling back to a real `bl` at
 * the 3rd level) - i.e. retail's real source most likely duplicated
 * this logic by hand (or used a forced-inline idiom this project has no
 * established convention for yet), not a register/scheduling
 * tie-break. Logic and field offsets are still fully confirmed correct
 * via direct instruction-for-instruction cross-check against the raw
 * disasm (build/GKREB2/asm/auto_01_800B21B4_text.s) at every nesting
 * level; only the inlining depth differs. Not chased further given the
 * size a faithful hand-unroll would take - a good target to revisit
 * with more time.
 */
void fn_800B21B4(void *a, void *b) {
    u8 *node = (u8 *) b;

    while (node != NULL) {
        u8 state = *(u8 *) (node + 0x16);

        if (state == 2 && *(void **) (node + 8) != NULL) {
            fn_800B21B4(node, *(void **) (node + 8));
        }

        if (state != 8) {
            if (!(*(u32 *) (node + 0x10) & 0x20100040)) {
                u8 *a1 = (u8 *) a;
                if (*(f32 *) (a1 + 0x20) == *(f32 *) (a1 + 0x2c) && *(f32 *) (a1 + 0x24) == *(f32 *) (a1 + 0x30) && *(f32 *) (a1 + 0x28) == *(f32 *) (a1 + 0x34)) {
                    fn_8012C5C4(node, a1 + 0x20, a1 + 0x2c);
                }
            }
            if (*(void **) (node + 8) != NULL) {
                fn_800B21B4(node, *(void **) (node + 8));
            }
            {
                u32 flags = *(u32 *) (node + 0x10) & 0x800100;
                if (flags != 0) {
                    *(u32 *) ((u8 *) a + 0x10) |= flags;
                }
            }
        }

        node = *(u8 **) (node + 4);
    }
}
