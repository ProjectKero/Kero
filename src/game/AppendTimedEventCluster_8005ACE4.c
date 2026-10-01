#include <dolphin/types.h>
#include "game/TimedEventPhaseLogs.h"
#include "game/fn_8005ACE4.h"
#include "game/fn_8005AD1C.h"
#include "game/fn_8005AD54.h"
#include "game/fn_8005AD8C.h"

/* One function per log of g_timedEventPhaseLogs: each appends (id, time) at
 * the log's counter and, for logs 0-2, adds time to the log's duration. Sole
 * caller game/ActorEventHandlerCluster_8002E2AC.c. */

/**
 * @note Address: 0x8005ACE4
 * @note Size: 0x38
 */
void fn_8005ACE4(Actor *id, f32 time) {
    int n = g_timedEventPhaseLogs.counts[2];

    g_timedEventPhaseLogs.ids2[n] = id;
    g_timedEventPhaseLogs.times2[n] = time;
    g_timedEventPhaseLogs.durations[2] += time;
    g_timedEventPhaseLogs.counts[2]++;
}

/**
 * @note Address: 0x8005AD1C
 * @note Size: 0x38
 */
void fn_8005AD1C(Actor *id, f32 time) {
    int n = g_timedEventPhaseLogs.counts[1];

    g_timedEventPhaseLogs.ids1[n] = id;
    g_timedEventPhaseLogs.times1[n] = time;
    g_timedEventPhaseLogs.durations[1] += time;
    g_timedEventPhaseLogs.counts[1]++;
}

/**
 * @note Address: 0x8005AD54
 * @note Size: 0x38
 */
void fn_8005AD54(Actor *id, f32 time) {
    int n = g_timedEventPhaseLogs.counts[0];

    g_timedEventPhaseLogs.ids0[n] = id;
    g_timedEventPhaseLogs.times0[n] = time;
    g_timedEventPhaseLogs.durations[0] += time;
    g_timedEventPhaseLogs.counts[0]++;
}

/**
 * @note Address: 0x8005AD8C
 * @note Size: 0x2C
 */
void fn_8005AD8C(Actor *id, f32 time) {
    int n = g_timedEventPhaseLogs.count3;

    g_timedEventPhaseLogs.ids3[n] = id;
    g_timedEventPhaseLogs.times3[n] = time;
    g_timedEventPhaseLogs.count3++;
}
