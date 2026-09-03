#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void MaybeSetActorExtraDataFields0x34And0x38(s32 a, s32 b, f32 c);

/**
 * @note Address: 0x8002D850
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. Forwards 3 argSlots
 * values (2 int/pointer, 1 float) to MaybeSetActorExtraDataFields0x34And0x38
 * (game/GetActorExtraDataIntField0x28.c), no result stored.
 */
void MaybeForwardParams3_5(ActorEventRecord *dest, s32 *list) {
    MaybeSetActorExtraDataFields0x34And0x38(list[-3], list[-2], *(f32 *) &list[-1]);
}
