#include <dolphin/types.h>
#include "game/TimedEventLogSet.h"
#include "game/AppendTimedEventLog3.h"
#include "game/AppendTimedEventLog2.h"
#include "game/AppendTimedEventLog1.h"
#include "game/AppendTimedEventLog0.h"

/* Four separate functions, one per log of g_timedEventLogSet: each appends
 * (id, value) at its log's counter, adds value to the log's running sum and
 * bumps the counter. Sole caller game/ActorEventHandlerCluster_8002DC24.c. */

/**
 * @note Address: 0x80060DE8
 * @note Size: 0x38
 */
void AppendTimedEventLog3(Actor *id, f32 value) {
    int n = g_timedEventLogSet.counts[3];

    g_timedEventLogSet.logs[2].ids[n] = id;
    g_timedEventLogSet.logs[2].values[n] = value;
    g_timedEventLogSet.sums[3] += value;
    g_timedEventLogSet.counts[3]++;
}

/**
 * @note Address: 0x80060E20
 * @note Size: 0x38
 */
void AppendTimedEventLog2(Actor *id, f32 value) {
    int n = g_timedEventLogSet.counts[2];

    g_timedEventLogSet.logs[1].ids[n] = id;
    g_timedEventLogSet.logs[1].values[n] = value;
    g_timedEventLogSet.sums[2] += value;
    g_timedEventLogSet.counts[2]++;
}

/**
 * @note Address: 0x80060E58
 * @note Size: 0x38
 */
void AppendTimedEventLog1(Actor *id, f32 value) {
    int n = g_timedEventLogSet.counts[1];

    g_timedEventLogSet.logs[0].ids[n] = id;
    g_timedEventLogSet.logs[0].values[n] = value;
    g_timedEventLogSet.sums[1] += value;
    g_timedEventLogSet.counts[1]++;
}

/**
 * @note Address: 0x80060E90
 * @note Size: 0x38
 */
void AppendTimedEventLog0(Actor *id, f32 value) {
    int n = g_timedEventLogSet.counts[0];

    g_timedEventLogSet.ids0[n] = id;
    g_timedEventLogSet.values0[n] = value;
    g_timedEventLogSet.sums[0] += value;
    g_timedEventLogSet.counts[0]++;
}
