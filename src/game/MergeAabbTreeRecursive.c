#include <dolphin/types.h>
#include "game/fn_8012C5C4.h"

/**
 * @note Address: 0x800B21B4
 * @note Size: 0x618
 * @note Match: 96.68% (fuzzy)
 *
 * Biggest function in this cluster. Walks the sibling chain starting at
 * `b` (each node's own `+4` is "next sibling", `+8` is "first child",
 * `+0x16` a state byte). Per node, `state` is dispatched through what
 * compiles as a 3-value switch (retail's disasm is a binary-search-style
 * compare cascade against the sorted case set {2, 3, 8}: compare to the
 * median value 3 first, then branch to a `state==2` compare on the low
 * side or a `state==8` compare on the high side - the textbook MWCC
 * lowering for `switch (state) { case 2: ...; case 3: default: ...; case
 * 8: break; }` with a small, non-dense case set):
 *   - state==8: skip the node entirely (no merge, no recursion).
 *   - state==2: first conditionally recurses into
 *     MergeAabbTreeRecursive(node, node->8), then falls through to the shared
 *     case-3/default path below.
 *   - state==3 or anything else (0, 1, or >3): shared path - if the
 *     node's own AABB-merge flags (+0x10, bits 0x20100040) aren't
 *     already set AND `a`'s own AABB (max at +0x20/+0x24/+0x28, min at
 *     +0x2c/+0x30/+0x34 - same layout as
 *     MaybeTestAabbAgainstFrustum.c/TestPointInsideConvexFaceRegion.c) is still "empty"
 *     (max<=min on every axis - an ordered `<=` compare, not a plain
 *     `==`: retail's disasm uses fcmpo+cror(eq,lt,eq) at every one of
 *     these checks, the compiled shape of `<=`, never fcmpu - the same
 *     "not yet initialized" convention as BuildAabbCorners-style callers
 *     elsewhere), calls fn_8012C5C4(node, &a->max, &a->min) to seed/merge
 *     `a`'s AABB from `node`; then unconditionally recurses again into
 *     MergeAabbTreeRecursive(node, node->8) if the child chain is non-NULL (the
 *     exact same call as the state==2 case's own recursion - a real,
 *     deliberate double-visit of state==2 nodes' children, not a bug;
 *     confirmed by instruction-for-instruction cross-check against the
 *     raw disasm's own literal double `bl MergeAabbTreeRecursive`); finally
 *     propagates the node's own "already merged" flags (+0x10, bits
 *     0x800100) up into `a`'s own +0x10.
 * Then advances to the next sibling. `b` is never NULL-checked on entry -
 * confirmed a real precondition, not a missed guard: all 11 real `bl
 * MergeAabbTreeRecursive` sites in the retail DOL (2 external, at 0x80022810 and
 * 0x8002993c, plus 1 inside fn_800B2058.c at 0x800b2180, plus the 8
 * self-recursive sites below) null-check the child pointer immediately
 * before the call - so the sibling loop below is a real `do {} while`,
 * not a `while {}`. Real struct/field names beyond the confirmed
 * offsets, and fn_8012C5C4's exact role (AABB expand/merge, 3-pointer
 * signature confirmed via all call sites here), are unconfirmed.
 *
 * Retail hand-unrolled BOTH recursive call sites above (the conditional
 * state==2 one and the unconditional one - identical args,
 * `MergeAabbTreeRecursive(node, node->8)`) 2 levels deep before falling back to a
 * real `bl`: verified by counting every real `bl MergeAabbTreeRecursive` in the raw
 * disasm (build/GKREB2/asm/auto_01_800B21B4_text.s) - there are exactly
 * 8, not 2, which only matches "inline level 1 gives 2 copies (one per
 * call site), each of which inlines its own 2 call sites again for 4
 * level-2 copies, each with 2 real calls" (1 + 2 + 4 = 7 total copies of
 * the per-node loop body, 4*2 = 8 real calls at the bottom). Reproduced
 * below as 3 nested macros (RECURSE_LEVEL2 innermost/real-call,
 * RECURSE_LEVEL1 wraps 2 copies of RECURSE_LEVEL2, the real function body
 * wraps 2 copies of RECURSE_LEVEL1) - pure text substitution, not real
 * function calls, so MWCC compiles each expansion as its own flattened
 * instruction sequence, same as retail's literal source duplication.
 *
 * NonMatching: was 604/1560 bytes differing (36.07% fuzzy match) before
 * this pass, with a flat 2-`bl` shape 1/3 retail's size. This pass (the
 * 8-`bl`/2-level manual unroll above, the `==`->`<=` operator fix, the
 * switch-shaped dispatch, and the `while`->`do-while` loop shape) brings
 * it to 96.68% fuzzy match (build/GKREB2/report.json) at the real 1560-
 * byte size - every real op, branch shape, and nesting level now matches
 * the disasm exactly (confirmed instruction-for-instruction at every one
 * of the 7 loop-body copies, including the innermost AABB_MERGE_INTO/
 * AABB_PROPAGATE_FLAGS_INTO sequences). The remaining 24-byte/193-
 * instruction-alignment gap is a single recurring register-allocation
 * pattern: at each of the 6 node->child recursion hand-offs, our code
 * loads the child pointer into a scratch register, null-checks it, THEN
 * `mr`s it into the next loop variable's home register, where retail
 * loads directly into the home register with no extra `mr` (visible as
 * `mr r30/r31/r28, r0` appearing only on our side). Tried and confirmed
 * ineffective: binding the child pointer to its own named local before
 * the null check (no change), and replacing the wrapping macro's
 * `do {} while(0)` with a plain `{}` block (no change) - both textbook
 * levers from the register-tiebreak playbook. Not chased further with a
 * permuter given the size/nesting depth; a good target to revisit.
 */

