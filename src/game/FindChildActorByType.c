#include <dolphin/types.h>
#include "game/FindChildActorByType.h"
#include "game/MotionNodeState.h"
#include "game/InvokeOptionalFieldCallback.h"
#include "game/Motion.h"
#include "game/MotionNodeOps.h"
#include "game/SpinMotion.h"
#include "game/UpdateFollowMotion.h"

/**
 * @note Address: 0x80069974
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Walks a singly-linked list starting at `owner`'s own +0x8 field (next link
 * at each node's own +0x4), searching for a node whose own +0x16 byte equals
 * 8 AND whose own +0x74 sub-object's +0x4 byte equals `kind`; returns the
 * first matching node, or NULL if none match. Already called (as
 * `FindChildActorByType(arg1, 0x15)`) from SetFrogTeleporterTextures (game/FrogTeleporter.c). Real
 * struct/field/function name unconfirmed; no other caller found yet.
 */
void *FindChildActorByType(void *owner, s32 kind) {
    Actor *node = ((Actor *) owner)->child;

    while (node != NULL) {
        if (node->treeState == ACTOR_TYPE_MOTION) {
            MotionNodeState *sub = node->extraData;
            if (sub->kind == kind) {
                return node;
            }
        }
        node = node->next;
    }

    return node;
}
