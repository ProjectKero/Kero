#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_8005B3BC(s32 a, f32 b);
extern void MaybeLinkRenderSlot(void *ctx, void *link, f32 scale);
extern void fn_80057210(s32 a, s32 b);

/**
 * @note Address: 0x8002E5E8
 * @note Size: 0x28
 *
 * Forwards list[-2] and list[-1]-as-float to fn_8005B3BC. No result
 * stored.
 */
void fn_8002E5E8(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    fn_8005B3BC(args[-2], *(f32 *) &args[-1]);
}

/**
 * @note Address: 0x8002E610
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. Forwards 3 argSlots
 * values (2 int/pointer, 1 float) to a 3-arg target, no result
 * stored. Target is the already-named real MaybeLinkRenderSlot.
 */
void MaybeForwardParams3_1(ActorEventRecord *dest, s32 *list) {
    MaybeLinkRenderSlot((void *) list[-3], (void *) list[-2], *(f32 *) &list[-1]);
}

/**
 * @note Address: 0x8002E640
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
void OpForwardTwoValues15(ActorEventRecord *dest, s32 *list) {
    fn_80057210(ARG(s32, 2), ARG(s32, 1));
}
