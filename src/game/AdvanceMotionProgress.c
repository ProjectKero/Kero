#include <dolphin/types.h>
#include "game/MotionNodeState.h"
#include "game/MotionProgress.h"

/**
 * @note Address: 0x8003254C
 * @note Size: 0x140
 *
 * The out-of-line copy of StepMotionProgress the motion updaters after it
 * call (UpdateMotionNode inlines its own): steps the state's timer by `dt`
 * and returns how far along the motion is, eased by its curve.
 *
 * NonMatching: its constants sit in the shared .sdata2 pool (@N here), and
 * pi and 0.5 load in the other order.
 */
f32 AdvanceMotionProgress(MotionNodeState *state, f32 dt) {
    return StepMotionProgress(state, dt);
}
