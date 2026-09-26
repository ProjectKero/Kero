#include <dolphin/types.h>
#include "game/GameHeap.h"
#include "game/ThpPlayer.h"
#include "game/ThpPlayer.h"


/**
 * @note Address: 0x800BED28
 * @note Size: 0x70
 * @note Match: 100% (fuzzy)
 *
 * If `a->0xc`'s own +0x6c byte is less than 6: calls ThpPlayerStop on it
 * unless that byte is exactly 0, then always calls
 * ThpPlayerClose(a->0xc). Frees `a->0x10` via GameHeapFree if set
 * (clearing the field), then clears `a->0x0`. The byte is read through
 * a `u8 *` into a plain `s32 val` local (zero-extending) and range-
 * checked as `val < 0 || val >= 6` - the `< 0` half is dead (val is
 * never negative) but retail keeps it since it can't prove the read
 * is unsigned; do not remove it as redundant.
 */
void ReleaseGameHeapResourceEntry(void *a) {
    u8 *base = (u8 *) a;
    s32 val = *(u8 *) (*(u8 **) (base + 0xc) + 0x6c);

    if (val != 0) {
        if (val < 0 || val >= 6) {
            goto after;
        }
        ThpPlayerStop(*(ThpPlayer **) (base + 0xc));
    }
    ThpPlayerClose(*(ThpPlayer **) (base + 0xc));
after:
    if (*(void **) (base + 0x10) != NULL) {
        GameHeapFree(*(void **) (base + 0x10));
        *(void **) (base + 0x10) = NULL;
    }
    *(s32 *) (base + 0x0) = 0;
}
