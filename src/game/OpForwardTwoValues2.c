#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void MaybeSetActorExtraDataShortField0x28(s32 actor, s32 value);

/**
 * @note Address: 0x8002C1F0
 * @note Size: 0x28
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorInitValueHandlers (the 508-entry
 * actor-init dispatch table) - `list` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target now landed as
 * game/SetActorExtraDataShortField0x28.c's
 * MaybeSetActorExtraDataShortField0x28 (formerly fn_8002F538).
 */
void OpForwardTwoValues2(ActorEventRecord *dest, s32 *list) {
    MaybeSetActorExtraDataShortField0x28(ARG(s32, 2), ARG(s32, 1));
}
