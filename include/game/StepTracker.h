#ifndef GAME_STEPTRACKER_H
#define GAME_STEPTRACKER_H

#include <dolphin/types.h>

/* A timed run through numbered steps whose progress is mirrored in a config
 * state word (StepTimedTracker advances it). The same record is the timed
 * event log the Append functions fill (g_timedEventLog, g_timedEventPhaseLog):
 * each entry is a config threshold, the time its step ends and an actor id. */
typedef struct StepTracker {
    s8 count;              /* +0x00: number of steps (entries appended so far) */
    s8 config;             /* +0x01: which config state word tracks the step, -1 for none */
    s8 step;               /* +0x02: current step, -1 once ClearStepTracker has run */
    s8 state;              /* +0x03: 1 running, 2 target reached, 3 finished */
    s16 thresholds[6];     /* +0x04: a config value that ends the run at each step */
    f32 times[5];          /* +0x10: when each step ends */
    s32 ids[5];            /* +0x24: each entry's actor id (GetTimedEventLogId) */
    f32 timer;             /* +0x38 */
} StepTracker;

#endif
