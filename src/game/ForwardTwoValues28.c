#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_80049D80(s32 a, s32 b);
extern void fn_80049DA0(s32 a, s32 b);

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
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues28(ActorEventRecord *dest, s32 *list) {
    fn_80049D80(ARG(s32, 2), ARG(s32, 1));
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
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues4(ActorEventRecord *dest, s32 *list) {
    fn_80049DA0(ARG(s32, 2), ARG(s32, 1));
}
