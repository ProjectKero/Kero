#ifndef GAME_STEPTRACKER_H
#define GAME_STEPTRACKER_H

#include <dolphin/types.h>

/* A timed run through numbered steps whose progress is mirrored in a config
 * state word (StepTimedTracker advances it). */
typedef struct StepTracker {
    s8 count;          /* +0x00: number of steps */
    s8 config;         /* +0x01: which config state word tracks the step */
    s8 step;           /* +0x02: current step */
    s8 state;          /* +0x03: 1 running, 2 target reached, 3 finished */
    s16 thresholds[6]; /* +0x04: a config value that ends the run at each step */
    f32 times[10];     /* +0x10: when each step ends */
    f32 timer;         /* +0x38 */
} StepTracker;

s32 StepTimedTracker(StepTracker *tracker, f32 dt);

#endif