/* `!(node->0x10 & 0x20100040)` gate, then `a`'s own AABB "still empty"
 * check (`<=` per axis, not `==` - see top comment), then the merge
 * call. Written as a macro (not a helper function) because retail's own
 * disasm shows this flattened directly into each of the 7 loop-body
 * copies below, not called out to a shared subroutine. */
#define AABB_MERGE_INTO(aPtr, nodePtr) \
    do { \
        if (!(*(u32 *) ((u8 *) (nodePtr) + 0x10) & 0x20100040)) { \
            u8 *_a = (u8 *) (aPtr); \
            if (*(f32 *) (_a + 0x20) <= *(f32 *) (_a + 0x2c) && \
                *(f32 *) (_a + 0x24) <= *(f32 *) (_a + 0x30) && \
                *(f32 *) (_a + 0x28) <= *(f32 *) (_a + 0x34)) { \
                fn_8012C5C4(nodePtr, _a + 0x20, _a + 0x2c); \
            } \
        } \
    } while (0)

/* Propagates `node`'s own "already merged" flags (+0x10, bits 0x800100)
 * up into `a`'s own +0x10. Same "flattened, not called" reasoning as
 * AABB_MERGE_INTO above. */
#define AABB_PROPAGATE_FLAGS_INTO(aPtr, nodePtr) \
    do { \
        u32 _flags = *(u32 *) ((u8 *) (nodePtr) + 0x10) & 0x800100; \
        if (_flags != 0) { \
            *(u32 *) ((u8 *) (aPtr) + 0x10) |= _flags; \
        } \
    } while (0)

/* Innermost inlined copy of MergeAabbTreeRecursive's own sibling-chain loop: its
 * own state==2 recursion and unconditional recursion are real calls -
 * this is the 2nd manual inlining level, where retail's disasm falls
 * back to a real `bl MergeAabbTreeRecursive` (8 of them total, 2 per use of this
 * macro, used 4 times below). */
#define RECURSE_LEVEL2(aArg, headArg) \
    do { \
        u8 *_n2 = (u8 *) (headArg); \
        do { \
            u8 _s2 = *(u8 *) (_n2 + 0x16); \
            switch (_s2) { \
            case 8: \
                break; \
            case 2: \
                if (*(void **) (_n2 + 8) != NULL) { \
                    MergeAabbTreeRecursive(_n2, *(void **) (_n2 + 8)); \
                } \
                /* fallthrough */ \
            case 3: \
            default: \
                AABB_MERGE_INTO(aArg, _n2); \
                if (*(void **) (_n2 + 8) != NULL) { \
                    MergeAabbTreeRecursive(_n2, *(void **) (_n2 + 8)); \
                } \
                AABB_PROPAGATE_FLAGS_INTO(aArg, _n2); \
                break; \
            } \
            _n2 = *(u8 **) (_n2 + 4); \
        } while (_n2 != NULL); \
    } while (0)

/* 1st manual inlining level: MergeAabbTreeRecursive(aArg, headArg)'s own body,
 * with its own state==2/unconditional recursions inlined one more level
 * via RECURSE_LEVEL2 rather than calling out. Used twice below (once for
 * the real function's own state==2 recursion, once for its own
 * unconditional recursion), giving 2 copies at this level. */
#define RECURSE_LEVEL1(aArg, headArg) \
    do { \
        u8 *_n1 = (u8 *) (headArg); \
        do { \
            u8 _s1 = *(u8 *) (_n1 + 0x16); \
            switch (_s1) { \
            case 8: \
                break; \
            case 2: \
                if (*(void **) (_n1 + 8) != NULL) { \
                    RECURSE_LEVEL2(_n1, *(void **) (_n1 + 8)); \
                } \
                /* fallthrough */ \
            case 3: \
            default: \
                AABB_MERGE_INTO(aArg, _n1); \
                if (*(void **) (_n1 + 8) != NULL) { \
                    RECURSE_LEVEL2(_n1, *(void **) (_n1 + 8)); \
                } \
                AABB_PROPAGATE_FLAGS_INTO(aArg, _n1); \
                break; \
            } \
            _n1 = *(u8 **) (_n1 + 4); \
        } while (_n1 != NULL); \
    } while (0)

void MergeAabbTreeRecursive(void *a, void *b) {
    u8 *node = (u8 *) b;

    do {
        u8 state = *(u8 *) (node + 0x16);

        switch (state) {
        case 8:
            break;
        case 2:
            if (*(void **) (node + 8) != NULL) {
                RECURSE_LEVEL1(node, *(void **) (node + 8));
            }
            /* fallthrough */
        case 3:
        default:
            AABB_MERGE_INTO(a, node);
            if (*(void **) (node + 8) != NULL) {
                RECURSE_LEVEL1(node, *(void **) (node + 8));
            }
            AABB_PROPAGATE_FLAGS_INTO(a, node);
            break;
        }

        node = *(u8 **) (node + 4);
    } while (node != NULL);
}

#undef AABB_MERGE_INTO
#undef AABB_PROPAGATE_FLAGS_INTO
#undef RECURSE_LEVEL1
#undef RECURSE_LEVEL2
