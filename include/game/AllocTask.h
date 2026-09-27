#ifndef _GAME_ALLOCTASK
#define _GAME_ALLOCTASK

#include <dolphin/types.h>

void *AllocTask(s32 count, void *initVec, s32 (*tick)(void *, f32), s32 userData, u32 stride);
void ResetTaskManager(void);

#endif
