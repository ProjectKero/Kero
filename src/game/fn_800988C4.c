#include <dolphin/types.h>
#include "game/fn_800988C4.h"

/**
 * @note Address: 0x800988C4
 * @note Size: 0x34
 *
 * Confirmed via ground-truth disasm. Sole caller game/ForwardLevelDataParams.c's
 * own MaybeForwardLevelDataParams2 passes `g_levelData`. Real sibling of
 * game/sweep/sweep_8009888C.c's own fn_8009888C (retail-contiguous,
 * immediately preceding this function) - that file's own hand-fixed m2c
 * output already documents `a`'s own `+0x861C` (array base pointer)/
 * `+0x8620` (u16 count)/`+0x8624` (u16 stride) fields; this function
 * reads 3 MORE fields densely packed right after those: `+0x8622` a u16
 * limit, `+0x8626` a u16 read/pop cursor, `+0x8628` the start of an
 * inline u16 table. Pops and returns the table entry at the current
 * cursor, advancing it, or returns 0 once the cursor reaches the limit -
 * a simple one-shot FIFO queue, separate from fn_8009888C's own
 * random-access array. Real field/struct names still unconfirmed - kept
 * as raw offset-cast access pending a fuller audit of this whole region.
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
