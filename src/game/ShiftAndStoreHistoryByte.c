#include <dolphin/types.h>

extern u8 *lbl_8029C0D8; /* large shared game-context blob (money/save-related fields at
                           * +0x13D8/+0x13E0 per game/ActorEventHandlerCluster_80026A30.c) -
                           * this function only touches its own +0x0/+0x1/+0x2 byte fields. */

/**
 * @note Address: 0x8006FF98
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Shifts lbl_8029C0D8's own +0x0 byte into +0x1 (a 1-deep "previous
 * value" history slot), stores the new value's low byte into +0x0, and
 * resets +0x2 to 0 (a counter/timer, real purpose unconfirmed).
 */
void ShiftAndStoreHistoryByte(s32 value) {
    u8 *ctx = lbl_8029C0D8;

    ctx[1] = ctx[0];
    ctx[0] = (u8) value;
    ctx[2] = 0;
}
