#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x800280E8
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Reached only through g_actorInitValueHandlers. Truncating
 * float-to-int cast of `list[-1]`'s float slot into dest->result.
 */
void MaybeForwardFloatToIntCast(ActorEventRecord *dest, s32 *list) {
    dest->result = (s32) *(f32 *) &list[-1];
}
