#ifndef GAME_BINARYSEARCH
#define GAME_BINARYSEARCH

#include <dolphin/types.h>

void *sndBSearch(void *key, void *table, s32 count, s32 stride, s32 (*compare)(void *, void *));

#endif
