#ifndef GAME_ACTOREXTRADATAGROUP_H
#define GAME_ACTOREXTRADATAGROUP_H

#include <dolphin/types.h>
#include "game/StepTracker.h"
#include "game/TimedEventLog3C.h"

/* Puts a tracker that has been started back to its idle state. */
void ResetStepTracker(StepTracker *tracker);

/* Starts a tracker on the active player's pad slot (see the definition). */
void StartStepTracker(StepTracker *tracker, s32 arg);

/* Resets the config word the tracker mirrors its step in. */
void ResetTrackerConfig(StepTracker *tracker);

/* The actor id of entry `index` of a timed event log. */
s32 GetTimedEventLogId(StepTracker *log, s32 index);

/* The tracker's current step (an s8, but callers take it in a full register). */
s32 GetTrackerStep(StepTracker *tracker);

s32 StepTimedTracker(StepTracker *tracker, f32 dt);
void AppendTimedEventToLog(TimedEventLog3C *ctx, s32 b, s32 c, f32 a);

#endif
