#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x800280E8
 * @note Size: 0x20
 *
 * True 100%. Reached only through g_actorInitValueHandlers. Truncating
 * float-to-int cast of `list[-1]`'s float slot into dest->result - a
 * math/algorithm reduction (plain C cast), no further ambiguity about
 * intent. Graduated out of sibling raw fn_80028054 (still in
 * game/sweep/sweep_80028054.c, an unrelated M2C_FIELD struct-copy
 * function that shared this file only by address proximity).
 */
void MaybeForwardFloatToIntCast(ActorEventRecord *dest, s32 *list) {
    dest->result = (s32) *(f32 *) &list[-1];
}
