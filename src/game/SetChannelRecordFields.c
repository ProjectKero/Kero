#include <dolphin/types.h>

extern u8 lbl_8028CDC0[0x5E0]; /* 0xBC-stride "channel" record array, shared with
                                 * dsp/BuildDspCommandBuffer.c/game/UnlinkTaskFromChannelList.c/
                                 * game/MaybeLinkTaskToChannelList.c. */

/**
 * @note Address: 0x8011DE20
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Sets 4 32-bit fields of `lbl_8028CDC0[(u8)channelIdx]`
 * (+0xAC/+0xB4/+0xB0/+0xB8) - the same 0xBC-stride channel record
 * dsp/BuildDspCommandBuffer.c also accesses.
 */
void SetChannelRecordFields(s32 channelIdx, s32 a, s32 b, s32 c, s32 d) {
    u8 *record = lbl_8028CDC0 + (u8) channelIdx * 0xBC;

    *(s32 *) (record + 0xAC) = a;
    *(s32 *) (record + 0xB4) = b;
    *(s32 *) (record + 0xB0) = c;
    *(s32 *) (record + 0xB8) = d;
}
