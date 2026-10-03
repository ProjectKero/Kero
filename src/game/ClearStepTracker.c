#include <dolphin/types.h>
#include <string.h>
#include "game/ClearStepTracker.h"

/**
 * @note Address: 0x8006DE64
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Empties the tracker: no steps, state 0, and config and step -1.
 */
void ClearStepTracker(StepTracker *tracker) {
    memset(tracker, 0, 4);
    tracker->config = -1;
    tracker->step = -1;
}
