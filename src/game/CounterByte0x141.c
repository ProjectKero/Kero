#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern u8 lbl_8029C141;

/**
 * @note Address: 0x8002A324
 * @note Size: 0xC
 *
 * A cohesive, retail-contiguous trio operating on the same global byte
 * counter lbl_8029C141, all reached only through g_actorInitValueHandlers
 * and 0-arg (no `list` use): a getter forwarding the counter into
 * dest->result, an incrementer, and a reset-to-0. All 3 confirmed TRUE
 * 100%. Graduated out of the sweep pile as one unit - real meaning of the
 * counter unconfirmed.
 */
void MaybeForwardCounterByte0x141(ActorEventRecord *dest) {
    dest->result = lbl_8029C141;
}

/**
 * @note Address: 0x8002A330
 * @note Size: 0x10
 *
 * Sibling of MaybeForwardCounterByte0x141 above (retail-contiguous,
 * immediately following it): increments lbl_8029C141 by 1. True 100%.
 */
void MaybeIncrementCounterByte0x141(void) {
    lbl_8029C141 += 1;
}

/**
 * @note Address: 0x8002A340
 * @note Size: 0xC
 *
 * Sibling of MaybeForwardCounterByte0x141/MaybeIncrementCounterByte0x141
 * above (retail-contiguous, immediately following them): resets
 * lbl_8029C141 to 0. True 100%.
 */
void MaybeResetCounterByte0x141(void) {
    lbl_8029C141 = 0;
}
