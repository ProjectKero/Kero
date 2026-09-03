#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *g_actorManager;
extern void fn_8012D274(s32 a, f32 b, f32 c, f32 d);

/**
 * @note Address: 0x800284D8
 * @note Size: 0x34
 *
 * Real logic confirmed via ground-truth disasm. Reads g_actorManager's
 * own +0xC field and forwards it plus 3 argSlots values (all float) to
 * a 4-arg target, no result stored. Target not independently landed.
 */
void MaybeForwardPtrThreeFloats1(ActorEventRecord *dest, s32 *list) {
    fn_8012D274(*(s32 *) ((u8 *) g_actorManager + 0xC), *(f32 *) &list[-3], *(f32 *) &list[-2], *(f32 *) &list[-1]);
}
