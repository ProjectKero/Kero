#include <dolphin/types.h>

extern u8 lbl_8028CDC0[0x5E0]; /* 0xBC-stride "channel" record array, shared with
                                 * dsp/BuildDspCommandBuffer.c/game/UnlinkTaskFromChannelList.c/
                                 * game/MaybeLinkTaskToChannelList.c. */

/**
 * @note Address: 0x8011DE20
 * @note Size: 0x28
 *
 * First-time decompile of a previously fully-unclaimed gap. Sets 4
 * 32-bit fields of `lbl_8028CDC0[(u8)channelIdx]` (+0xAC/+0xB4/+0xB0/+0xB8,
 * matching offsets dsp/BuildDspCommandBuffer.c's own M2C_FIELD accesses
 * already establish as real fields of this same channel record - some
 * of that file's own accesses read only the low s16 half of these,
 * suggesting they may genuinely be s16-pair or otherwise sub-divided
 * fields, not confirmed further here). No landed caller found
 * project-wide yet - real name/role unconfirmed.
 *
 * TRUE 100%.
 */
void MaybeSetChannelRecordFields(s32 channelIdx, s32 a, s32 b, s32 c, s32 d) {
    u8 *record = lbl_8028CDC0 + (u8) channelIdx * 0xBC;

    *(s32 *) (record + 0xAC) = a;
    *(s32 *) (record + 0xB4) = b;
    *(s32 *) (record + 0xB0) = c;
    *(s32 *) (record + 0xB8) = d;
}
