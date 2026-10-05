#ifndef _GAME_GETENDINGSTATEBYTE
#define _GAME_GETENDINGSTATEBYTE

#include <dolphin/types.h>

struct LevelData;

void DrawChampionLoadingScreen(struct LevelData *level);
s32 GetEndingStateByte(void);

/* The ending-state blob pointer: a 0x70-byte Z_Malloc'd blob zeroed
 * by InitEndingState, freed and NULLed by ExitEndingState. */
extern void *g_endingState;

#endif
