#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x800277D8
 * @note Size: 0x20
 *
 * Batch-mined from g_actorInitValueHandlers. `dest` (K&R dead first
 * param) is never touched. `list[-3]`'s own `+0x68` is treated as the
 * base of a flat pointer array (same "channels" shape as
 * game/SetChannelFloatField.c), indexed by `list[-2]` with no NULL
 * check on the selected channel before writing `list[-1]` (as f32)
 * into its `+0x4C` field - retail trusts the caller to pass a valid
 * index/non-NULL channel here (unlike the checked siblings, which
 * also support a `-1` broadcast-to-all-4 mode this one lacks).
 * TRUE 100%, confirmed via raw_bytes_match.
 */
void MaybeSetIndexedChannelFloatField0x4C(ActorEventRecord *dest, s32 *list) {
    void **channels = (void **) ((u8 *) list[-3] + 0x68);
    void *target = channels[list[-2]];

    *(f32 *) ((u8 *) target + 0x4C) = *(f32 *) &list[-1];
}
