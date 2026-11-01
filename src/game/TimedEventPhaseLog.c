#include <dolphin/types.h>
#include <string.h>

#include "game/TimedEventPhaseLog.h"
#include "game/ActorExtraDataGroup.h"
#include "game/StepTracker.h"
#include "game/TimedEventPhaseLogs.h"
#include "game/ClearStepTracker.h"
#include "game/Actor.h"

TimedEventPhaseLogs g_timedEventPhaseLogs;
StepTracker g_timedEventPhaseLog;

/**
 * @note Address: 0x8005ADF4
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Thin forwarder: passes `threshold`/`id` plus the fixed `g_timedEventPhaseLog` base
 * pointer and `time` straight through to AppendTimedEventToLog.
 */
void AppendTimedEventPhaseLogEntry(f32 time, s32 threshold, s32 id) {
    AppendTimedEventToLog(&g_timedEventPhaseLog, threshold, id, time);
}

/**
 * @note Address: 0x8005ADB8
 * @note Size: 0x3C
 * @note Match: 100%
 *
 * Clears g_timedEventPhaseLogs, then resets g_timedEventPhaseLog.
 */
void ResetTimedEventPhaseLogs(void) {
    memset(&g_timedEventPhaseLogs, 0, sizeof(g_timedEventPhaseLogs));
    ClearStepTracker(&g_timedEventPhaseLog);
}

/* One function per log of g_timedEventPhaseLogs: each appends (id, time) at
 * the log's counter and, for logs 0-2, adds time to the log's duration.
 * Each is called only by its OpAppendTimedEventPhaseN script native. */

/**
 * @note Address: 0x8005AD8C
 * @note Size: 0x2C
 * @note Match: 100%
 */
void AppendTimedEventPhase3(Actor *actor, f32 time) {
    s32 n = g_timedEventPhaseLogs.count3;

    g_timedEventPhaseLogs.ids3[n] = actor;
    g_timedEventPhaseLogs.times3[n] = time;
    g_timedEventPhaseLogs.count3++;
}

/**
 * @note Address: 0x8005AD54
 * @note Size: 0x38
 * @note Match: 100%
 */
void AppendTimedEventPhase0(Actor *actor, f32 time) {
    s32 n = g_timedEventPhaseLogs.counts[0];

    g_timedEventPhaseLogs.ids0[n] = actor;
    g_timedEventPhaseLogs.times0[n] = time;
    g_timedEventPhaseLogs.durations[0] += time;
    g_timedEventPhaseLogs.counts[0]++;
}

/**
 * @note Address: 0x8005AD1C
 * @note Size: 0x38
 * @note Match: 100%
 */
void AppendTimedEventPhase1(Actor *actor, f32 time) {
    s32 n = g_timedEventPhaseLogs.counts[1];

    g_timedEventPhaseLogs.ids1[n] = actor;
    g_timedEventPhaseLogs.times1[n] = time;
    g_timedEventPhaseLogs.durations[1] += time;
    g_timedEventPhaseLogs.counts[1]++;
}

/**
 * @note Address: 0x8005ACE4
 * @note Size: 0x38
 * @note Match: 100%
 */
void AppendTimedEventPhase2(Actor *actor, f32 time) {
    s32 n = g_timedEventPhaseLogs.counts[2];

    g_timedEventPhaseLogs.ids2[n] = actor;
    g_timedEventPhaseLogs.times2[n] = time;
    g_timedEventPhaseLogs.durations[2] += time;
    g_timedEventPhaseLogs.counts[2]++;
}
