#include <dolphin/types.h>
#include "game/PoolNodeList.h"
#include "game/AllocSpawnRangesFromTemplate.h"
#include "game/ResolveRelOffsetEntry.h"

extern void *lbl_8029C074;

/**
 * @note Address: 0x80028C60
 * @note Size: 0x80
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_8002860C_text.s).
 * Identical to MaybeQueueActorSpawnA (game/ActorSpawnQueue.c) but pushes
 * onto lbl_8029C074's +0x20 list instead of +0x24. True 100%.
 */
void MaybeQueueActorSpawnB(void *owner, void *list) {
    u8 *node = *(u8 **) ((u8 *) list - 8);

    if (node != NULL) {
        MaybeUnlinkPoolNode(node);
        *(void **) (node + 4) = *(void **) ((u8 *) lbl_8029C074 + 0x20);
        *(void **) ((u8 *) lbl_8029C074 + 0x20) = node;
        AllocSpawnRangesFromTemplate(node, (void *) (ResolveRelOffsetEntry(*(s32 *) ((u8 *) owner + 0x28), *(s32 *) ((u8 *) list - 4)) + 4));
    }
}
