#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void MaybeAppendActorExtraDataIntArray0x22C(void *actor, s32 value);
extern void MaybeSetAndAppendActorExtraDataByte0x25And0x28(void *actor, s32 value);

/**
 * @note Address: 0x8002ECBC
 * @note Size: 0x28
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorInitValueHandlers (the 508-entry
 * actor-init dispatch table) - `list` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target is game/AppendActorExtraDataIntArray0x22C.c's
 * MaybeAppendActorExtraDataIntArray0x22C, now landed true 100%.
 */
void MaybeForwardTwoValues28(ActorEventRecord *dest, s32 *list) {
    MaybeAppendActorExtraDataIntArray0x22C((void *) list[-2], list[-1]);
}

/**
 * @note Address: 0x8002ECE4
 * @note Size: 0x28
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorInitValueHandlers (the 508-entry
 * actor-init dispatch table) - `list` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target is
 * game/SetAndAppendActorExtraDataByte0x25And0x28.c's
 * MaybeSetAndAppendActorExtraDataByte0x25And0x28, now landed true 100%.
 */
void MaybeForwardTwoValues4(ActorEventRecord *dest, s32 *list) {
    MaybeSetAndAppendActorExtraDataByte0x25And0x28((void *) list[-2], list[-1]);
}
