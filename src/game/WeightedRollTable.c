#include <dolphin/types.h>
#include <string.h>
#include "game/WeightedRollTable.h"
#include "game/Nop_8007D640.h"
#include "game/MTRandom.h"

/**
 * @note Address: 0x8007D5A8
 * @note Size: 0x98
 * @note Match: 100.00% (fuzzy)
 *
 * Rolls 0-99 and returns the outcome (1-17) of `g_weightedRollTables.tables[table]` whose range
 * holds the roll, or -1 if none does.
 */
s32 RollWeightedTable(s32 table) {
    s32 rand = (s32) MTRandomSmall();
    s32 roll = rand % 100;
    WeightedRollTable *t = &g_weightedRollTables.tables[table];
    s32 i;

    for (i = 0; i < 17; i++) {
        if (t->ranges[i].start <= roll && t->ranges[i].end > roll) {
            return i + 1;
        }
    }

    return -1;
}

/**
 * @note Address: 0x8007D640
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * Real no-op stub. Called (with no arguments) by ForwardToNop8007D640
 * (game/ActorEventHandlerCluster_8002D488.c).
 */
void Nop_8007D640(void) {
}

/**
 * @note Address: 0x8007D644
 * @note Size: 0x58
 * @note Match: 100% (fuzzy)
 *
 * Adds `outcome` (1-17) to `g_weightedRollTables.tables[table]` with `weight` percent: its
 * range starts at the table's running total.
 */
void AddWeightedRollOutcome(s32 table, s32 outcome, s32 weight) {
    WeightedRollTable *t = &g_weightedRollTables.tables[table];
    u8 start;

    t->flags |= 1;
    outcome--;
    t->weights[outcome] = weight;
    t->ranges[outcome].start = t->total;
    start = t->total;
    t->ranges[outcome].end = start + weight;
    t->total += weight;
}

/**
 * @note Address: 0x8007D69C
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Clears every weighted roll table.
 */
void ClearWeightedRollTables(void) {
    memset(g_weightedRollTables.tables, 0, sizeof(g_weightedRollTables.tables) + 2);
}
