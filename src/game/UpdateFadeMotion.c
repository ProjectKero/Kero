#include <dolphin/types.h>
#include "game/CollisionNode.h"
#include "game/MotionNodeState.h"
#include "game/SharedConstants.h"

/**
 * @note Address: 0x80032840
 * @note Size: 0xF0
 *
 * Kind 27 of UpdateMotionNode: a timed fade of the node. Mode 1 ends up at
 * the eased progress, mode 2 at one minus it (both also kept in `amount`).
 * When the timer finishes it is cleared, the node is disabled, a mode 2
 * fade shows its target, the mode is cleared and the completion callback,
 * if any, is called with the fade block.
 *
 * NonMatching: only the 1.0f constant, which sits in the shared .sdata2 pool
 * in retail (lbl_8029D070) and in this unit's own pool here. The empty
 * `case 0` is what gives retail's dispatch tree.
 */
void UpdateFadeMotion(CollisionNode *node, MotionNodeState *state, f32 dt) {
    MotionFade *fade = &state->u.fade;

    switch (fade->mode) {
    case 0:
        break;
    case 1:
        fade->amount = AdvanceMotionProgress(state, dt);
        fade->remaining = fade->amount;
        break;
    case 2:
        fade->amount = AdvanceMotionProgress(state, dt);
        fade->remaining = 1.0f - fade->amount;
        break;
    default:
        break;
    }

    if (state->flags & MOTION_FLAG_DONE) {
        state->time = kZeroDuration;
        node->flags |= COLLISION_NODE_FLAG_DISABLED;
        if (fade->mode == 2) {
            fade->target->flags |= 0x40;
        }
        fade->mode = 0;
        if (fade->onDone != NULL) {
            fade->onDone(fade);
        }
    }
}
