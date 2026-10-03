#ifndef GAME_STARTTABLESEARCH_H
#define GAME_STARTTABLESEARCH_H

#include <dolphin/types.h>

struct LevelData;

s32 StartTableSearch(struct LevelData *level, u32 *table, s32 stride, f32 angle, f32 range);

#endif
