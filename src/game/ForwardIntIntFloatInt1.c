#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_80074164(s32 a, s32 b, f32 c, s32 d);

/**
 * @note Address: 0x8002EB9C
 * @note Size: 0x34
 *
 * Real logic confirmed via ground-truth disasm. Forwards 4 argSlots
 * values to a 4-arg target with a float in the 3rd position
 * (list[-2] read as float, list[-4]/list[-3]/list[-1] as int/pointer),
 * no result stored. Target not independently landed.
 */
void MaybeForwardIntIntFloatInt1(ActorEventRecord *dest, s32 *list) {
    fn_80074164(list[-4], list[-3], *(f32 *) &list[-2], list[-1]);
}
