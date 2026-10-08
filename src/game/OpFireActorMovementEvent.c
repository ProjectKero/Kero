#include <dolphin/types.h>
#include <game/KeroVM.h>
#include "game/SetMovementPose.h"
#include "game/OpFireActorMovementEvent.h"


/**
 * @note Address: 0x80025B74
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 stack values to a 2-arg
 * target. Reached only through g_keroNatives (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/KeroVM.h) to be a pointer into the
 * dispatching KeroFiber's own stack[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpFireActorMovementEvent(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetMovementPose((Actor *) stack[-2], stack[-1]);
}
