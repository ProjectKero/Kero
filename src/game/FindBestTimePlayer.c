#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/GameState.h"
#include "game/LevelTransitionParams.h"
#include "game/ResultsScreenContext.h"
#include "game/Scene.h"
#include "game/FindBestTimePlayer.h"

/**
 * @note Address: 0x8006FA00
 * @note Size: 0x168
 * @note Match: 96.36% (fuzzy)
 *
 * Finds the player with the best (largest) time among the level's players,
 * stores it in the results screen (`winner`) and returns it, or returns -1
 * when two players share the best time. Then orders the players by time,
 * best first, and hands their 1-based places to the event scripts through
 * the four step/choice slots at eventRecords+0x14..+0x20.
 *
 * NonMatching: register allocation only - retail keeps the sort's counters
 * in r30/r31 and shares one zero register between order[0] and the outer
 * counter, saving one instruction.
 */
s32 FindBestTimePlayer(void) {
    ActorEventRecordManager *records;
    s32 best;
    s32 i;
    s32 bestTime;
    s32 tied;
    s32 count;
    s32 order[4];
    s32 a;
    s32 b;

    tied = 0;
    bestTime = -1;
    best = -1;
    records = g_scene->eventRecords;
    count = g_levelTransitionParams.playerCount;
    for (i = 0; i < count; i++) {
        s32 t = g_levelTransitionParams.time[i];

        if (bestTime < t) {
            bestTime = t;
            best = i;
            tied = 0;
        } else if (bestTime == t) {
            tied = 1;
        }
    }
    if (tied != 0) {
        return -1;
    }
    g_resultsScreenContext->winner = best;
    order[1] = 1;
    order[0] = 0;
    order[2] = 2;
    order[3] = 3;
    for (a = 0; a < g_levelTransitionParams.playerCount; a++) {
        for (b = a + 1; b < g_levelTransitionParams.playerCount; b++) {
            s32 x = order[a];
            s32 y = order[b];

            if ((u32) g_levelTransitionParams.time[x] < (u32) g_levelTransitionParams.time[y]) {
                order[b] = x;
                order[a] = y;
            }
        }
    }
    ((s32 *) &records->dialogStep)[0] = order[0] + 1;
    ((s32 *) &records->dialogStep)[1] = order[1] + 1;
    ((s32 *) &records->dialogStep)[2] = order[2] + 1;
    ((s32 *) &records->dialogStep)[3] = order[3] + 1;
    return best;
}
