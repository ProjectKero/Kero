#include <dolphin/types.h>
#include "dolphin/vec.h"
#include "game/fn_800C9F34.h"
#include "game/CheckAabbOverlap.h"
#include "game/GroundProbeTreeNode.h"

/**
 * @note Address: 0x800C9F34
 * @note Size: 0x2A8
 * @note Match: 96.79% (fuzzy)
 *
 * Control flow, field offsets, and every branch condition confirmed
 * byte-identical to retail (688 vs retail's 680 bytes, 116 raw-byte
 * diffs, all pure register-number swaps plus 2 real extra `mr`
 * register-shuffle instructions retail doesn't have - no structural/
 * logic gap). Residual: at the level-2->3 and level-3->4 "node passed the
 * AABB+leaf test, now descend into its own children" transitions, retail
 * reuses the register that already held the found node directly as the
 * next loop's running child-array pointer (no copy needed, since a node's
 * `children` field sits at its own base address); this compile inserts an
 * extra `mr` at both of those same 2 transitions instead (the level-1->2
 * transition already matches - both sides copy there). Tried: declaring
 * each level's node pointer function-wide vs. block-scoped inside its own
 * loop body (worse, 122 diffs); a raw `((GroundProbeTreeNode **) b)[k]`
 * cast in place of `b->children[k]` (no effect - MWCC already treats them
 * identically); and swapping `*listHead` for the equivalent direct
 * `*((GroundProbeTreeNode **) outFlag)` cast at each push site (no
 * additional effect once the below is applied). One reordering DID help:
 * interleaving `k`'s and `j`'s declarations directly next to the pointer
 * locals they index (`s32 k;` right after `box1`; `s32 j;` right after
 * `b`), instead of grouping all 4 loop counters together at the end,
 * closed 2 raw-byte diffs and 10 instruction mismatches (118->116 bytes,
 * 96.44%->96.79%) - found via a decomp-permuter candidate (its own
 * genetic-mode score 9590, one of ~4000 tie-or-better candidates it saved
 * across two runs - true total iterations tried is unknown, the saved
 * count is a lower bound) and hand-verified against a clean rebuild
 * before landing; the candidate's own additional mutations (see above)
 * were tested independently and discarded as inert. The 2 extra `mr`s
 * themselves are still open: every saved candidate from both runs that
 * scored better than this either matched this same fix with no further
 * gain, or reordered a side-effecting AABB-test call (or an
 * `&node->box` address-of) ahead of that node's own NULL check - a real
 * correctness hazard on the `arg0[i]`/`a->children[j]` array-end case,
 * rejected each time. Good candidate for another `kero-permuter-
 * workflow` pass, seeded fresh from this file's current source.
 *
 * Walks `arg0`'s fixed 8-ary spatial partition tree (see
 * game/GroundProbeTreeNode.h's own doc comment), collecting every LEAF
 * node whose AABB overlaps `box` into a singly-linked result list (each
 * matching node is pushed front-first onto `*outFlag` via its own `next`
 * field - `outFlag` really holds a `GroundProbeTreeNode *` list head
 * despite its `s32 *` ABI type, kept to match the already-100%-matched
 * game/CheckAabbOverlap.c/fn_800CA24C's own caller-side `s32 outFlag`
 * local).
 *
 * Retail hand-unrolls this same "test box vs AABB, then either push (if
 * leaf) or descend into children" step 4 levels deep (this function's own
 * 8-wide loop, its children's own 8-wide loop, their children's own, and
 * their children's own) before finally recursing back into this same
 * function for anything deeper - the first 3 of those 4 levels get their
 * AABB test auto-inlined, reproducing CheckAabbOverlap's own compiled body
 * (including its boolean-materialize-then-test shape) exactly; the deepest
 * hand-unrolled level (immediately next to the real recursive call) keeps
 * a real `bl CheckAabbOverlap`. Since MWCC's inliner never folds a call
 * across translation units (retail's single original TU had them
 * together; this project's own per-function split moved
 * game/CheckAabbOverlap.c out to a separate file), reproducing the first
 * 3 levels' exact shape needs a local `static` copy of that same body
 * (`TestBoxOverlap` below - MWCC's `-inline auto` DOES fold a small
 * `static` helper used at multiple call sites within its own TU) rather
 * than a direct call to the real (now cross-TU) CheckAabbOverlap.
 */
static s32 TestBoxOverlap(f32 *box1, f32 *otherMin, f32 *otherMax) {
    if (box1[0] > otherMax[0] || box1[1] > otherMax[1] || box1[2] > otherMax[2] ||
        box1[3] < otherMin[0] || box1[4] < otherMin[1] || box1[5] < otherMin[2]) {
        return 0;
    }
    return 1;
}

void fn_800C9F34(GroundProbeTreeNode **arg0, Vec *box, s32 *outFlag) {
    f32 *box1 = (f32 *) box;
    s32 k;
    GroundProbeTreeNode **listHead = (GroundProbeTreeNode **) outFlag;
    GroundProbeTreeNode *a;
    GroundProbeTreeNode *b;
    s32 j;
    GroundProbeTreeNode *c;
    GroundProbeTreeNode *d;
    s32 i;
    s32 m;

    for (i = 0; i < 8; i++) {
        a = arg0[i];
        if (a == NULL) {
            continue;
        }
        if (!TestBoxOverlap(box1, (f32 *) &a->boxMin, (f32 *) &a->boxMax)) {
            continue;
        }
        if (a->isLeaf != 0) {
            a->next = *listHead;
            *listHead = a;
            continue;
        }

        for (j = 0; j < 8; j++) {
            b = a->children[j];
            if (b == NULL) {
                continue;
            }
            if (!TestBoxOverlap(box1, (f32 *) &b->boxMin, (f32 *) &b->boxMax)) {
                continue;
            }
            if (b->isLeaf != 0) {
                b->next = *listHead;
                *listHead = b;
                continue;
            }

            for (k = 0; k < 8; k++) {
                c = b->children[k];
                if (c == NULL) {
                    continue;
                }
                if (!TestBoxOverlap(box1, (f32 *) &c->boxMin, (f32 *) &c->boxMax)) {
                    continue;
                }
                if (c->isLeaf != 0) {
                    c->next = *listHead;
                    *listHead = c;
                    continue;
                }

                for (m = 0; m < 8; m++) {
                    d = c->children[m];
                    if (d == NULL) {
                        continue;
                    }
                    if (!CheckAabbOverlap(box1, (f32 *) &d->boxMin, (f32 *) &d->boxMax)) {
                        continue;
                    }
                    if (d->isLeaf != 0) {
                        d->next = *listHead;
                        *listHead = d;
                        continue;
                    }
                    fn_800C9F34((GroundProbeTreeNode **) d, box, outFlag);
                }
            }
        }
    }
}
