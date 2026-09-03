#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x80029E80
 * @note Size: 0x44
 *
 * True 100%. Reached only through g_actorInitValueHandlers. Forwards
 * dest->ownerPtr plus 3 argSlots values to fn_80134C74, storing its
 * return into dest->result - same "self plus N values" shape as the
 * MaybeForwardPtrThreeFloatsN family, but passing ownerPtr (not a
 * dereferenced global) as the leading arg. Graduated out of the sweep
 * pile - target fn_80134C74 not independently landed.
 */
void MaybeForwardThreeValuesWithSelf(ActorEventRecord *dest, s32 *list) {
    extern s32 fn_80134C74(s32 a, s32 b, s32 c, s32 d);

    dest->result = fn_80134C74((s32) dest->ownerPtr, list[-3], list[-2], list[-1]);
}
