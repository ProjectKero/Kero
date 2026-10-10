#ifndef GAME_MOTIONPROGRESS_H
#define GAME_MOTIONPROGRESS_H

#include <dolphin/types.h>
#include "game/TrigPoly.h"
#include "game/MathConstants.h"
#include "game/MotionNodeState.h"
#include "game/InvokeOptionalFieldCallback.h"
#include "game/Motion.h"
#include "game/MotionNodeOps.h"
#include "game/SpinMotion.h"
#include "game/UpdateFollowMotion.h"
#include "game/fabsf.h"

/* Whether a timed motion still has anything to do. */
#define MOTION_IS_RUNNING(state) ((state)->time < (state)->duration || ((state)->flags & MOTION_FLAG_LOOP))

/* Steps the shared timer by dt: a motion that is not looping stops at its
 * duration and is flagged done, one that is looping runs on and wraps at
 * twice the duration. Returns how far along it is, eased by its curve. */
static inline f32 StepMotionProgress(MotionNodeState *state, f32 dt) {
    f32 progress;

    state->time += dt;
    if (state->time > state->duration) {
        if (!(state->flags & MOTION_FLAG_LOOP)) {
            state->time = state->duration;
            state->flags |= MOTION_FLAG_DONE;
        } else {
            f32 wrap = 2.0f * state->duration;
            if (state->time >= wrap) {
                state->time -= wrap;
            }
        }
    }

    if (fabsf(state->duration) > kFloatEpsilon) {
        progress = state->time / state->duration;
    } else {
        progress = 0.0f;
    }

    switch (state->easing) {
    default:
    case MOTION_EASING_LINEAR:
        if (progress > 1.0f) {
            progress = 2.0f - progress;
        }
        break;
    case MOTION_EASING_SMOOTHSTEP:
        if (progress > 1.0f) {
            progress = 2.0f - progress;
        }
        progress = (3.0f - 2.0f * progress) * (progress * progress);
        break;
    case MOTION_EASING_EASE_OUT:
        progress = SinPoly(3.14159274f * progress / 2.0f);
        break;
    case MOTION_EASING_EASE_IN:
        progress = 1.0f - CosPoly(3.14159274f * progress / 2.0f);
        break;
    }
    return progress;
}

#endif
