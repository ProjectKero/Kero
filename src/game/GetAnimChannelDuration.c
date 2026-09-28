#include <dolphin/types.h>
#include "game/AnimSkeleton.h"

/**
 * @note Address: 0x8012AD28
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Bounds-checked accessor into `channelSet`'s own +0x10 per-channel
 * descriptor array (stride 0x20): returns
 * `descs[channelIndex].duration`, or 0 if `channelIndex` is negative
 * or >= `channelSet`'s own +2 s16 channel count. This exact same
 * bounds-check+lookup sequence is also inlined directly into
 * EvaluateAnimChannel rather than reached via `bl` there.
 */
s32 GetAnimChannelDuration(void *channelSet, s32 channelIndex) {
    AnimChannelDesc *descs;

    if (channelIndex < 0 || channelIndex >= *(s16 *) ((u8 *) channelSet + 2)) {
        return 0;
    }
    descs = *(AnimChannelDesc **) ((u8 *) channelSet + 0x10);
    return descs[channelIndex].duration;
}
