#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/PoolNodeList.h"

extern void *lbl_8029C074;

/**
 * @note Address: 0x800299A4
 * @note Size: 0x2C
 *
 * Real logic confirmed via ground-truth disasm. Reads lbl_8029C074's
 * own +0x48 field (unused by the callee - see game/ReleasePoolNode.c)
 * and forwards it plus 1 argSlots value to the already-named
 * MaybeReleasePoolNode, no result stored.
 */
void MaybeForwardPoolFieldToReleaseNode(ActorEventRecord *dest, s32 *list) {
    MaybeReleasePoolNode(*(s32 *) ((u8 *) lbl_8029C074 + 0x48), (void *) list[-1]);
}
