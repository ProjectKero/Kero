#include <dolphin/types.h>

typedef struct {
    u8 pad[4];
    s32 duration; /* @0x4 - real meaning inferred, not independently proven: fn_8012BF64
                   * (game/fn_8012BF64.c) caches this exact value into its own anim
                   * state's +0xC8 field and later compares the running +0xB8 timer
                   * against it to decide "reached end of segment" - consistent with
                   * a per-channel keyframe-time duration/end-time, but the descriptor's
                   * other 0x1C bytes are entirely unconfirmed. */
    u8 pad2[0x18];
} AnimChannelDesc;   /* stride 0x20 - confirmed via `channelIndex << 5` scaling */

/**
 * @note Address: 0x8012AD28
 * @note Size: 0x30
 *
 * TRUE 100% (raw_bytes_match, ground-truth obj/ vs src/). Bounds-checked accessor into `channelSet`'s own +0x10 per-channel
 * descriptor array (stride 0x20, confirmed via `channelIndex << 5`):
 * returns `descs[channelIndex].duration`, or 0 if `channelIndex` is
 * negative or >= `channelSet`'s own +2 s16 channel count. This EXACT
 * same bounds-check+lookup sequence is also inlined directly into
 * MaybeEvaluateAnimChannel (fn_8012A8F0, game/MaybeEvaluateAnimChannel.c)
 * rather than reached via `bl` there - confirmed instruction-for-
 * instruction identical against that inline copy via direct disasm. The
 * one real `bl` caller found this pass is fn_8012BF64 (game/fn_8012BF64.c),
 * which stores the result into its own anim state's +0xC8 "current
 * segment duration" field. Real struct/field names beyond "channel
 * count"/"duration" unconfirmed.
 */
s32 MaybeGetAnimChannelDuration(void *channelSet, s32 channelIndex) {
    AnimChannelDesc *descs;

    if (channelIndex < 0 || channelIndex >= *(s16 *) ((u8 *) channelSet + 2)) {
        return 0;
    }
    descs = *(AnimChannelDesc **) ((u8 *) channelSet + 0x10);
    return descs[channelIndex].duration;
}
