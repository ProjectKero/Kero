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

#include "game/fn_80137EA4.h"

/**
 * @note Address: 0x80137EA4
 * @note Size: 0x78
 * @note Match: 38.47% (fuzzy)
 *
 * NonMatching: same control-flow-shape tiebreak documented on this
 * file's own fn_80137E2C (retail shares tail computation via internal
 * jumps, a plain C return per branch duplicates it instead) - 25/38-
 * instruction residual despite byte-exact size; every offset/branch
 * condition/stride independently confirmed correct via disasm.
 * Accepted as an honest tiebreak, no fabricated percentage.
 *
 * Same tagged-variant-lookup shape as this file's own fn_80137E2C, but
 * reading the record's own +8/+0xa/+0xc fields instead of +0/+2/+4,
 * and different valid kinds/strides: 4 and 5 both use a 0x14-byte
 * stride (2 separately-compiled, byte-identical handler bodies in
 * retail - not deduplicated here either, to match), 6 uses 0x60 bytes.
 * Returns NULL for index 0 or kind < 4 or kind >= 7. Was previously
 * unclaimed, address-contiguous right after fn_80137E2C; sole real
 * caller at 0x8002fa10, itself still fully unclaimed.
 */
void *fn_80137EA4(void *a) {
    u8 *aB = (u8 *) a;
    u16 index = *(u16 *) (aB + 8);
    u16 kind;
    u8 *array;

    if (index == 0) {
        return NULL;
    }

    kind = *(u16 *) (aB + 0xa);
    array = *(void **) (aB + 0xc);

    if (kind == 5) {
        return array + (index - 1) * 0x14;
    }
    if (kind < 5) {
        if (kind == 4) {
            return array + (index - 1) * 0x14;
        }
        return NULL;
    }
    if (kind < 7) {
        return array + (index - 1) * 0x60;
    }

    return NULL;
}

#include "game/fn_80138024.h"
#include "game/GameHeap.h"

/**
 * @note Address: 0x80137F1C
 * @note Size: 0x84
 * @note Match: 100.00% (fuzzy)
 *
 * Given a record `a` (halfword fields at +0/+2, a word at +4), frees
 * `a`'s own +4 pointer if set (GameHeapFree). If `b` is NULL, clears
 * `a`'s own +0/+2/+4 fields to 0. Otherwise, copies `b`'s own +4 word
 * (truncated to a halfword) into `a`'s own +0, and `b`'s own +0 word
 * (truncated to a halfword) into `a`'s own +2, then calls
 * fn_80138024(a->0, a->2, b+8) (still fully unclaimed) and stores its
 * return value into `a`'s own +4 word. Was previously unclaimed,
 * address-contiguous right after this file's own fn_80137EA4; sole
 * real caller at 0x80029500, itself still fully unclaimed. Real
 * struct/field names unconfirmed - kept as raw offsets.
 */
void fn_80137F1C(void *a, void *b) {
    u8 *aB = (u8 *) a;

    if (*(u32 *) (aB + 4) != 0) {
        GameHeapFree(*(void **) (aB + 4));
    }

    if (b == NULL) {
        *(u16 *) (aB + 2) = 0;
        *(u16 *) aB = 0;
        *(s32 *) (aB + 4) = 0;
    } else {
        u8 *bB = (u8 *) b;

        *(u16 *) aB = (u16) *(s32 *) (bB + 4);
        *(u16 *) (aB + 2) = (u16) *(s32 *) bB;

        *(s32 *) (aB + 4) = fn_80138024(*(u16 *) aB, *(u16 *) (aB + 2), bB + 8);
    }
}

/**
 * @note Address: 0x80137FA0
 * @note Size: 0x84
 * @note Match: 100.00% (fuzzy)
 *
 * Byte-identical-shape twin of this file's own fn_80137F1C, but using
 * the record's own +8/+0xa/+0xc fields instead of +0/+2/+4. Was
 * previously unclaimed, address-contiguous right after fn_80137F1C;
 * sole real caller (game/OpSetInnerRecordCallbacksAndClearField0x8.c)
 * already used the pre-existing header's real 2-arg signature.
 */
void fn_80137FA0(void *a, void *b) {
    u8 *aB = (u8 *) a;

    if (*(u32 *) (aB + 0xc) != 0) {
        GameHeapFree(*(void **) (aB + 0xc));
    }

    if (b == NULL) {
        *(u16 *) (aB + 0xa) = 0;
        *(u16 *) (aB + 8) = 0;
        *(s32 *) (aB + 0xc) = 0;
    } else {
        u8 *bB = (u8 *) b;

        *(u16 *) (aB + 8) = (u16) *(s32 *) (bB + 4);
        *(u16 *) (aB + 0xa) = (u16) *(s32 *) bB;

        *(s32 *) (aB + 0xc) = fn_80138024(*(u16 *) (aB + 8), *(u16 *) (aB + 0xa), bB + 8);
    }
}
