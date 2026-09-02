#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_80060EC8(f32 a, s32 b, s32 c);
extern void fn_80060BAC(s32 a, s32 b);
extern void fn_800603FC(s32 a);

/**
 * @note Address: 0x8002DFDC
 * @note Size: 0x2C
 *
 * Real logic confirmed via ground-truth disasm. Forwards 3 argSlots
 * values (1 float, 2 int/pointer) to a 3-arg target, no result stored.
 * Target not independently landed.
 */
void MaybeForwardFloatTwoValues1(ActorEventRecord *dest, s32 *list) {
    fn_80060EC8(*(f32 *) &list[-3], list[-2], list[-1]);
}

/**
 * @note Address: 0x8002E008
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
void MaybeForwardTwoValues21(ActorEventRecord *dest, s32 *list) {
    fn_80060BAC(list[-2], list[-1]);
}

/**
 * @note Address: 0x8002E030
 * @note Size: 0x24
 *
 * Same list-node-back-link convention as MaybeQueueActorSpawnA/B: `owner`
 * (r3) is a real argument at the call site but never read here; forwards
 * `list`'s own field -4 to fn_800603FC. True 100%.
 */
void MaybeForwardIntEvent4(void *owner, void *list) {
    fn_800603FC(*(s32 *) ((u8 *) list - 4));
}
