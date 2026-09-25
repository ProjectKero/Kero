#include <dolphin/types.h>
#include "game/fn_8012DC34.h"
#include "game/GameHeap.h"

/**
 * @note Address: 0x8012DC34
 * @note Size: 0x74
 * @note Match: 77.38% (fuzzy)
 *
 * NonMatching: pure register-allocation tiebreak (retail keeps the
 * original `a` in r29 and elem in r31; this swaps their roles) after
 * matching retail's own "re-read count fresh every iteration" idiom
 * (a `while` loop re-reading `a->4` each time, not a cached `for`
 * bound) - 12/32-instruction residual, accepted as an honest tiebreak.
 *
 * Walks `a`'s own 0x40-byte-stride element array (count at `a->4`,
 * elements starting at `a` itself - the same "AllocCounted64ByteArray"
 * pool game/InitActorManager.c's own comment documents); for each
 * element whose own +0x13 byte has bit 0x80 set, frees its own +0x14
 * pointer via GameHeapFree. Finally resets `a->4` to 0. Was previously
 * unclaimed; 3 real call sites confirmed (game/MaybeResetActorManager.c
 * and 2 doc-comment references), the header's own real 1-arg signature
 * already correct. Real struct/field names unconfirmed - kept as raw
 * offsets.
 */
void fn_8012DC34(s32 a) {
    u8 *base = (u8 *) a;
    u8 *elem = base;
    s32 i = 0;

    while (i < *(s32 *) (base + 4)) {
        if (elem[0x13] & 0x80) {
            GameHeapFree(*(void **) (elem + 0x14));
        }

        elem += 0x40;
        i++;
    }

    *(s32 *) (base + 4) = 0;
}
