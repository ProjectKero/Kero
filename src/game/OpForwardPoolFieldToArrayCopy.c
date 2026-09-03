#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *g_actorManager;
extern void MaybeCopyArrayElementField0x48(void *base, s32 index);

/**
 * @note Address: 0x8002C594
 * @note Size: 0x2C
 *
 * Real logic confirmed via ground-truth disasm. Reads g_actorManager's
 * own +0x58 field (a different field than the +0x48/+0x74 ones read by
 * game/FinishHitReaction.c and game/CheckAndMarkSlotFlag.c) as the
 * array base, forwards it plus 1 argSlots value to the already-named
 * MaybeCopyArrayElementField0x48 (game/CopyArrayElementField0x48.c),
 * no result stored.
 */
void OpForwardPoolFieldToArrayCopy(ActorEventRecord *dest, s32 *list) {
    MaybeCopyArrayElementField0x48(*(void **) ((u8 *) g_actorManager + 0x58), ARG(s32, 1));
}
