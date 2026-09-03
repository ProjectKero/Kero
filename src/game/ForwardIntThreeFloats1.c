#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void SetActorSubStateAnglesAt0x6C(void *ctx, f32 pitchDeg, f32 value, f32 yawDeg);

/**
 * @note Address: 0x8002B698
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. Forwards 4 argSlots
 * values (1 int/pointer, 3 float) to game/SetActorSubStateAnglesAt0x6C.c,
 * no result stored.
 */
void MaybeForwardIntThreeFloats1(ActorEventRecord *dest, s32 *list) {
    SetActorSubStateAnglesAt0x6C((void *) list[-4], *(f32 *) &list[-3], *(f32 *) &list[-2], *(f32 *) &list[-1]);
}
