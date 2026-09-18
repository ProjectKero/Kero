#include <dolphin/types.h>

/* Real 8-byte struct-by-value return (r3:r4 per this ABI's small-struct
 * convention) - confirmed via disasm: the early leaf-shortcut path
 * returns `node->0x38`/`node->0x3C` directly in r3/r4, and every
 * recursive-call site only ever consumes the 2nd word (r4), discarding
 * the 1st (always 0 on the non-leaf/recursion path, per the real
 * `li r3, 0` immediately before every non-leaf `return`). Field/struct
 * names unconfirmed.
 *
 * Modeled as a plain `s64` (word0 in the high 32 bits/r3, word1 in the
 * low 32 bits/r4 - the same physical register pair a 2-field struct
 * return uses under this ABI) rather than a real 2-field struct: an
 * aggregate-typed return forces MWCC to materialize a real stack temp
 * at EVERY one of the 64 recursive call sites just to extract `.word1`
 * (confirmed empirically - this compiled to a 544-byte stack frame vs
 * retail's real 32 bytes, with a dedicated 8-byte slot per call site,
 * even after removing the named local and accessing `.word1` directly
 * on the call expression, zero byte change either way), where a scalar
 * `s64` truncated to `s32` is plain register arithmetic with no such
 * spill - closed 640 of the 640-byte gap this alone (2676->2208 bytes).
 * Only the function's own top-level return value is a real `s64`; the
 * accumulator threaded through the body (`result` in the function below)
 * is kept as a plain `s32` and widened to `s64` only at the final
 * `return`, since word0 (the high 32 bits) is provably always 0 outside
 * the immediate top-level leaf-return path - modeling it as a 64-bit
 * masked-combine value at every intermediate site reintroduced the same
 * per-site `li rX, 0x0` overhead the struct version had. */
typedef s64 fn_800A6F08_Result;

/**
 * @note Address: 0x800A6F08
 * @note Size: 0x7F4
 * @note Match: 97.28% (fuzzy)
 *
 * Real 8-child tree-node walk, manually unrolled 2 full levels deep in
 * retail (recursion only kicks in from the 3rd level onward - a real,
 * intentional performance-motivated unroll confirmed via disasm, not a
 * refactor target - a natural `for` loop over either level compiles to a
 * genuine runtime loop here instead of retail's real duplicated blocks,
 * since MWCC's own unroller declines to unroll a loop containing a call):
 * if `node` itself is a leaf (`node->0x44 != 0`), links it onto the
 * front of `*listHead` (`node->0x40 = *listHead; *listHead = node;`) and
 * returns `{node->0x38, node->0x3C}` directly. Otherwise, for each of
 * `node`'s own 8 children (`node[i]`, `i` in 0..7, pointer array at
 * offset 0): if the child is itself a leaf, links it the same way and
 * OVERWRITES (not accumulates - real disasm distinction, not a bug) the
 * returned `word1` with the child's own `0x3C` field; otherwise walks
 * THAT child's own 8 grandchildren, recursively calling this same
 * function on each non-null one and OR-accumulating each call's own
 * `word1` into a per-child flag, itself then OR'd into the returned
 * `word1`.
 *
 * Confirmed via full ground-truth disasm - every field offset, the
 * struct-by-value return shape, and the leaf-overwrite-vs-recursion-OR
 * distinction checked directly against
 * build/GKREB2/asm/auto_01_800A63DC_text.s. Written as 8 explicit
 * per-child blocks (each with its own 8 explicit grandchild checks)
 * rather than a loop specifically because a loop wrapping the recursive
 * call did not get unrolled by -O4 (verified: dropped size from 2036 to
 * 648 bytes and match from ~20% to a large structural mismatch).
 *
 * UPDATE 2026-09-10 (elfutil.py diff --full byte-level pass): compiled
 * size was 2676 bytes vs retail's real 2036 (640 bytes over) - fixed 2
 * real bugs, closing the ENTIRE size gap to byte-exact (2036 == 2036),
 * 397->193 real mismatches. (1) The struct-by-value return type forced a
 * real stack-spilled temp at all 64 recursive call sites (see the
 * `fn_800A6F08_Result` typedef's own comment for the full derivation) -
 * remodeled as `s64` with an `s32` accumulator widened only at the
 * final `return`. (2) A real missing-logic bug: the top-level leaf-node
 * shortcut path (when `node` itself, not a child, is a leaf) read
 * `node->0x38`/`node->0x3C` and returned directly WITHOUT first linking
 * `node` onto `*listHead` (`node->0x40 = *listHead; *listHead = node;`)
 * - every child-level leaf case already did this linking correctly, but
 * this file's own top comment's own claim that the top-level path does
 * it too was never actually implemented in the C body; retail's disasm
 * confirms the 2 missing stores. Remaining 193 mismatches are a genuine
 * register-rotation tie-break (this compile's `node`/`result` locals
 * consistently land in r29/r30 where retail uses r30/r29 - tried
 * swapping their declaration order, zero effect) - not chased further.
 */
