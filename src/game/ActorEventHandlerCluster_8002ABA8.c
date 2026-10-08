#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/PreloadMusicTrack.h"
#include "game/ForwardToSetMusicStreamVolumeRamp.h"
#include "game/OpPreloadMusicTrack.h"
#include "game/OpSetMusicStreamVolumeRamp.h"


/**
 * @note Address: 0x8002ABA8
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Forwards to PreloadMusicTrack (same shape as OpAssignResultsPlaceScaleRecords,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpPreloadMusicTrack(ActorEventRecord *unused, void *ctx) {
    PreloadMusicTrack(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002ABCC
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpSetMusicStreamVolumeRamp(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ForwardToSetMusicStreamVolumeRamp(stack[-2], stack[-1]);
}
