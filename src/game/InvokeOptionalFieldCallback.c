#include <dolphin/types.h>
#include "game/MotionNodeState.h"
#include "game/InvokeOptionalFieldCallback.h"
#include "game/Motion.h"
#include "game/MotionNodeOps.h"
#include "game/SpinMotion.h"
#include "game/UpdateFollowMotion.h"

/**
 * @note Address: 0x8005A32C
 * @note Size: 0x38
 * @note Match: 100.00% (fuzzy)
 *
 * Kind 26 of UpdateMotionNode: calls the motion's callback, if it has one,
 * with `node`'s first word and the motion's own block. It takes the frame
 * time like the other motion updaters but does not use it. Its only caller
 * is UpdateMotionNode.
 */
void InvokeOptionalFieldCallback(Actor *a, MotionNodeState *b, f32 dt) {
    MotionCallback *call = &b->u.call;
    MotionCallbackFn func = call->callback;

    if (func != NULL) {
        func(*(void **) a, call);
    }
}
