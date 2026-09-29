#include <dolphin/types.h>
#include "game/GetConfigStateWord0x4.h"
#include "game/SetConfigStateWord.h"
#include "game/StepTracker.h"

/**
 * @note Address: 0x8006DC78
 * @note Size: 0xF8
 * @note Match: 100% (fuzzy)
 *
 * Advances a running tracker (state 1) by `dt`: each step whose end time the
 * timer has passed is left behind (the config word for the tracker is set
 * to the new step), and running out of steps ends the run (state 3, the
 * step stays on the last one). Otherwise the run ends with state 2 once the
 * config value has reached the current step's threshold. Returns the state.
 */
s32 fn_8006DC78(StepTracker *tracker, f32 dt) {
    switch (tracker->state) {
    case 1:
        tracker->timer = tracker->timer + dt;
        while (tracker->timer > tracker->times[tracker->step]) {
            tracker->step++;
            SetConfigStateWord(tracker->config, tracker->step);
            if (tracker->step >= tracker->count) {
                tracker->state = 3;
                tracker->step--;
                return tracker->state;
            }
        }
        if (GetConfigStateWord0x4(tracker->config) >= tracker->thresholds[tracker->step]) {
            tracker->state = 2;
            return tracker->state;
        }
        break;
    case 2:
    case 3:
        break;
    }
    return tracker->state;
}
