#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_800798BC(s32 a);
extern void fn_80078C40(s32 a, s32 b);
extern void fn_800798D0(s32 a, s32 b, f32 c);

/**
 * @note Address: 0x8002DA70
 * @note Size: 0x24
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_8002D9D4_text.s).
 * Same list-node-back-link convention as MaybeQueueActorSpawnA/B: `owner`
 * (r3) is a real argument at the call site but never read here; forwards
 * `list`'s own field -4 to fn_800798BC. True 100%.
 */
void MaybeForwardIndexToHelper(void *owner, void *list) {
    fn_800798BC(*(s32 *) ((u8 *) list - 4));
}

/**
 * @note Address: 0x8002DA94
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
void MaybeForwardTwoValues14(ActorEventRecord *dest, s32 *list) {
    fn_80078C40(list[-2], list[-1]);
}

/**
 * @note Address: 0x8002DABC
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. Forwards 3 argSlots
 * values (2 int/pointer, 1 float) to a 3-arg target, no result
 * stored. Target not independently landed.
 */
void MaybeForwardParams3_3(ActorEventRecord *dest, s32 *list) {
    fn_800798D0(list[-3], list[-2], *(f32 *) &list[-1]);
}
