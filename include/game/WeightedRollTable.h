#ifndef GAME_WEIGHTEDROLLTABLE_H
#define GAME_WEIGHTEDROLLTABLE_H

#include <dolphin/types.h>

/* Outcome i + 1 wins a 0-99 roll when start <= roll < end. */
typedef struct WeightedRollRange {
    u8 end;
    u8 start;
} WeightedRollRange;

/* WeightedRollTable.flags */
#define WEIGHTED_ROLL_FLAG_HAS_OUTCOME 1  /* an outcome has been added */

/* Holds 17 outcomes, but 17 ranges from +0x17 do not fit in 0x38 bytes:
 * ranges[16] is indexed anyway, and its `start` is the next table's pad00[0].
 * ClearWeightedRollTables's memset clears 2 bytes past the last table for
 * the same reason. */
typedef struct WeightedRollTable {
    u8 pad00[2];                  /* 0x00 */
    u16 flags;                    /* 0x02: bit 0 set once an outcome is added */
    u16 total;                    /* 0x04: sum of the weights added so far */
    u8 weights[17];               /* 0x06 */
    WeightedRollRange ranges[16]; /* 0x17 */
} WeightedRollTable;

typedef struct WeightedRollTables {
    WeightedRollTable tables[10];
    u8 pad230[8]; /* 0x230: [0] is tables[9].ranges[16].start */
} WeightedRollTables;

s32 RollWeightedTable(s32 table);
void AddWeightedRollOutcome(s32 table, s32 outcome, s32 weight);
void ClearWeightedRollTables(void);
void EmptyOp348Body(void);

extern WeightedRollTables g_weightedRollTables;

#endif
