#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/RenderSlotLink.h"
#include "game/fn_80057210.h"
#include "game/fn_8005B3BC.h"


/**
 * @note Address: 0x8002E5E8
 * @note Size: 0x28
 *
 * Forwards stack[-2] and stack[-1]-as-float to fn_8005B3BC. No result
 * stored.
 */
void MaybeForwardIntFloatPair1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    fn_8005B3BC(argStack[-2], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002E610
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. Forwards 3 argSlots
 * values (2 int/pointer, 1 float) to a 3-arg target, no result
 * stored. Target is the already-named real MaybeLinkRenderSlot.
 */
void MaybeForwardParams3_1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeLinkRenderSlot((void *) stack[-3], (void *) stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002E640
 * @note Size: 0x28
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues15(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_80057210(stack[-2], stack[-1]);
}
