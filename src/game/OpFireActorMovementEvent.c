#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/FireActorMovementEvent.h"
#include "game/OpFireActorMovementEvent.h"


/**
 * @note Address: 0x80025B74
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
void OpFireActorMovementEvent(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    FireActorMovementEvent((Actor *) stack[-2], stack[-1]);
}
