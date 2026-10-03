#include <dolphin/types.h>
#include <stddef.h>
#include <string.h>
#include "game/ResetTimedEventLogSet.h"
#include "game/TimedEventLog3C.h"
#include "game/TimedEventLogSet.h"
#include "game/ClearStepTracker.h"


/**
 * @note Address: 0x80060EFC
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Clears g_timedEventLogSet (all but unkD8), then resets g_timedEventLog.
 */
void ResetTimedEventLogSet(void) {
    memset(&g_timedEventLogSet, 0, offsetof(TimedEventLogSet, unkD8));
    ClearStepTracker(&g_timedEventLog);
}
