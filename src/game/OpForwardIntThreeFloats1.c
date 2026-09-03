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
void OpForwardIntThreeFloats1(ActorEventRecord *dest, s32 *list) {
    SetActorSubStateAnglesAt0x6C((void *) ARG(s32, 4), ARG(f32, 3), ARG(f32, 2), ARG(f32, 1));
}
