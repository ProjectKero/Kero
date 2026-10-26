#include <dolphin/types.h>
#include <stddef.h>

#include "game/AnimationNodeState.h"
#include "game/UpdateCallbackAnimation.h"
#include "game/Actor.h"

/**
 * @note Address: 0x8005A32C
 * @note Size: 0x38
 * @note Match: 100%
 *
 * Kind 26 of UpdateAnimationNode: calls the motion's callback, if it has one,
 * with `node`'s first word and the motion's own block. It takes the frame
 * time like the other motion updaters but does not use it. Its only caller
 * is UpdateAnimationNode.
 */
void UpdateCallbackAnimation(Actor *actor, AnimationNodeState *motion, f32 dt) {
    AnimationCallback *call = &motion->u.call;
    AnimationCallbackFn func = call->callback;

    if (func != NULL) {
        func(actor->parent, call);
    }
}
