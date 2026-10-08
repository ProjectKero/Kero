#include <dolphin/types.h>
#include "game/PairedTimedEventLogs.h"
#include "game/AppendPairedTimedEvent1.h"
#include "game/AddBlackHoleIdleFramePair.h"

/* One function per log of g_pairedTimedEventLogs: each appends
 * (idA, idB, time) at the log's counter. Sole caller
 * game/ActorEventHandlerCluster_8002D488.c. */

/**
 * @note Address: 0x8007764C
 * @note Size: 0x30
 */
void AppendPairedTimedEvent1(Actor *idA, Actor *idB, f32 time) {
    int n = g_pairedTimedEventLogs.counts[1];

    g_pairedTimedEventLogs.log1.idsA[n] = idA;
    g_pairedTimedEventLogs.log1.idsB[n] = idB;
    g_pairedTimedEventLogs.log1.times[n] = time;
    g_pairedTimedEventLogs.counts[1]++;
}

/**
 * @note Address: 0x8007767C
 * @note Size: 0x30
 */
void AddBlackHoleIdleFramePair(Actor *idA, Actor *idB, f32 time) {
    int n = g_pairedTimedEventLogs.counts[0];

    g_pairedTimedEventLogs.log0.idsA[n] = idA;
    g_pairedTimedEventLogs.log0.idsB[n] = idB;
    g_pairedTimedEventLogs.log0.times[n] = time;
    g_pairedTimedEventLogs.counts[0]++;
}
