#include <dolphin/types.h>
#include "game/MotionNodeState.h"
#include "game/InvokeOptionalFieldCallback.h"
#include "game/Motion.h"
#include "game/MotionNodeOps.h"
#include "game/SpinMotion.h"
#include "game/UpdateFollowMotion.h"
#include "game/PsVec.h"
#include "game/ReleasePoolNodeTree.h"
#include "game/Scene.h"

/**
 * @note Address: 0x800876C4
 * @note Size: 0x180
 * @note Match: 100% (fuzzy)
 *
 * Kind 29 of UpdateMotionNode: puts the node at its parent's position plus
 * the state's offset (or at the offset alone with no parent), then acts on
 * the status: status 1 asks `canFinish` (finishing at once with none) and
 * releases the node's tree when it agrees; statuses 2 and 3 count `elapsed`
 * up to `limit`, then call `onLimit` and go idle (2), or go to status 1 (3).
 */
void UpdateFollowMotion(Actor *node, MotionNodeState *state, f32 dt) {
    MotionFollow *follow = &state->u.follow;

    if (node->parent != NULL) {
        AddVec(&node->pos, &node->parent->pos, &follow->offset);
    } else {
        node->pos.x = follow->offset.x;
        node->pos.y = follow->offset.y;
        node->pos.z = follow->offset.z;
    }

    switch (follow->status) {
    case 0:
        break;
    case 1: {
        s32 finished;

        if (follow->canFinish != NULL) {
            finished = follow->canFinish(node, follow);
        } else {
            finished = 1;
        }
        if (finished != 0) {
            follow->status = 0;
            ReleasePoolNodeTree(g_scene->actorPool, node);
            return;
        }
        break;
    }
    case 2:
        follow->elapsed += dt;
        if (follow->elapsed >= follow->limit) {
            if (follow->onLimit != NULL) {
                follow->onLimit(node, follow);
            }
            follow->status = 0;
            return;
        }
        break;
    case 3:
        follow->elapsed += dt;
        if (follow->elapsed >= follow->limit) {
            if (follow->onLimit != NULL) {
                follow->onLimit(node, follow);
            }
            ((MotionNodeState *) node->extraData)->u.follow.status = 1;
        }
        break;
    }
}
