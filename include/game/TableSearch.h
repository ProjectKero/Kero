#ifndef GAME_TABLESEARCH_H
#define GAME_TABLESEARCH_H

#include <dolphin/types.h>
#include "game/GameState.h"

struct LevelData;

/* The next record StartTableSearch found, or 0 when none are left. */
s32 NextTableSearchHit(struct LevelData *level);

struct LevelData;

/* Word `word` of record `record` of the table StartTableSearch searched,
 * or -1 past its last record. */
s32 ReadSearchTableWord(struct LevelData *level, s32 record, s32 word);

struct LevelData;

s32 StartTableSearch(struct LevelData *level, u32 *table, s32 stride, f32 angle, f32 range);

#endif
