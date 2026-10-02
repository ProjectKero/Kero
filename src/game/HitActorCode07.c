#include <dolphin/types.h>
#include "game/HitActorCode07.h"

/**
 * @note Address: 0x80037204
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * If `a->0x74`'s own +0x33 byte is already set, returns 0 (no-op
 * guard). Otherwise sets it to 1, clears its own +0x34 byte, sets
 * `b->0x74`'s own +0x7a byte to 7, and returns the (now 1) +0x33
 * byte fresh-read.
 */
s32 HitActorCode07(void *a, void *b) {
    u8 *sub1 = *(u8 **) ((u8 *) a + 0x74);
    u8 *sub2 = *(u8 **) ((u8 *) b + 0x74);

    if (sub1[0x33] != 0) {
        return 0;
    }
    sub1[0x33] = 1;
    sub1[0x34] = 0;
    sub2[0x7a] = 7;
    return sub1[0x33];
}
