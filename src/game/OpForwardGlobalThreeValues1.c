#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *g_actorManager;
extern void fn_800ABE98(void *a, s32 b, s32 c, s32 d);

/**
 * @note Address: 0x8002CE7C
 * @note Size: 0x34
 *
 * Real logic confirmed via ground-truth disasm. Forwards g_actorManager
 * itself (the raw pointer, not a dereferenced field) plus 3 argSlots
 * values to a 4-arg target, no result stored. Target not independently
 * landed.
 */
void OpForwardGlobalThreeValues1(ActorEventRecord *dest, s32 *list) {
    fn_800ABE98(g_actorManager, ARG(s32, 3), ARG(s32, 2), ARG(s32, 1));
}
