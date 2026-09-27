#include <dolphin/types.h>
#include "game/thp/ThpPlayer.h"


/**
 * @note Address: 0x800BED98
 * @note Size: 0x40
 * @note Match: 100.00% (fuzzy)
 *
 * If ThpPlayerPlay(ctx's own field +0xC) returns
 * nonzero, sets ctx's own field +0 to 2.
 */
void MarkSlotType2(void *ctx) {
    if (ThpPlayerPlay(*(ThpPlayer **) ((u8 *) ctx + 0xC)) != 0) {
        *(s32 *) ctx = 2;
    }
}
