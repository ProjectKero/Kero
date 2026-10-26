#ifndef GAME_ANIMATIONPROGRESS_H
#define GAME_ANIMATIONPROGRESS_H

#include <dolphin/types.h>
#include "game/TrigPoly.h"
#include "game/MathConstants.h"
#include "game/AnimationNodeState.h"
#include "game/UpdateCallbackAnimation.h"
#include "game/Animation.h"
#include "game/AnimationNodeOps.h"
#include "game/SpinAnimation.h"
#include "game/UpdateFollowAnimation.h"
#include "game/fabsf.h"

/* Whether a timed motion still has anything to do. */
#define ANIMATION_IS_RUNNING(state) ((state)->time < (state)->duration || ((state)->flags & ANIMATION_FLAG_LOOP))

/* Steps the shared timer by dt: a motion that is not looping stops at its
 * duration and is flagged done, one that is looping runs on and wraps at
 * twice the duration. Returns how far along it is, eased by its curve. */
static inline f32 StepAnimationProgress(AnimationNodeState *state, f32 dt) {
    f32 progress;

    state->time += dt;
    if (state->time > state->duration) {
        if (!(state->flags & ANIMATION_FLAG_LOOP)) {
            state->time = state->duration;
            state->flags |= ANIMATION_FLAG_DONE;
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
    case ANIMATION_EASING_LINEAR:
        if (progress > 1.0f) {
            progress = 2.0f - progress;
        }
        break;
    case ANIMATION_EASING_SMOOTHSTEP:
        if (progress > 1.0f) {
            progress = 2.0f - progress;
        }
        progress = (3.0f - 2.0f * progress) * (progress * progress);
        break;
    case ANIMATION_EASING_EASE_OUT:
        progress = SinPoly(3.14159274f * progress / 2.0f);
        break;
    case ANIMATION_EASING_EASE_IN:
        progress = 1.0f - CosPoly(3.14159274f * progress / 2.0f);
        break;
    }
    return progress;
}

#endif
