#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void MaybeSetVec3State0xCC(f32 x, f32 y, f32 z);

/**
 * @note Address: 0x8002E08C
 * @note Size: 0x2C
 *
 * Real logic confirmed via ground-truth disasm. Forwards 3 argSlots
 * values (all float) directly to the already-named MaybeSetVec3State0xCC
 * (game/SetVec3State0xCC.c), no result stored.
 */
void MaybeForwardThreeFloats1(ActorEventRecord *dest, s32 *list) {
    MaybeSetVec3State0xCC(*(f32 *) &list[-3], *(f32 *) &list[-2], *(f32 *) &list[-1]);
}
