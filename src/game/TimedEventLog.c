#include <dolphin/types.h>
#include <stddef.h>
#include <string.h>

#include "game/TimedEventLog.h"
#include "game/StepTracker.h"
#include "game/TimedEventLogSet.h"
#include "game/ClearStepTracker.h"
#include "game/ActorExtraDataGroup.h"
#include "game/Actor.h"

TimedEventLogSet g_timedEventLogSet;
StepTracker g_timedEventLog;

/**
 * @note Address: 0x80060EFC
 * @note Size: 0x3C
 * @note Match: 100%
 *
 * Clears g_timedEventLogSet (all but unkD8), then resets g_timedEventLog.
 */
void ResetTimedEventLogSet(void) {
    memset(&g_timedEventLogSet, 0, offsetof(TimedEventLogSet, unkD8));
    ClearStepTracker(&g_timedEventLog);
}

/**
 * @note Address: 0x80060EC8
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Thin forwarder: passes `threshold`/`id` plus the fixed `g_timedEventLog` base
 * pointer and `time` straight through to AppendTimedEventToLog.
 */
void AppendTimedEventLogEntry(f32 time, s32 threshold, s32 id) {
    AppendTimedEventToLog(&g_timedEventLog, threshold, id, time);
}

/**
 * @note Address: 0x80060E90
 * @note Size: 0x38
 * @note Match: 100%
 */
void AppendTimedEventLog0(Actor *id, f32 value) {
    int n = g_timedEventLogSet.counts[0];

    g_timedEventLogSet.ids0[n] = id;
    g_timedEventLogSet.values0[n] = value;
    g_timedEventLogSet.sums[0] += value;
    g_timedEventLogSet.counts[0]++;
}

/**
 * @note Address: 0x80060E58
 * @note Size: 0x38
 * @note Match: 100%
 */
void AppendTimedEventLog1(Actor *id, f32 value) {
    int n = g_timedEventLogSet.counts[1];

    g_timedEventLogSet.logs[0].ids[n] = id;
    g_timedEventLogSet.logs[0].values[n] = value;
    g_timedEventLogSet.sums[1] += value;
    g_timedEventLogSet.counts[1]++;
}

/**
 * @note Address: 0x80060E20
 * @note Size: 0x38
 * @note Match: 100%
 */
void AppendTimedEventLog2(Actor *id, f32 value) {
    int n = g_timedEventLogSet.counts[2];

    g_timedEventLogSet.logs[1].ids[n] = id;
    g_timedEventLogSet.logs[1].values[n] = value;
    g_timedEventLogSet.sums[2] += value;
    g_timedEventLogSet.counts[2]++;
}

/* Four separate functions, one per log of g_timedEventLogSet: each appends
 * (id, value) at its log's counter, adds value to the log's running sum and
 * bumps the counter. Sole caller KeroNatives_8002DC24. */

/**
 * @note Address: 0x80060DE8
 * @note Size: 0x38
 * @note Match: 100%
 */
void AppendTimedEventLog3(Actor *id, f32 value) {
    int n = g_timedEventLogSet.counts[3];

    g_timedEventLogSet.logs[2].ids[n] = id;
    g_timedEventLogSet.logs[2].values[n] = value;
    g_timedEventLogSet.sums[3] += value;
    g_timedEventLogSet.counts[3]++;
}
