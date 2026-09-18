#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/OpForwardFloatToIntCast.h"

/**
 * @note Address: 0x800280E8
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Reached only through g_actorEventOpcodeTable. Truncating
 * float-to-int cast of `stack[-1]`'s float slot into dest->result.
 */
void OpForwardFloatToIntCast(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) *(f32 *) &stack[-1];
}
