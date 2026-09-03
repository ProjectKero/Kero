#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x800277A0
 * @note Size: 0x38
 *
 * True 100%. Reached only through g_actorInitValueHandlers. Forwards 2
 * argSlots values to fn_80006888, storing its return into dest->result -
 * same 2-value-forward shape as the ForwardTwoValuesN cluster (see
 * game/ForwardTwoValues1.c), sibling MaybeForwardTwoValuesResult2 (see
 * game/ForwardTwoValuesResult2.c) shares this "Result" naming for the
 * result-returning variant. Graduated out of the sweep pile - target
 * fn_80006888 not independently landed.
 */
void MaybeForwardTwoValuesResult1(ActorEventRecord *dest, s32 *list) {
    extern s32 fn_80006888(s32 a, s32 b);

    dest->result = fn_80006888(list[-2], list[-1]);
}
