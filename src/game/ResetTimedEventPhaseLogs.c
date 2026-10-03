#include <dolphin/types.h>
#include <string.h>
#include "game/ResetTimedEventPhaseLogs.h"
#include "game/TimedEventLog3C.h"
#include "game/TimedEventPhaseLogs.h"
#include "game/ClearStepTracker.h"


/**
 * @note Address: 0x8005ADB8
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Clears g_timedEventPhaseLogs, then resets g_timedEventPhaseLog.
 */
void ResetTimedEventPhaseLogs(void) {
    memset(&g_timedEventPhaseLogs, 0, sizeof(g_timedEventPhaseLogs));
    ClearStepTracker(&g_timedEventPhaseLog);
}
