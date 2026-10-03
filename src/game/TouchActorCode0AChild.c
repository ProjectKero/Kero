#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/TouchActorCode0AChild.h"
#include "game/ResetLevelExitGlobalsGroupB.h"

/**
 * @note Address: 0x8003E3D4
 * @note Size: 0x68
 * @note Match: 100.00% (fuzzy)
 *
 * Called like DispatchActorHit, with the node a mover hit, the mover, and the
 * mover's position; only the node is read. Walks the node's intrusive child list
 * (rooted at `ctx+8`, next-sibling at each node's own +4 - the exact
 * same owner/next-sibling/child-head shape game/PoolNodeList.c's own
 * LinkPoolNode/UnlinkPoolNode already confirm) looking for the first
 * child whose `type` (+0x16) is `0xC` (12) - the SAME "type 12" this
 * session's own game/InitCtxSubtypeAndAllocExtraData.c landing found the
 * real construction path for. Note retail never null-checks the list
 * head before this first read - reproduced as-is (a plain `while (node)`
 * loop that breaks on a type match, not a compound `&&` condition, is
 * what's needed to match retail's real branch layout). If no such child
 * exists, returns 0. If found: returns
 * `ResetActorCounterByte0x1EToOne_1(node)` when the node's own
 * `subtype` (+0x17) is `0xA` (10), otherwise returns 0 without calling
 * it.
 */
s32 TouchActorCode0AChild(void *target, void *mover, void *moverPos) {
    u8 *node = *(u8 **) ((u8 *) target + 8);

    while (node != NULL) {
        if (node[0x16] == 0xC) {
            break;
        }
        node = *(u8 **) (node + 4);
    }

    if (node == NULL) {
        return 0;
    }

    switch ((s8) node[0x17]) {
    case 0xA:
        return ResetActorCounterByte0x1EToOne_1((Actor *) node);
    }

    return 0;
}
