#include <dolphin/types.h>
#include "game/GetTimingPressError.h"
#include "game/StartTimingCountdown.h"
#include "game/DrawTimingCountdown.h"


/**
 * @note Address: 0x8006E37C
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Argument (`value`) is dead. Starts g_timingCountdown: enabled, 4
 * remaining, unmarked, all tick counts 0.
 */
void StartTimingCountdown(s32 value) {
    g_timingCountdown.enabled = 1;
    g_timingCountdown.remaining = 4;
    g_timingCountdown.marked = 0;
    g_timingCountdown.ticks = 0;
    g_timingCountdown.markTicks = 0;
    g_timingCountdown.refTicks = 0;
}
