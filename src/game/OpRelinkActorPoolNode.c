#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/PoolNodeList.h"

/**
 * @note Address: 0x80029400
 * @note Size: 0x54
 *
 * Event-forwarder shape: `list[-2]` is the pool node (actor), `list[-1]`
 * is the new owner. If the node is already linked (its own first word
 * non-NULL), unlinks it first via MaybeUnlinkPoolNode, then relinks it
 * under the new owner via LinkPoolNode - same two-call pattern as
 * game/AllocActor.c's own re-link path. TRUE 100% match, confirmed via
 * ground-truth disasm (build/GKREB2/asm/auto_01_80029400_text.s).
 */
void OpRelinkActorPoolNode(void *owner, void *list) {
    void *node = ARG(void *, 2);

    if (*(void **) node != NULL) {
        MaybeUnlinkPoolNode(node);
    }
    LinkPoolNode(ARG(void *, 1), node);
}