fn_800A6F08_Result CollectLeafNodesRecursive(void *node, void **listHead) {
    s32 result;
    void **children = (void **) node;
    void *child;

    if (*(u16 *) ((u8 *) node + 0x44) != 0) {
        s32 word0;
        s32 word1;

        *(void **) ((u8 *) node + 0x40) = *listHead;
        *listHead = node;
        word0 = *(s32 *) ((u8 *) node + 0x38);
        word1 = *(s32 *) ((u8 *) node + 0x3C);
        return ((s64) (u32) word0 << 32) | (u32) word1;
    }

    result = 0;

    child = children[0];
    if (child != NULL) {
        if (*(u16 *) ((u8 *) child + 0x44) != 0) {
            *(void **) ((u8 *) child + 0x40) = *listHead;
            *listHead = child;
            result = *(s32 *) ((u8 *) child + 0x3C);
        } else {
            void **child0Children = (void **) child;
            s32 found0 = 0;

            if (child0Children[0] != NULL) {
                found0 |= (s32) CollectLeafNodesRecursive(child0Children[0], listHead);
            }
            if (child0Children[1] != NULL) {
                found0 |= (s32) CollectLeafNodesRecursive(child0Children[1], listHead);
            }
            if (child0Children[2] != NULL) {
                found0 |= (s32) CollectLeafNodesRecursive(child0Children[2], listHead);
            }
            if (child0Children[3] != NULL) {
                found0 |= (s32) CollectLeafNodesRecursive(child0Children[3], listHead);
            }
            if (child0Children[4] != NULL) {
                found0 |= (s32) CollectLeafNodesRecursive(child0Children[4], listHead);
            }
            if (child0Children[5] != NULL) {
                found0 |= (s32) CollectLeafNodesRecursive(child0Children[5], listHead);
            }
            if (child0Children[6] != NULL) {
                found0 |= (s32) CollectLeafNodesRecursive(child0Children[6], listHead);
            }
            if (child0Children[7] != NULL) {
                found0 |= (s32) CollectLeafNodesRecursive(child0Children[7], listHead);
            }
            result |= found0;
        }
    }

    child = children[1];
    if (child != NULL) {
        if (*(u16 *) ((u8 *) child + 0x44) != 0) {
            *(void **) ((u8 *) child + 0x40) = *listHead;
            *listHead = child;
            result = *(s32 *) ((u8 *) child + 0x3C);
        } else {
            void **child1Children = (void **) child;
            s32 found1 = 0;

            if (child1Children[0] != NULL) {
                found1 |= (s32) CollectLeafNodesRecursive(child1Children[0], listHead);
            }
            if (child1Children[1] != NULL) {
                found1 |= (s32) CollectLeafNodesRecursive(child1Children[1], listHead);
            }
            if (child1Children[2] != NULL) {
                found1 |= (s32) CollectLeafNodesRecursive(child1Children[2], listHead);
            }
            if (child1Children[3] != NULL) {
                found1 |= (s32) CollectLeafNodesRecursive(child1Children[3], listHead);
            }
            if (child1Children[4] != NULL) {
                found1 |= (s32) CollectLeafNodesRecursive(child1Children[4], listHead);
            }
            if (child1Children[5] != NULL) {
                found1 |= (s32) CollectLeafNodesRecursive(child1Children[5], listHead);
            }
            if (child1Children[6] != NULL) {
                found1 |= (s32) CollectLeafNodesRecursive(child1Children[6], listHead);
            }
            if (child1Children[7] != NULL) {
                found1 |= (s32) CollectLeafNodesRecursive(child1Children[7], listHead);
            }
            result |= found1;
        }
    }

    child = children[2];
    if (child != NULL) {
        if (*(u16 *) ((u8 *) child + 0x44) != 0) {
            *(void **) ((u8 *) child + 0x40) = *listHead;
            *listHead = child;
            result = *(s32 *) ((u8 *) child + 0x3C);
        } else {
            void **child2Children = (void **) child;
            s32 found2 = 0;

            if (child2Children[0] != NULL) {
                found2 |= (s32) CollectLeafNodesRecursive(child2Children[0], listHead);
            }
            if (child2Children[1] != NULL) {
                found2 |= (s32) CollectLeafNodesRecursive(child2Children[1], listHead);
            }
            if (child2Children[2] != NULL) {
                found2 |= (s32) CollectLeafNodesRecursive(child2Children[2], listHead);
            }
            if (child2Children[3] != NULL) {
                found2 |= (s32) CollectLeafNodesRecursive(child2Children[3], listHead);
            }
            if (child2Children[4] != NULL) {
                found2 |= (s32) CollectLeafNodesRecursive(child2Children[4], listHead);
            }
            if (child2Children[5] != NULL) {
                found2 |= (s32) CollectLeafNodesRecursive(child2Children[5], listHead);
            }
            if (child2Children[6] != NULL) {
                found2 |= (s32) CollectLeafNodesRecursive(child2Children[6], listHead);
            }
            if (child2Children[7] != NULL) {
                found2 |= (s32) CollectLeafNodesRecursive(child2Children[7], listHead);
            }
            result |= found2;
        }
    }

    child = children[3];
    if (child != NULL) {
        if (*(u16 *) ((u8 *) child + 0x44) != 0) {
            *(void **) ((u8 *) child + 0x40) = *listHead;
            *listHead = child;
            result = *(s32 *) ((u8 *) child + 0x3C);
        } else {
            void **child3Children = (void **) child;
            s32 found3 = 0;

            if (child3Children[0] != NULL) {
                found3 |= (s32) CollectLeafNodesRecursive(child3Children[0], listHead);
            }
            if (child3Children[1] != NULL) {
                found3 |= (s32) CollectLeafNodesRecursive(child3Children[1], listHead);
            }
            if (child3Children[2] != NULL) {
                found3 |= (s32) CollectLeafNodesRecursive(child3Children[2], listHead);
            }
            if (child3Children[3] != NULL) {
                found3 |= (s32) CollectLeafNodesRecursive(child3Children[3], listHead);
            }
            if (child3Children[4] != NULL) {
                found3 |= (s32) CollectLeafNodesRecursive(child3Children[4], listHead);
            }
            if (child3Children[5] != NULL) {
                found3 |= (s32) CollectLeafNodesRecursive(child3Children[5], listHead);
            }
            if (child3Children[6] != NULL) {
                found3 |= (s32) CollectLeafNodesRecursive(child3Children[6], listHead);
            }
            if (child3Children[7] != NULL) {
                found3 |= (s32) CollectLeafNodesRecursive(child3Children[7], listHead);
            }
            result |= found3;
        }
    }

    child = children[4];
    if (child != NULL) {
        if (*(u16 *) ((u8 *) child + 0x44) != 0) {
            *(void **) ((u8 *) child + 0x40) = *listHead;
            *listHead = child;
            result = *(s32 *) ((u8 *) child + 0x3C);
        } else {
            void **child4Children = (void **) child;
            s32 found4 = 0;

            if (child4Children[0] != NULL) {
                found4 |= (s32) CollectLeafNodesRecursive(child4Children[0], listHead);
            }
            if (child4Children[1] != NULL) {
                found4 |= (s32) CollectLeafNodesRecursive(child4Children[1], listHead);
            }
            if (child4Children[2] != NULL) {
                found4 |= (s32) CollectLeafNodesRecursive(child4Children[2], listHead);
            }
            if (child4Children[3] != NULL) {
                found4 |= (s32) CollectLeafNodesRecursive(child4Children[3], listHead);
            }
            if (child4Children[4] != NULL) {
                found4 |= (s32) CollectLeafNodesRecursive(child4Children[4], listHead);
            }
            if (child4Children[5] != NULL) {
                found4 |= (s32) CollectLeafNodesRecursive(child4Children[5], listHead);
            }
            if (child4Children[6] != NULL) {
                found4 |= (s32) CollectLeafNodesRecursive(child4Children[6], listHead);
            }
            if (child4Children[7] != NULL) {
                found4 |= (s32) CollectLeafNodesRecursive(child4Children[7], listHead);
            }
            result |= found4;
        }
    }

    child = children[5];
    if (child != NULL) {
        if (*(u16 *) ((u8 *) child + 0x44) != 0) {
            *(void **) ((u8 *) child + 0x40) = *listHead;
            *listHead = child;
            result = *(s32 *) ((u8 *) child + 0x3C);
        } else {
            void **child5Children = (void **) child;
            s32 found5 = 0;

            if (child5Children[0] != NULL) {
                found5 |= (s32) CollectLeafNodesRecursive(child5Children[0], listHead);
            }
            if (child5Children[1] != NULL) {
                found5 |= (s32) CollectLeafNodesRecursive(child5Children[1], listHead);
            }
            if (child5Children[2] != NULL) {
                found5 |= (s32) CollectLeafNodesRecursive(child5Children[2], listHead);
            }
            if (child5Children[3] != NULL) {
                found5 |= (s32) CollectLeafNodesRecursive(child5Children[3], listHead);
            }
            if (child5Children[4] != NULL) {
                found5 |= (s32) CollectLeafNodesRecursive(child5Children[4], listHead);
            }
            if (child5Children[5] != NULL) {
                found5 |= (s32) CollectLeafNodesRecursive(child5Children[5], listHead);
            }
            if (child5Children[6] != NULL) {
                found5 |= (s32) CollectLeafNodesRecursive(child5Children[6], listHead);
            }
            if (child5Children[7] != NULL) {
                found5 |= (s32) CollectLeafNodesRecursive(child5Children[7], listHead);
            }
            result |= found5;
        }
    }

    child = children[6];
    if (child != NULL) {
        if (*(u16 *) ((u8 *) child + 0x44) != 0) {
            *(void **) ((u8 *) child + 0x40) = *listHead;
            *listHead = child;
            result = *(s32 *) ((u8 *) child + 0x3C);
        } else {
            void **child6Children = (void **) child;
            s32 found6 = 0;

            if (child6Children[0] != NULL) {
                found6 |= (s32) CollectLeafNodesRecursive(child6Children[0], listHead);
            }
            if (child6Children[1] != NULL) {
                found6 |= (s32) CollectLeafNodesRecursive(child6Children[1], listHead);
            }
            if (child6Children[2] != NULL) {
                found6 |= (s32) CollectLeafNodesRecursive(child6Children[2], listHead);
            }
            if (child6Children[3] != NULL) {
                found6 |= (s32) CollectLeafNodesRecursive(child6Children[3], listHead);
            }
            if (child6Children[4] != NULL) {
                found6 |= (s32) CollectLeafNodesRecursive(child6Children[4], listHead);
            }
            if (child6Children[5] != NULL) {
                found6 |= (s32) CollectLeafNodesRecursive(child6Children[5], listHead);
            }
            if (child6Children[6] != NULL) {
                found6 |= (s32) CollectLeafNodesRecursive(child6Children[6], listHead);
            }
            if (child6Children[7] != NULL) {
                found6 |= (s32) CollectLeafNodesRecursive(child6Children[7], listHead);
            }
            result |= found6;
        }
    }

    child = children[7];
    if (child != NULL) {
        if (*(u16 *) ((u8 *) child + 0x44) != 0) {
            *(void **) ((u8 *) child + 0x40) = *listHead;
            *listHead = child;
            result = *(s32 *) ((u8 *) child + 0x3C);
        } else {
            void **child7Children = (void **) child;
            s32 found7 = 0;

            if (child7Children[0] != NULL) {
                found7 |= (s32) CollectLeafNodesRecursive(child7Children[0], listHead);
            }
            if (child7Children[1] != NULL) {
                found7 |= (s32) CollectLeafNodesRecursive(child7Children[1], listHead);
            }
            if (child7Children[2] != NULL) {
                found7 |= (s32) CollectLeafNodesRecursive(child7Children[2], listHead);
            }
            if (child7Children[3] != NULL) {
                found7 |= (s32) CollectLeafNodesRecursive(child7Children[3], listHead);
            }
            if (child7Children[4] != NULL) {
                found7 |= (s32) CollectLeafNodesRecursive(child7Children[4], listHead);
            }
            if (child7Children[5] != NULL) {
                found7 |= (s32) CollectLeafNodesRecursive(child7Children[5], listHead);
            }
            if (child7Children[6] != NULL) {
                found7 |= (s32) CollectLeafNodesRecursive(child7Children[6], listHead);
            }
            if (child7Children[7] != NULL) {
                found7 |= (s32) CollectLeafNodesRecursive(child7Children[7], listHead);
            }
            result |= found7;
        }
    }

    return (s64) (u32) result;
}
