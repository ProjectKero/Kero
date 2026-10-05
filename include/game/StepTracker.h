#ifndef GAME_STEPTRACKER_H
#define GAME_STEPTRACKER_H

#include <dolphin/types.h>

/* A timed run through numbered steps whose progress is mirrored in a config
 * state word (StepTimedTracker advances it). The same 0x3C bytes are also the
 * timed event logs the Append functions fill (g_timedEventLog): the entry
 * count is the step count, and an entry is a config threshold (shorts), a time
 * (floats) and an actor id (longs). */
typedef struct StepTracker {
    union { // FIXME: don't need a union here? `s8 counter` is fine.
        s8 count;          /* +0x00: number of steps */
        s8 counter;        /* entries appended so far */
    };
    s8 config;             /* +0x01: which config state word tracks the step, -1 for none */
    s8 step;               /* +0x02: current step, -1 once ClearStepTracker has run */
    s8 state;              /* +0x03: 1 running, 2 target reached, 3 finished */
    union { // FIXME: don't need a union here? what's wrong with thresholds[6]
        s16 thresholds[6]; /* +0x04: a config value that ends the run at each step */
        s16 shorts[6];
    };
    union {
        struct {
            f32 times[10]; /* +0x10: when each step ends */
            f32 timer;     /* +0x38 */
        };
        struct {
            f32 floats[5]; /* +0x10 */
            s32 longs[6];  /* +0x24 */
        };
    };
} StepTracker;

s32 StepTimedTracker(StepTracker *tracker, f32 dt);

#endif
