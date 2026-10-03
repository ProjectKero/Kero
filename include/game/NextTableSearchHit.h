#ifndef GAME_NEXTTABLESEARCHHIT_H
#define GAME_NEXTTABLESEARCHHIT_H

#include <dolphin/types.h>

struct LevelData;

/* The next record StartTableSearch found, or 0 when none are left. */
s32 NextTableSearchHit(struct LevelData *level);

#endif
