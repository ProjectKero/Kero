#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void MaybeSetActorExtraDataIntField0xA4(s32 a, s32 b, f32 c);

/**
 * @note Address: 0x8002E2D4
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. Forwards 3 argSlots
 * values (2 int/pointer, 1 float) to MaybeSetActorExtraDataIntField0xA4
 * (game/SetActorExtraDataByteField0x25.c, real 2-arg signature
 * (void *actor, s32 value) - this call site's own 3rd, float argument
 * is set up but never read by the callee, a real historical prototype
 * mismatch), no result stored.
 */
void MaybeForwardParams3_2(ActorEventRecord *dest, s32 *list) {
    MaybeSetActorExtraDataIntField0xA4(list[-3], list[-2], *(f32 *) &list[-1]);
}
