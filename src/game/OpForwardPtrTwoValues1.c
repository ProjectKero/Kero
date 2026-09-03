#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *g_actorManager;
extern void fn_800A62B4(s32 a, s32 b, s32 c);

/**
 * @note Address: 0x80028A54
 * @note Size: 0x34
 *
 * Real logic confirmed via ground-truth disasm. Reads g_actorManager's
 * own +0x58 field (same field as game/ForwardPoolFieldToArrayCopy.c)
 * and forwards it plus 2 argSlots values to a 3-arg target, no result
 * stored. Target not independently landed.
 */
void OpForwardPtrTwoValues1(ActorEventRecord *dest, s32 *list) {
    fn_800A62B4(*(s32 *) ((u8 *) g_actorManager + 0x58), ARG(s32, 2), ARG(s32, 1));
}
