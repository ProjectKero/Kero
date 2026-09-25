#include <dolphin/types.h>
#include "game/fn_80137E2C.h"

/**
 * @note Address: 0x80137E2C
 * @note Size: 0x78
 * @note Match: 27.13% (fuzzy)
 *
 * NonMatching: retail shares a single tail return-computation path per
 * branch cluster via internal jumps, while a straightforward per-branch
 * C `return` (tried both a flat cascade and a nested-if restructuring,
 * the latter was worse - 44 vs 38 instructions) duplicates each
 * computation instead - 25/38-instruction residual despite byte-exact
 * size; every offset/branch condition/stride independently confirmed
 * correct via disasm. Accepted as an honest control-flow-shape
 * tiebreak, not chased further given the low return on 2 already-tried
 * restructurings.
 *
 * Given `a` (a tagged-variant record: +0 a 1-based index halfword, +2
 * a kind halfword, +4 a pointer to a type-specific array), returns a
 * pointer to the `(index-1)`th element of that array, where each
 * element's stride depends on the kind: 1 -> 0x10 bytes, 2 -> 0x2c
 * bytes, 3 -> 0x24 bytes. Returns NULL if the index is 0 or the kind
 * is 0 or >= 4 (invalid). Was previously unclaimed; sole real caller
 * at 0x8002f994, itself still fully unclaimed. Real struct/field names
 * unconfirmed - kept as raw offsets.
 */
void *fn_80137E2C(void *a) {
    u8 *aB = (u8 *) a;
    u16 index = *(u16 *) aB;
    u16 kind;
    u8 *array;

    if (index == 0) {
        return NULL;
    }

    kind = *(u16 *) (aB + 2);
    array = *(void **) (aB + 4);

    if (kind == 2) {
        return array + (index - 1) * 0x2c;
    }
    if (kind < 2) {
        if (kind == 1) {
            return array + (index - 1) * 0x10;
        }
        return NULL;
    }
    if (kind < 4) {
        return array + (index - 1) * 0x24;
    }

    return NULL;
}
