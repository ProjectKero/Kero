#include <dolphin/types.h>

/**
 * @note Address: 0x800AE1AC
 * @note Size: 0xC
 * @note Match: 100%
 *
 * First-time decompile of a previously fully-unclaimed gap (was
 * game/sweep/sweep_800AE1AC.c). Zeroes its target's own `+0x50` field
 * and returns `a` unchanged (real disasm: r3 is never touched between
 * entry and `blr`, matching the header's own pre-existing `s32` return
 * type - not a `void`). Sole real caller: game/DrawChampionActorManagerFrame.c, discards
 * the return value.
 */
s32 ZeroField0x50AndReturn(s32 a) {
    *(s32 *) (a + 0x50) = 0;
    return a;
}
