#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/PoolNodeList.h"

extern void *g_actorManager;

/**
 * @note Address: 0x800299A4
 * @note Size: 0x2C
 *
 * Real logic confirmed via ground-truth disasm. Reads g_actorManager's
 * own +0x48 field (unused by the callee - see game/ReleasePoolNode.c)
 * and forwards it plus 1 argSlots value to the already-named
 * MaybeReleasePoolNode, no result stored.
 */
void MaybeForwardPoolFieldToReleaseNode(ActorEventRecord *dest, s32 *list) {
    MaybeReleasePoolNode(*(s32 *) ((u8 *) g_actorManager + 0x48), (void *) list[-1]);
}
