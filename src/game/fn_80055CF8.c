#include <dolphin/types.h>
#include "game/fn_80055CF8.h"

/**
 * @note Address: 0x80055CF8
 * @note Size: 0x40
 * @note Match: 95.38% (fuzzy)
 *
 * NonMatching: pure register-allocation tiebreak (retail's own r4/r5
 * role assignment swapped vs this) after matching retail's exact
 * 2-ahead load/store scheduling shape (instruction COUNT now matches
 * exactly, 16/16) - accepted as an honest tiebreak.
 *
 * Copies `a`'s own +0x1c/+0x20/+0x24/+0x28/+0x2c/+0x30 fields (6 words)
 * into `a`'s own +0 pointer's own +0x20/+0x24/+0x28/+0x2c/+0x30/+0x34
 * fields (a fixed +0x4 shift). Always returns 0. Was previously
 * unclaimed; no real caller (direct `bl` or function-pointer table)
 * found via static analysis - may be reached via a still-unidentified
 * indirect call. Real struct/field names unconfirmed - kept as raw
 * offsets.
 */
s32 fn_80055CF8(void *a) {
    u8 *aB = (u8 *) a;
    u8 *dest = *(void **) aB;
    s32 v1 = *(s32 *) (aB + 0x1c);
    s32 v2 = *(s32 *) (aB + 0x20);

    *(s32 *) (dest + 0x20) = v1;
    *(s32 *) (dest + 0x24) = v2;
    *(s32 *) (dest + 0x28) = *(s32 *) (aB + 0x24);

    dest = *(void **) aB;
    v1 = *(s32 *) (aB + 0x28);
    v2 = *(s32 *) (aB + 0x2c);

    *(s32 *) (dest + 0x2c) = v1;
    *(s32 *) (dest + 0x30) = v2;
    *(s32 *) (dest + 0x34) = *(s32 *) (aB + 0x30);

    return 0;
}
