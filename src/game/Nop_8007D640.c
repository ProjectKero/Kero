#include <dolphin/types.h>
#include "game/fn_8007D5A8.h"
#include "game/MTRandom.h"

typedef struct {
    u8 unknown[0x17];
    u8 thresholds[0x21];  /* 17 (lo, hi) byte pairs starting at +0x17 */
} fn_8007D5A8_Entry;

extern fn_8007D5A8_Entry lbl_80263F10[];

/**
 * @note Address: 0x8007D5A8
 * @note Size: 0x98
 * @note Match: 100.00% (fuzzy)
 *
 * Rolls `MTRandomSmall() % 100` (a 0-99 percentile roll), then looks
 * up `lbl_8026BF10[arg]`'s own 17 (lo, hi) threshold byte pairs
 * (starting at +0x17/+0x18, 2-byte stride): for the first pair `i`
 * where `hi <= roll` is false is skipped, and for the first pair
 * where `lo > roll` (i.e. `lo` exceeds the roll after `hi` already
 * passed) it returns `i + 1`. Returns -1 if none of the 17 pairs
 * match. Real caller confirmed (game/ActorEventHandlerCluster_8002D488.c,
 * via OpForwardValueToDestField0x10_12). Real struct/field names and
 * exact table semantics unconfirmed - kept as raw offsets.
 */
s32 fn_8007D5A8(s32 arg) {
    s32 rand = (s32) MTRandomSmall();
    s32 roll = rand % 100;
    u8 *entry = (u8 *) &lbl_80263F10[arg];
    s32 i;

    for (i = 0; i < 17; i++) {
        u8 hi = entry[0x18 + i * 2];

        if (hi <= roll) {
            u8 lo = entry[0x17 + i * 2];

            if (lo > roll) {
                return i + 1;
            }
        }
    }

    return -1;
}

/**
 * @note Address: 0x8007D640
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * Real no-op stub. Called (with no arguments) by ForwardToNop8007D640
 * (game/ActorEventHandlerCluster_8002D488.c).
 */
void Nop_8007D640(void) {
}
