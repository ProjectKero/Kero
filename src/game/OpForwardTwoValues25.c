#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void MaybeSetActorExtraDataByteField0x25(s32 a, s32 b);

/**
 * @note Address: 0x8002E2AC
 * @note Size: 0x28
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorInitValueHandlers (the 508-entry
 * actor-init dispatch table) - `list` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target is now landed as game/
 * SetActorExtraDataByteField0x25.c's MaybeSetActorExtraDataByteField0x25
 * (real signature (void *actor, s8 value) - declared here with 2 s32
 * params matching this call site's own codegen).
 */
void OpForwardTwoValues25(ActorEventRecord *dest, s32 *list) {
    MaybeSetActorExtraDataByteField0x25(ARG(s32, 2), ARG(s32, 1));
}
