#include <dolphin/types.h>
#include "game/fn_80115710.h"

extern u8 lbl_8028CDC0[0x5E0]; /* 0xBC-stride "channel" record array, shared with dsp/BuildDspCommandBuffer.c/game/UnlinkTaskFromChannelList.c/game/SetChannelRecordFields.c. */

/**
 * @note Address: 0x80115710
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Clears `lbl_8028CDC0[(u8)channelIdx]`'s own `+0x50` byte to 0 -
 * dsp/BuildDspCommandBuffer.c reads that same field with `== 1` checks
 * at 3 sites, consistent with this being a per-channel active/enabled
 * flag this function clears (deactivates the channel).
 */
void fn_80115710(s32 channelIdx) {
    lbl_8028CDC0[(u8) channelIdx * 0xBC + 0x50] = 0;
}
