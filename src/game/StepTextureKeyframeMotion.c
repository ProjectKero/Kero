#include <dolphin/types.h>
#include "game/MotionNodeState.h"
#include "game/SharedConstants.h"


/**
 * @note Address: 0x80032CA0
 * @note Size: 0xA0
 * @note Match: 100.00% (fuzzy)
 *
 * Steps the texture-keyframe motion (kind 17): unless bit 0 of its flags
 * pauses it, adds `farg0` seconds to the timer and moves the key index
 * forward while the timer is past the current key's threshold, wrapping to
 * key 0 with the timer reset once the last key is passed. Either way the
 * current key's item texture and texture id are copied out and the changed
 * flag cleared. One of the case bodies UpdateMotionNode dispatches to (see
 * game/fn_80032AC0.c); `arg0` is unused.
 */
void StepTextureKeyframeMotion(Actor *arg0, MotionNodeState *arg1, f32 farg0) {
    MotionKeyframes *keys = &arg1->u.keys;

    if (!(keys->flags & 1)) {
        keys->timer += farg0;
        while (keys->timer > keys->thresholds[keys->index]) {
            keys->index++;
            if (keys->index >= keys->keyCount) {
                keys->timer = kZeroDuration;
                keys->index = 0;
                break;
            }
        }
    }

    keys->out0 = keys->table0[keys->index];
    keys->out1 = keys->table1[keys->index];
    keys->changed = 0;
}
