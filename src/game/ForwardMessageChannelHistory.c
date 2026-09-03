#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern u8 *lbl_8029C0A8;

/**
 * @note Address: 0x8002728C
 * @note Size: 0x10
 *
 * Reads the message-channel history byte at *lbl_8029C0A8 into
 * dest->result. Reached only through g_actorInitValueHandlers. True
 * 100%. Graduated out of the sweep pile as one unit with its sibling
 * below, which shifts the same history byte.
 */
void MaybeForwardMessageChannelByte(ActorEventRecord *dest) {
    dest->result = *lbl_8029C0A8;
}

/**
 * @note Address: 0x8002729C
 * @note Size: 0x28
 *
 * Shifts the message-channel history at lbl_8029C0A8: current byte moves
 * to [1] (the "previous" slot), [0] is reset to 1, and the third byte
 * (a signed flag) is cleared. Sibling of MaybeForwardMessageChannelByte
 * above and game/ForwardMessageChannelIsNine.c, all sharing the same
 * global. True 100%.
 */
void MaybeShiftMessageChannelHistory(void) {
    lbl_8029C0A8[1] = lbl_8029C0A8[0];
    lbl_8029C0A8[0] = 1;
    *(s8 *) (lbl_8029C0A8 + 2) = 0;
}
