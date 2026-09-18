#include <dolphin/types.h>
#include "game/fn_800988C4.h"

/**
 * @note Address: 0x800988C4
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * A one-shot FIFO queue in `a`'s own `+0x8622` (u16 limit)/`+0x8626`
 * (u16 cursor)/`+0x8628` (inline u16 table) fields, densely packed
 * right after game/sweep/sweep_8009888C.c's own fn_8009888C's array
 * (`+0x861C`/`+0x8620`/`+0x8624`) - a separate structure, not a shared
 * one. Pops and returns the table entry at the current cursor,
 * advancing it, or returns 0 once the cursor reaches the limit.
 */
s32 fn_800988C4(s32 a) {
    u8 *base = (u8 *) a;
    u16 *limit = (u16 *) (base + 0x8622);
    u16 *cursor = (u16 *) (base + 0x8626);

    if (*cursor < *limit) {
        u16 old = (*cursor)++;
        return ((u16 *) (base + 0x8628))[old];
    }
    return 0;
}
