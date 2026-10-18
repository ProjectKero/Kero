#ifndef GAME_ACTOREXTRADATAGROUP_H
#define GAME_ACTOREXTRADATAGROUP_H

#include <dolphin/types.h>
#include "game/StepTracker.h"

/* Puts a tracker that has been started back to its idle state. */
void ResetStepTracker(StepTracker *tracker);

/* Starts a tracker on the active player's pad slot (see the definition). */
void StartStepTracker(StepTracker *tracker, s32 unused);

/* Stops the stick wiggle meter the tracker drives. */
void StopTrackerStickWiggle(StepTracker *tracker);

/* The actor id of entry `index` of a timed event log. */
s32 GetTimedEventLogId(StepTracker *log, s32 index);

/* The tracker's current step (an s8, but callers take it in a full register). */
s32 GetTrackerStep(StepTracker *tracker);

s32 StepTimedTracker(StepTracker *tracker, f32 dt);
void AppendTimedEventToLog(StepTracker *ctx, s32 threshold, s32 id, f32 time);

#endif
