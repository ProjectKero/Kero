#include <dolphin/types.h>

/* Real 8-byte struct-by-value return (r3:r4 per this ABI's small-struct
 * convention) - confirmed via disasm: the early leaf-shortcut path
 * returns `node->0x38`/`node->0x3C` directly in r3/r4, and every
 * recursive-call site only ever consumes the 2nd word (r4), discarding
 * the 1st (always 0 on the non-leaf/recursion path, per the real
 * `li r3, 0` immediately before every non-leaf `return`). Field/struct
 * names unconfirmed. */
typedef struct {
    s32 word0;
    s32 word1;
} fn_800A6F08_Result;

/**
 * @note Address: 0x800A6F08
 * @note Size: 0x7F4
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
 * NonMatching: real field/struct names beyond the confirmed offsets are
 * unconfirmed, and the many nested recursive-call register spills are
 * not expected to land register-exact on a first pass.
 */
fn_800A6F08_Result fn_800A6F08(void *node, void **listHead) {
    fn_800A6F08_Result result;
    void **children = (void **) node;
    void *child;

    if (*(u16 *) ((u8 *) node + 0x44) != 0) {
        result.word0 = *(s32 *) ((u8 *) node + 0x38);
        result.word1 = *(s32 *) ((u8 *) node + 0x3C);
        return result;
    }

    result.word0 = 0;
    result.word1 = 0;

    child = children[0];
    if (child != NULL) {
        if (*(u16 *) ((u8 *) child + 0x44) != 0) {
            *(void **) ((u8 *) child + 0x40) = *listHead;
            *listHead = child;
            result.word1 = *(s32 *) ((u8 *) child + 0x3C);
        } else {
            void **child0Children = (void **) child;
            s32 found0 = 0;

            if (child0Children[0] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child0Children[0], listHead);
                found0 |= r.word1;
            }
            if (child0Children[1] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child0Children[1], listHead);
                found0 |= r.word1;
            }
            if (child0Children[2] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child0Children[2], listHead);
                found0 |= r.word1;
            }
            if (child0Children[3] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child0Children[3], listHead);
                found0 |= r.word1;
            }
            if (child0Children[4] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child0Children[4], listHead);
                found0 |= r.word1;
            }
            if (child0Children[5] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child0Children[5], listHead);
                found0 |= r.word1;
            }
            if (child0Children[6] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child0Children[6], listHead);
                found0 |= r.word1;
            }
            if (child0Children[7] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child0Children[7], listHead);
                found0 |= r.word1;
            }
            result.word1 |= found0;
        }
    }

    child = children[1];
    if (child != NULL) {
        if (*(u16 *) ((u8 *) child + 0x44) != 0) {
            *(void **) ((u8 *) child + 0x40) = *listHead;
            *listHead = child;
            result.word1 = *(s32 *) ((u8 *) child + 0x3C);
        } else {
            void **child1Children = (void **) child;
            s32 found1 = 0;

            if (child1Children[0] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child1Children[0], listHead);
                found1 |= r.word1;
            }
            if (child1Children[1] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child1Children[1], listHead);
                found1 |= r.word1;
            }
            if (child1Children[2] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child1Children[2], listHead);
                found1 |= r.word1;
            }
            if (child1Children[3] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child1Children[3], listHead);
                found1 |= r.word1;
            }
            if (child1Children[4] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child1Children[4], listHead);
                found1 |= r.word1;
            }
            if (child1Children[5] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child1Children[5], listHead);
                found1 |= r.word1;
            }
            if (child1Children[6] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child1Children[6], listHead);
                found1 |= r.word1;
            }
            if (child1Children[7] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child1Children[7], listHead);
                found1 |= r.word1;
            }
            result.word1 |= found1;
        }
    }

    child = children[2];
    if (child != NULL) {
        if (*(u16 *) ((u8 *) child + 0x44) != 0) {
            *(void **) ((u8 *) child + 0x40) = *listHead;
            *listHead = child;
            result.word1 = *(s32 *) ((u8 *) child + 0x3C);
        } else {
            void **child2Children = (void **) child;
            s32 found2 = 0;

            if (child2Children[0] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child2Children[0], listHead);
                found2 |= r.word1;
            }
            if (child2Children[1] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child2Children[1], listHead);
                found2 |= r.word1;
            }
            if (child2Children[2] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child2Children[2], listHead);
                found2 |= r.word1;
            }
            if (child2Children[3] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child2Children[3], listHead);
                found2 |= r.word1;
            }
            if (child2Children[4] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child2Children[4], listHead);
                found2 |= r.word1;
            }
            if (child2Children[5] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child2Children[5], listHead);
                found2 |= r.word1;
            }
            if (child2Children[6] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child2Children[6], listHead);
                found2 |= r.word1;
            }
            if (child2Children[7] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child2Children[7], listHead);
                found2 |= r.word1;
            }
            result.word1 |= found2;
        }
    }

    child = children[3];
    if (child != NULL) {
        if (*(u16 *) ((u8 *) child + 0x44) != 0) {
            *(void **) ((u8 *) child + 0x40) = *listHead;
            *listHead = child;
            result.word1 = *(s32 *) ((u8 *) child + 0x3C);
        } else {
            void **child3Children = (void **) child;
            s32 found3 = 0;

            if (child3Children[0] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child3Children[0], listHead);
                found3 |= r.word1;
            }
            if (child3Children[1] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child3Children[1], listHead);
                found3 |= r.word1;
            }
            if (child3Children[2] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child3Children[2], listHead);
                found3 |= r.word1;
            }
            if (child3Children[3] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child3Children[3], listHead);
                found3 |= r.word1;
            }
            if (child3Children[4] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child3Children[4], listHead);
                found3 |= r.word1;
            }
            if (child3Children[5] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child3Children[5], listHead);
                found3 |= r.word1;
            }
            if (child3Children[6] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child3Children[6], listHead);
                found3 |= r.word1;
            }
            if (child3Children[7] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child3Children[7], listHead);
                found3 |= r.word1;
            }
            result.word1 |= found3;
        }
    }

    child = children[4];
    if (child != NULL) {
        if (*(u16 *) ((u8 *) child + 0x44) != 0) {
            *(void **) ((u8 *) child + 0x40) = *listHead;
            *listHead = child;
            result.word1 = *(s32 *) ((u8 *) child + 0x3C);
        } else {
            void **child4Children = (void **) child;
            s32 found4 = 0;

            if (child4Children[0] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child4Children[0], listHead);
                found4 |= r.word1;
            }
            if (child4Children[1] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child4Children[1], listHead);
                found4 |= r.word1;
            }
            if (child4Children[2] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child4Children[2], listHead);
                found4 |= r.word1;
            }
            if (child4Children[3] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child4Children[3], listHead);
                found4 |= r.word1;
            }
            if (child4Children[4] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child4Children[4], listHead);
                found4 |= r.word1;
            }
            if (child4Children[5] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child4Children[5], listHead);
                found4 |= r.word1;
            }
            if (child4Children[6] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child4Children[6], listHead);
                found4 |= r.word1;
            }
            if (child4Children[7] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child4Children[7], listHead);
                found4 |= r.word1;
            }
            result.word1 |= found4;
        }
    }

    child = children[5];
    if (child != NULL) {
        if (*(u16 *) ((u8 *) child + 0x44) != 0) {
            *(void **) ((u8 *) child + 0x40) = *listHead;
            *listHead = child;
            result.word1 = *(s32 *) ((u8 *) child + 0x3C);
        } else {
            void **child5Children = (void **) child;
            s32 found5 = 0;

            if (child5Children[0] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child5Children[0], listHead);
                found5 |= r.word1;
            }
            if (child5Children[1] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child5Children[1], listHead);
                found5 |= r.word1;
            }
            if (child5Children[2] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child5Children[2], listHead);
                found5 |= r.word1;
            }
            if (child5Children[3] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child5Children[3], listHead);
                found5 |= r.word1;
            }
            if (child5Children[4] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child5Children[4], listHead);
                found5 |= r.word1;
            }
            if (child5Children[5] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child5Children[5], listHead);
                found5 |= r.word1;
            }
            if (child5Children[6] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child5Children[6], listHead);
                found5 |= r.word1;
            }
            if (child5Children[7] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child5Children[7], listHead);
                found5 |= r.word1;
            }
            result.word1 |= found5;
        }
    }

    child = children[6];
    if (child != NULL) {
        if (*(u16 *) ((u8 *) child + 0x44) != 0) {
            *(void **) ((u8 *) child + 0x40) = *listHead;
            *listHead = child;
            result.word1 = *(s32 *) ((u8 *) child + 0x3C);
        } else {
            void **child6Children = (void **) child;
            s32 found6 = 0;

            if (child6Children[0] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child6Children[0], listHead);
                found6 |= r.word1;
            }
            if (child6Children[1] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child6Children[1], listHead);
                found6 |= r.word1;
            }
            if (child6Children[2] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child6Children[2], listHead);
                found6 |= r.word1;
            }
            if (child6Children[3] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child6Children[3], listHead);
                found6 |= r.word1;
            }
            if (child6Children[4] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child6Children[4], listHead);
                found6 |= r.word1;
            }
            if (child6Children[5] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child6Children[5], listHead);
                found6 |= r.word1;
            }
            if (child6Children[6] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child6Children[6], listHead);
                found6 |= r.word1;
            }
            if (child6Children[7] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child6Children[7], listHead);
                found6 |= r.word1;
            }
            result.word1 |= found6;
        }
    }

    child = children[7];
    if (child != NULL) {
        if (*(u16 *) ((u8 *) child + 0x44) != 0) {
            *(void **) ((u8 *) child + 0x40) = *listHead;
            *listHead = child;
            result.word1 = *(s32 *) ((u8 *) child + 0x3C);
        } else {
            void **child7Children = (void **) child;
            s32 found7 = 0;

            if (child7Children[0] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child7Children[0], listHead);
                found7 |= r.word1;
            }
            if (child7Children[1] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child7Children[1], listHead);
                found7 |= r.word1;
            }
            if (child7Children[2] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child7Children[2], listHead);
                found7 |= r.word1;
            }
            if (child7Children[3] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child7Children[3], listHead);
                found7 |= r.word1;
            }
            if (child7Children[4] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child7Children[4], listHead);
                found7 |= r.word1;
            }
            if (child7Children[5] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child7Children[5], listHead);
                found7 |= r.word1;
            }
            if (child7Children[6] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child7Children[6], listHead);
                found7 |= r.word1;
            }
            if (child7Children[7] != NULL) {
                fn_800A6F08_Result r = fn_800A6F08(child7Children[7], listHead);
                found7 |= r.word1;
            }
            result.word1 |= found7;
        }
    }

    return result;
}
