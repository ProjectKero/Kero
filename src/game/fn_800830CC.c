#include <dolphin/types.h>
#include "game/fn_800830CC.h"
#include "game/MTRandom.h"

extern u8 lbl_8016D8C8[0x18]; /* same shared blob as game/SetSharedFloatField0x8.c/game/fn_800830A8.c's own externs - this function writes its own +0x0 byte */

/**
 * @note Address: 0x800830CC
 * @note Size: 0xAC
 *
 * First-time decompile of a previously fully-unclaimed gap. Sets
 * `lbl_8016D8C8`'s own +0x0 byte: `a == -1` picks a random value in
 * [0,4); `a == -2` picks a random value in [4,8); `a == -3` picks a
 * random value in [0,8); anything else stores `a` directly (truncated
 * to a byte).
 *
 * TRUE 100% match (report.json). Needed an explicit `(s32)` cast on
 * `MTRandomSmall()`'s own `u32` return before the `%4`/`%8`: retail's
 * real modulo-by-power-of-2 disasm is the full signed-correction
 * `slwi`/`srwi`/`subf`/`rotlwi` sequence, not a plain `clrlwi` bitmask
 * - MWCC only takes the bitmask shortcut when it can prove the
 * dividend is non-negative, which an unsigned `u32 % 4` guarantees but
 * a `(s32)`-cast value does not (even though `MTRandomSmall()` never
 * actually returns a negative-looking value here). Also needed
 * wrapping the whole `% 4 + 4` sum in ONE cast to `u8` (not casting the
 * modulo result to `u8` first, then adding 4) - casting early forces an
 * extra `clrlwi` truncate-then-widen step retail's own single final
 * byte-store implicitly avoids.
 */
void fn_800830CC(s32 a) {
    if (a == -1) {
        lbl_8016D8C8[0] = (u8) ((s32) MTRandomSmall() % 4);
    } else if (a == -2) {
        lbl_8016D8C8[0] = (u8) (((s32) MTRandomSmall() % 4) + 4);
    } else if (a == -3) {
        lbl_8016D8C8[0] = (u8) ((s32) MTRandomSmall() % 8);
    } else {
        lbl_8016D8C8[0] = (u8) a;
    }
}
