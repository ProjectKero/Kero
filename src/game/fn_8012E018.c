#include <dolphin/types.h>
#include "game/fn_8012E018.h"
#include "game/fn_8012DFA8.h"

/* Still fully unclaimed - a sorted-linked-list insert keyed by each
 * node's own +8 float field (real signature inferred from this file's
 * own call site: 2 pointer args, no return value read). */
extern void fn_8012E0F8(void *head, void *newNode);

/**
 * @note Address: 0x8012DFA8
 * @note Size: 0x70
 * @note Match: 84.11% (fuzzy)
 *
 * NonMatching: same if/else branch-sense/register-allocation tiebreak
 * as this file's own fn_8012E018 (identical 11/30-instruction residual
 * and percentage) - accepted as an honest tiebreak.
 *
 * Byte-identical-shape twin of this file's own fn_8012E018 (same
 * 0x18-byte record layout, same sorted-list-insert-or-become-head
 * logic via fn_8012E0F8), but with the float arg (`e`) passed FIRST
 * (in `f1`) rather than last. Was previously unclaimed, address-
 * contiguous right before fn_8012E018; no real caller found via
 * static analysis. Real struct/field names unconfirmed - kept as raw
 * offsets.
 */
void fn_8012DFA8(s32 arr, f32 e, void *b, void *c, s32 d) {
    u8 *a = (u8 *) arr;
    s32 count = *(s32 *) (a + 4);
    u8 *entry = a + 8 + count * 0x18;

    *(s32 *) (a + 4) = count + 1;

    *(f32 *) (entry + 8) = e;
    *(void **) (entry + 0xc) = b;
    *(void **) (entry + 0x10) = c;
    *(s32 *) (entry + 0x14) = d;
    *(s32 *) (entry + 4) = 0;
    *(s32 *) (entry + 0) = 0;

    if (*(void **) a != NULL) {
        fn_8012E0F8(*(void **) a, entry);
    } else {
        *(void **) a = entry;
    }
}

/**
 * @note Address: 0x8012E018
 * @note Size: 0x70
 * @note Match: 84.11% (fuzzy)
 *
 * Appends a new 0x18-byte record to a growable array (count at `arr->4`,
 * records starting at `arr+8`), filling the new record's own +8/+0xc/
 * +0x10/+0x14 fields from `e`/`b`/`c`/`d` and clearing its own +0/+4
 * fields, then links it into a sorted list rooted at `arr->0` via
 * fn_8012E0F8 (keyed by the record's own +8 float field, confirmed via
 * that function's own disasm) if the list is already non-empty,
 * otherwise makes the new record the list head directly. Was
 * previously unclaimed; confirmed 2 real call sites (game/
 * RenderSlotItems.c, both in the same function). Real struct/field
 * names unconfirmed - kept as raw offsets.
 */
void fn_8012E018(s32 arr, void *b, void *c, s32 d, f32 e) {
    u8 *a = (u8 *) arr;
    s32 count = *(s32 *) (a + 4);
    u8 *entry = a + 8 + count * 0x18;

    *(s32 *) (a + 4) = count + 1;

    *(f32 *) (entry + 8) = e;
    *(void **) (entry + 0xc) = b;
    *(void **) (entry + 0x10) = c;
    *(s32 *) (entry + 0x14) = d;
    *(s32 *) (entry + 4) = 0;
    *(s32 *) (entry + 0) = 0;

    if (*(void **) a != NULL) {
        fn_8012E0F8(*(void **) a, entry);
    } else {
        *(void **) a = entry;
    }
}

#include "game/fn_8012E088.h"

/**
 * @note Address: 0x8012E088
 * @note Size: 0x70
 * @note Match: 84.11% (fuzzy)
 *
 * Same record-append shape as this file's own fn_8012DFA8/fn_8012E018,
 * but the record's own +0x14 field is hardcoded to 0 instead of a 4th
 * real argument (only 3 real args: `e`/`b`/`c`). Was previously
 * unclaimed, address-contiguous right after this file's own
 * fn_8012E018; no real caller found via static analysis. Real struct/
 * field names unconfirmed - kept as raw offsets.
 *
 * NonMatching: same if/else branch-sense/register-allocation tiebreak
 * as this file's other 2 functions (identical 11/30-instruction
 * residual and percentage) - accepted as an honest tiebreak.
 */
void fn_8012E088(s32 arr, f32 e, void *b, void *c) {
    u8 *a = (u8 *) arr;
    s32 count = *(s32 *) (a + 4);
    u8 *entry = a + 8 + count * 0x18;

    *(s32 *) (a + 4) = count + 1;

    *(f32 *) (entry + 8) = e;
    *(void **) (entry + 0xc) = b;
    *(void **) (entry + 0x10) = c;
    *(s32 *) (entry + 0x14) = 0;
    *(s32 *) (entry + 4) = 0;
    *(s32 *) (entry + 0) = 0;

    if (*(void **) a != NULL) {
        fn_8012E0F8(*(void **) a, entry);
    } else {
        *(void **) a = entry;
    }
}
