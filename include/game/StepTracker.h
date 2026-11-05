#ifndef GAME_STEPTRACKER_H
#define GAME_STEPTRACKER_H

#include <dolphin/types.h>

/* StepTracker.state */
typedef enum StepTrackerState {
    STEP_TRACKER_RUNNING = 1,
    STEP_TRACKER_GOAL_REACHED = 2, /* the wiggle amount reached the current step's goal */
    STEP_TRACKER_FINISHED = 3,     /* ran out of steps; the step stays on the last one */
    STEP_TRACKER_IDLE = 4          /* reset, not started */
} StepTrackerState;

/* A timed run through numbered steps driving the stick wiggle meter
 * (StepTimedTracker advances it). The same record is the timed event log the
 * Append functions fill (g_timedEventLog, g_timedEventPhaseLog): each entry
 * is a wiggle goal, the time its step ends and an actor id. */
typedef struct StepTracker {
    s8 count;              /* +0x00: number of steps (entries appended so far) */
    s8 wigglePadSlot;      /* +0x01: the pad slot wiggling, -1 for none */
    s8 step;               /* +0x02: current step, -1 once ClearStepTracker has run */
    s8 state;              /* +0x03: a StepTrackerState */
    s16 thresholds[6];     /* +0x04: the wiggle amount that ends the run at each step */
    f32 times[5];          /* +0x10: when each step ends */
    s32 ids[5];            /* +0x24: each entry's actor id (GetTimedEventLogId) */
    f32 timer;             /* +0x38 */
} StepTracker;

/* Puts a tracker that has been started back to its idle state. */
void ResetStepTracker(StepTracker *tracker);

/* Starts a tracker on the active player's pad slot (see the definition). */
void StartStepTracker(StepTracker *tracker, s32 unused);

/* Stops the stick wiggle meter the tracker drives. */
void StopTrackerStickWiggle(StepTracker *tracker);

/* The actor id of entry `index` of a timed event log. */
s32 GetTimedEventLogId(StepTracker *log, s32 index);

/* The tracker's current step. */
s32 GetTrackerStep(StepTracker *tracker);

s32 StepTimedTracker(StepTracker *tracker, f32 dt);
void AppendTimedEventToLog(StepTracker *ctx, s32 threshold, s32 id, f32 time);

void ClearStepTracker(StepTracker *tracker);

#endif
