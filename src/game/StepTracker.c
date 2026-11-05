#include <string.h>
#include "game/StepTracker.h"
#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/StickWiggle.h"

/**
 * @note Address: 0x8006DE64
 * @note Size: 0x40
 * @note Match: 100%
 *
 * Empties the tracker: no steps, state 0, and config and step -1.
 */
void ClearStepTracker(StepTracker *tracker) {
    memset(tracker, 0, 4);
    tracker->wigglePadSlot = -1;
    tracker->step = -1;
}

/**
 * @note Address: 0x8006DE18
 * @note Size: 0x4C
 * @note Match: 100%
 *
 * Appends one entry to the timed-event log at `ctx` (see
 * game/StepTracker.h): `ctx->count` indexes 3 parallel arrays
 * (`thresholds`/`times`/`ids`), written from `threshold`/`time`/`id` respectively,
 * then increments.
 */
void AppendTimedEventToLog(StepTracker *ctx, s32 threshold, s32 id, f32 time) {
    s8 idx = ctx->count;

    ctx->times[idx] = time;
    idx = ctx->count;
    ctx->thresholds[idx] = threshold;
    idx = ctx->count;
    ctx->ids[idx] = id;
    ctx->count += 1;
}

/* Puts the tracker back to its start: no pad slot, step 0, state 4. */
static inline void ResetStepTrackerState(StepTracker *tracker) {
    tracker->wigglePadSlot = -1;
    tracker->timer = 0.0f;
    tracker->step = 0;
    tracker->state = STEP_TRACKER_IDLE;
}

/**
 * @note Address: 0x8006DD84
 * @note Size: 0x94
 * @note Match: 100%
 *
 * Starts a tracker: leaves a run that was in progress behind (step -1 reset
 * as ResetStepTracker does), begins at step 0, running, on the active
 * player's pad slot, and starts the stick wiggle meter with the last step's
 * goal (`unused` is passed along unread).
 */
void StartStepTracker(StepTracker *tracker, s32 unused) {
    if (tracker->step != -1) {
        ResetStepTrackerState(tracker);
    }
    tracker->step = 0;
    tracker->state = STEP_TRACKER_RUNNING;
    tracker->wigglePadSlot = g_levelData->playerStates[g_levelData->activePlayer].padSlotIndex;
    StartStickWiggle(unused, tracker->thresholds[tracker->count - 1]);
}

/**
 * @note Address: 0x8006DC78
 * @note Size: 0xF8
 * @note Match: 100%
 *
 * Advances a running tracker (state 1) by `dt`: each step whose end time the
 * timer has passed is left behind (the meter's stage is set to the new
 * step), and running out of steps ends the run (state 3, the step stays on
 * the last one). Otherwise the run ends with state 2 once the wiggle amount
 * has reached the current step's goal. Returns the state.
 */
s32 StepTimedTracker(StepTracker *tracker, f32 dt) {
    switch (tracker->state) {
    case STEP_TRACKER_RUNNING:
        tracker->timer += dt;
        while (tracker->timer > tracker->times[tracker->step]) {
            tracker->step++;
            SetStickWiggleStage(tracker->wigglePadSlot, tracker->step);
            if (tracker->step >= tracker->count) {
                tracker->state = STEP_TRACKER_FINISHED;
                tracker->step--;
                return tracker->state;
            }
        }
        if (GetStickWiggleAmount(tracker->wigglePadSlot) >= tracker->thresholds[tracker->step]) {
            tracker->state = STEP_TRACKER_GOAL_REACHED;
            return tracker->state;
        }
        break;
    case STEP_TRACKER_GOAL_REACHED:
    case STEP_TRACKER_FINISHED:
        break;
    }
    return tracker->state;
}

/**
 * @note Address: 0x8006DC6C
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Returns the tracker's step.
 */
s32 GetTrackerStep(StepTracker *tracker) {
    return tracker->step;
}

/**
 * @note Address: 0x8006DC5C
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Returns the id of entry `index` of a timed event log (its `ids`).
 */
s32 GetTimedEventLogId(StepTracker *log, s32 index) {
    return log->ids[index];
}

/**
 * @note Address: 0x8006DC34
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Stops the stick wiggle meter, passing the tracker's pad slot (unread).
 */
void StopTrackerStickWiggle(StepTracker *tracker) {
    StopStickWiggle(tracker->wigglePadSlot);
}

/**
 * @note Address: 0x8006DC00
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Guarded reset: if the tracker has left step -1 behind, puts it back to idle:
 * config -1, timer 0, step 0, state 4.
 */
void ResetStepTracker(StepTracker *tracker) {
    if (tracker->step != -1) {
        ResetStepTrackerState(tracker);
    }
}
