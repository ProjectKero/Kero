#ifndef _GAME_ACTORNODELISTCLUSTER_80111268
#define _GAME_ACTORNODELISTCLUSTER_80111268

#include <dolphin/types.h>

void macSampleEndNotify(void *ctx);
void macSetExternalKeyoff(void *ctx);
void macSetPedalState(void *ctx, u32 arg1);
void TimeQueueAdd(void *ctx);
void macMakeActive(void *ctx);
void macMakeInactive(void *ctx, s32 newState);

#endif
